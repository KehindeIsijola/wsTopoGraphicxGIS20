#include "OverlayOp.h"
#include "OverlayNodeFactory.h"
#include "PolygonBuilder.h"
#include "LineBuilder.h"
#include "PointBuilder.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace MapWindow::GeometriesGraph;
using namespace MapWindow::GeometriesGraph::Index;
using namespace MapWindow::Analysis::Topology::Algorithm;
using namespace MapWindow::Analysis::Topology::Operation;
using namespace MapWindow::Analysis::Topology::Utilities;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Overlay
				{

					IGeometry ^OverlayOp::Overlay(IGeometry ^geom0, IGeometry ^geom1, SpatialFunctions opCode)
					{
						OverlayOp ^gov = gcnew OverlayOp(geom0, geom1);
						IGeometry ^geomOv = gov->GetResultGeometry(opCode);
						return geomOv;
					}

					bool OverlayOp::IsResultOfOp(Label ^label, SpatialFunctions opCode)
					{
						Locations ^loc0 = label->GetLocation(0);
						Locations ^loc1 = label->GetLocation(1);
						return IsResultOfOp(loc0, loc1, opCode);
					}

					bool OverlayOp::IsResultOfOp(Locations ^loc0, Locations ^loc1, SpatialFunctions opCode)
					{
						if (loc0 == Locations::Boundary)
						{
							loc0 = Locations::Interior;
						}
						if (loc1 == Locations::Boundary)
						{
							loc1 = Locations::Interior;
						}

						switch (opCode)
						{
							case SpatialFunctions::Intersection:
								return loc0 == Locations::Interior && loc1 == Locations::Interior;
							case SpatialFunctions::Union:
								return loc0 == Locations::Interior || loc1 == Locations::Interior;
							case SpatialFunctions::Difference:
								return loc0 == Locations::Interior && loc1 != Locations::Interior;
							case SpatialFunctions::SymDifference:
								return (loc0 == Locations::Interior && loc1 != Locations::Interior) || (loc0 != Locations::Interior && loc1 == Locations::Interior);
							default:
								return false;
						}
					}

					OverlayOp::OverlayOp(IGeometry ^g0, IGeometry ^g1) : GeometryGraphOperation(g0, g1)
					{
						graph = gcnew PlanarGraph(gcnew OverlayNodeFactory());
						/*
						* Use factory of primary point.
						* Note that this does NOT handle mixed-precision arguments
						* where the second arg has greater precision than the first.
						*/
						geomFact = g0->Factory;
					}

					IGeometry ^OverlayOp::GetResultGeometry(SpatialFunctions funcCode)
					{
						ComputeOverlay(funcCode);
						return resultGeom;
					}

					PlanarGraph ^OverlayOp::Graph::get()
					{
						return graph;
					}

					void OverlayOp::ComputeOverlay(SpatialFunctions opCode)
					{
						// copy points from input Geometries.
						// This ensures that any Point geometries
						// in the input are considered for inclusion in the result set
						CopyPoints(0);
						CopyPoints(1);

						// node the input Geometries
						arg[0]->ComputeSelfNodes(lineIntersector, false);
						arg[1]->ComputeSelfNodes(lineIntersector, false);

						// --- Needs to convert args to monotonic edges or something.

						// compute intersections between edges of the two input geometries
						arg[0]->ComputeEdgeIntersections(arg[1], lineIntersector, true);

						IList ^baseSplitEdges = gcnew ArrayList();
						arg[0]->ComputeSplitEdges(baseSplitEdges);
						arg[1]->ComputeSplitEdges(baseSplitEdges);
						// add the noded edges to this result graph
						InsertUniqueEdges(baseSplitEdges);

						ComputeLabelsFromDepths();
						ReplaceCollapsedEdges();

						graph->AddEdges(edgeList->Edges);
						ComputeLabelling();
						LabelIncompleteNodes();

						/*
						* The ordering of building the result Geometries is important.
						* Areas must be built before lines, which must be built before points.
						* This is so that lines which are covered by areas are not included
						* explicitly, and similarly for points.
						*/
						FindResultAreaEdges(opCode);
						CancelDuplicateResultEdges();
						PolygonBuilder ^polyBuilder = gcnew PolygonBuilder(geomFact);
						polyBuilder->Add(graph);
						resultPolyList = polyBuilder->Polygons;

						LineBuilder ^lineBuilder = gcnew LineBuilder(this, geomFact, ptLocator);
						resultLineList = lineBuilder->Build(opCode);

						PointBuilder ^pointBuilder = gcnew PointBuilder(this, geomFact, ptLocator);
						resultPointList = pointBuilder->Build(opCode);

						// gather the results from all calculations into a single Geometry for the result set
						resultGeom = ComputeGeometry(resultPointList, resultLineList, resultPolyList);
					}

					void OverlayOp::InsertUniqueEdges(IList ^edges)
					{
						for (IEnumerator ^i = edges->GetEnumerator(); i->MoveNext();)
						{
							Edge ^e = safe_cast<Edge^>(i->Current);
							InsertUniqueEdge(e);
						}
					}

					void OverlayOp::InsertUniqueEdge(Edge ^e)
					{
						int foundIndex = edgeList->FindEdgeIndex(e);
						// If an identical edge already exists, simply update its label
						if (foundIndex >= 0)
						{
							Edge ^existingEdge = safe_cast<Edge^>(edgeList[foundIndex]);
							Label ^existingLabel = existingEdge->Label;

							Label ^labelToMerge = e->Label;
							// check if new edge is in reverse direction to existing edge
							// if so, must flip the label before merging it
							if (!existingEdge->IsPointwiseEqual(e))
							{
								labelToMerge = gcnew Label(e->Label);
								labelToMerge->Flip();
							}
							Depth ^depth = existingEdge->Depth;
							// if this is the first duplicate found for this edge, initialize the depths
							if (depth->IsNull())
							{
								depth->Add(existingLabel);
							}
							depth->Add(labelToMerge);
							existingLabel->Merge(labelToMerge);
						}
						else
						{
							// no matching existing edge was found
							// add this new edge to the list of edges in this graph
							edgeList->Add(e);
						}
					}

					void OverlayOp::ComputeLabelsFromDepths()
					{
						for (IEnumerator ^it = edgeList->GetEnumerator(); it->MoveNext();)
						{
							Edge ^e = safe_cast<Edge^>(it->Current);
							Label ^lbl = e->Label;
							Depth ^depth = e->Depth;
							/*
							* Only check edges for which there were duplicates,
							* since these are the only ones which might
							* be the result of dimensional collapses.
							*/
							if (!depth->IsNull())
							{
								depth->Normalize();
								for (int i = 0; i < 2; i++)
								{
									if (!lbl->IsNull(i) && lbl->IsArea() && !depth->IsNull(i))
									{
										/*
										 * if the depths are equal, this edge is the result of
										 * the dimensional collapse of two or more edges.
										 * It has the same location on both sides of the edge,
										 * so it has collapsed to a line.
										 */
										if (depth->GetDelta(i) == 0)
										{
											lbl->ToLine(i);
										}
										else
										{
											/*
											* This edge may be the result of a dimensional collapse,
											* but it still has different locations on both sides.  The
											* label of the edge must be updated to reflect the resultant
											* side locations indicated by the depth values.
											*/
											Assert::IsTrue(!depth->IsNull(i, Positions::Left), "depth of Left side has not been initialized");
											lbl->SetLocation(i, Positions::Left, depth->GetLocation(i, Positions::Left));
											Assert::IsTrue(!depth->IsNull(i, Positions::Right), "depth of Right side has not been initialized");
											lbl->SetLocation(i, Positions::Right, depth->GetLocation(i, Positions::Right));
										}
									}
								}
							}
						}
					}

					void OverlayOp::ReplaceCollapsedEdges()
					{
						IList ^newEdges = gcnew ArrayList();
						IList ^edgesToRemove = gcnew ArrayList();
						IEnumerator ^it = edgeList->GetEnumerator();
						while (it->MoveNext())
						{
							Edge ^e = safe_cast<Edge^>(it->Current);
							if (e->IsCollapsed)
							{
								// edgeList.Remove(it.Current as Edge); 
								// Diego Guidi says:
								// This instruction throws a "System.InvalidOperationException: Collection was modified; enumeration operation may not execute".
								// i try to not modify edgeList here, and remove all elements at the end of iteration.
								edgesToRemove->Add(safe_cast<Edge^>(it->Current));
								newEdges->Add(e->CollapsedEdge);
							}
						}
						// Removing all collapsed edges at the end of iteration.
						for each (Edge ^obj in edgesToRemove)
						{
							edgeList->Remove(obj);
						}
						// edgeList.addAll(newEdges);
						for each (Object ^obj in newEdges)
						{
							edgeList->Add(safe_cast<Edge^>(obj));
						}
					}

					void OverlayOp::CopyPoints(int argIndex)
					{
						IEnumerator ^i = arg[argIndex]->GetNodeEnumerator();
						while (i->MoveNext())
						{
							Node ^graphNode = safe_cast<Node^>(i->Current);
							Node ^newNode = graph->AddNode(graphNode->Coordinate);
							newNode->SetLabel(argIndex, graphNode->Label->GetLocation(argIndex));
						}
					}

					void OverlayOp::ComputeLabelling()
					{
						IEnumerator ^nodeit = graph->Nodes->GetEnumerator();
						while (nodeit->MoveNext())
						{
							Node ^node = safe_cast<Node^>(nodeit->Current);
							node->Edges->ComputeLabelling(arg);
						}
						MergeSymLabels();
						UpdateNodeLabelling();
					}

					void OverlayOp::MergeSymLabels()
					{
						IEnumerator ^nodeit = graph->Nodes->GetEnumerator();
						while (nodeit->MoveNext())
						{
							Node ^node = safe_cast<Node^>(nodeit->Current);
							(safe_cast<DirectedEdgeStar^>(node->Edges))->MergeSymLabels();
						}
					}

					void OverlayOp::UpdateNodeLabelling()
					{
						// update the labels for nodes
						// The label for a node is updated from the edges incident on it
						// (Note that a node may have already been labelled
						// because it is a point in one of the input geometries)
						IEnumerator ^nodeit = graph->Nodes->GetEnumerator();
						while (nodeit->MoveNext())
						{
							Node ^node = safe_cast<Node^>(nodeit->Current);
							Label ^lbl = (safe_cast<DirectedEdgeStar^>(node->Edges))->Label;
							node->Label->Merge(lbl);
						}
					}

					void OverlayOp::LabelIncompleteNodes()
					{
						IEnumerator ^ni = graph->Nodes->GetEnumerator();
						while (ni->MoveNext())
						{
							Node ^n = safe_cast<Node^>(ni->Current);
							Label ^label = n->Label;
							if (n->IsIsolated)
							{
								if (label->IsNull(0))
								{
									 LabelIncompleteNode(n, 0);
								}
								else
								{
									LabelIncompleteNode(n, 1);
								}
							}
							// now update the labelling for the DirectedEdges incident on this node
							(safe_cast<DirectedEdgeStar^>(n->Edges))->UpdateLabelling(label);
						}
					}

					void OverlayOp::LabelIncompleteNode(Node ^n, int targetIndex)
					{
						Locations ^loc = ptLocator->Locate(n->Coordinate, arg[targetIndex]->Geometry);
						n->Label->SetLocation(targetIndex, loc);
					}

					void OverlayOp::FindResultAreaEdges(SpatialFunctions opCode)
					{
						IEnumerator ^it = graph->EdgeEnds->GetEnumerator();
						while (it->MoveNext())
						{
							DirectedEdge ^de = safe_cast<DirectedEdge^>(it->Current);
							// mark all dirEdges with the appropriate label
							Label ^label = de->Label;
							if (label->IsArea() && !de->IsInteriorAreaEdge && IsResultOfOp(label->GetLocation(0, Positions::Right), label->GetLocation(1, Positions::Right), opCode))
							{
									de->IsInResult = true;
							}
						}
					}

					void OverlayOp::CancelDuplicateResultEdges()
					{
						// remove any dirEdges whose sym is also included
						// (they "cancel each other out")
						IEnumerator ^it = graph->EdgeEnds->GetEnumerator();
						while (it->MoveNext())
						{
							DirectedEdge ^de = safe_cast<DirectedEdge^>(it->Current);
							DirectedEdge ^sym = de->Sym;
							if (de->IsInResult && sym->IsInResult)
							{
								de->IsInResult = false;
								sym->IsInResult = false;
							}
						}
					}

					bool OverlayOp::IsCoveredByLA(Coordinate ^coord)
					{
						if (IsCovered(coord, resultLineList))
						{
							return true;
						}
						if (IsCovered(coord, resultPolyList))
						{
							return true;
						}
						return false;
					}

					bool OverlayOp::IsCoveredByA(Coordinate ^coord)
					{
						if (IsCovered(coord, resultPolyList))
						{
							return true;
						}
						return false;
					}

					bool OverlayOp::IsCovered(Coordinate ^coord, IList ^geomList)
					{
						IEnumerator ^it = geomList->GetEnumerator();
						while (it->MoveNext())
						{
							IGeometry ^geom = safe_cast<IGeometry^>(it->Current);
							Locations ^loc = ptLocator->Locate(coord, geom);
							if (loc != Locations::Exterior)
							{
								return true;
							}
						}
						return false;
					}

					IGeometry ^OverlayOp::ComputeGeometry(IList ^resultPointList, IList ^resultLineList, IList ^resultPolyList)
					{
						ArrayList ^geomList = gcnew ArrayList();
						// element geometries of the result are always in the order Point,Curve,A
						//geomList.addAll(resultPointList);
						for each (Object ^obj in resultPointList)
						{
							geomList->Add(obj);
						}

						//geomList.addAll(resultLineList);
						for each (Object ^obj in resultLineList)
						{
							geomList->Add(obj);
						}

						//geomList.addAll(resultPolyList);
						for each (Object ^obj in resultPolyList)
						{
							geomList->Add(obj);
						}

						// build the most specific point possible
						return geomFact->BuildGeometry(geomList);
					}
				}
			}
		}
	}
}
