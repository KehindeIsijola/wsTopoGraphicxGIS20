#include "RelateComputer.h"
#include "EdgeEndBuilder.h"
#include "RelateNode.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace MapWindow::GeometriesGraph;
using namespace MapWindow::GeometriesGraph::Index;
using namespace MapWindow::Analysis::Topology::Algorithm;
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
				namespace Relate
				{

					RelateComputer::RelateComputer(array<GeometryGraph^> ^arg)
					{
						this->arg = arg;
					}

					IntersectionMatrix ^RelateComputer::ComputeIM()
					{
						IntersectionMatrix ^im = gcnew IntersectionMatrix();
						// since Geometries are finite and embedded in a 2-D space, the EE element must always be 2
						im->Set(Locations::Exterior, Locations::Exterior, Dimensions::Surface);

						// if the Geometries don't overlap there is nothing to do
						if (!arg[0]->Geometry.EnvelopeInternal.Intersects(arg[1]->Geometry.EnvelopeInternal))
						{
							ComputeDisjointIM(im);
							return im;
						}
						arg[0]->ComputeSelfNodes(li, false);
						arg[1]->ComputeSelfNodes(li, false);

						// compute intersections between edges of the two input geometries
						SegmentIntersector ^intersector = arg[0]->ComputeEdgeIntersections(arg[1], li, false);
						ComputeIntersectionNodes(0);
						ComputeIntersectionNodes(1);

						/*
						 * Copy the labelling for the nodes in the parent Geometries.  These override
						 * any labels determined by intersections between the geometries.
						 */
						CopyNodesAndLabels(0);
						CopyNodesAndLabels(1);

						// complete the labelling for any nodes which only have a label for a single point
						LabelIsolatedNodes();

						// If a proper intersection was found, we can set a lower bound on the IM.
						ComputeProperIntersectionIM(intersector, im);

						/*
						 * Now process improper intersections
						 * (eg where one or other of the geometries has a vertex at the intersection point)
						 * We need to compute the edge graph at all nodes to determine the IM.
						 */

						// build EdgeEnds for all intersections
						EdgeEndBuilder ^eeBuilder = gcnew EdgeEndBuilder();
						IList ^ee0 = eeBuilder->ComputeEdgeEnds(arg[0]->GetEdgeEnumerator());
						InsertEdgeEnds(ee0);
						IList ^ee1 = eeBuilder->ComputeEdgeEnds(arg[1]->GetEdgeEnumerator());
						InsertEdgeEnds(ee1);

						LabelNodeEdges();

						/*
						 * Compute the labeling for isolated components
						 * <br>
						 * Isolated components are components that do not touch any other components in the graph.
						 * They can be identified by the fact that they will
						 * contain labels containing ONLY a single element, the one for their parent point.
						 * We only need to check components contained in the input graphs, since
						 * isolated components will not have been replaced by new components formed by intersections.
						 */           
						LabelIsolatedEdges(0, 1);
						LabelIsolatedEdges(1, 0);

						// update the IM from all components
						UpdateIM(im);
						return im;
					}

					void RelateComputer::InsertEdgeEnds(IList ^ee)
					{
						for (IEnumerator ^i = ee->GetEnumerator(); i->MoveNext();)
						{
							EdgeEnd ^e = safe_cast<EdgeEnd^>(i->Current);
							nodes->Add(e);
						}
					}

					void RelateComputer::ComputeProperIntersectionIM(SegmentIntersector ^intersector, IntersectionMatrix ^im)
					{
						// If a proper intersection is found, we can set a lower bound on the IM.
						Dimensions ^dimA = arg[0]->Geometry.Dimension;
						Dimensions ^dimB = arg[1]->Geometry.Dimension;
						bool hasProper = intersector->HasProperIntersection;
						bool hasProperInterior = intersector->HasProperInteriorIntersection;

						// For Geometry's of dim 0 there can never be proper intersections.
						/*
						 * If edge segments of Areas properly intersect, the areas must properly overlap.
						 */
						if (dimA == Dimensions::Surface && dimB == Dimensions::Surface)
						{
							if (hasProper)
							{
								im->SetAtLeast("212101212");
							}
						}

						/*
						 * If an Line segment properly intersects an edge segment of an Area,
						 * it follows that the Interior of the Line intersects the Boundary of the Area.
						 * If the intersection is a proper <i>interior</i> intersection, then
						 * there is an Interior-Interior intersection too.
						 * Note that it does not follow that the Interior of the Line intersects the Exterior
						 * of the Area, since there may be another Area component which contains the rest of the Line.
						 */
						else if (dimA == Dimensions::Surface && dimB == Dimensions::Curve)
						{
							if (hasProper)
							{
								im->SetAtLeast("FFF0FFFF2");
							}
							if (hasProperInterior)
							{
								im->SetAtLeast("1FFFFF1FF");
							}
						}

						else if (dimA == Dimensions::Curve && dimB == Dimensions::Surface)
						{
							if (hasProper)
							{
								im->SetAtLeast("F0FFFFFF2");
							}
							if (hasProperInterior)
							{
								im->SetAtLeast("1F1FFFFFF");
							}
						}

						/* If edges of LineStrings properly intersect *in an interior point*, all
						   we can deduce is that
						   the interiors intersect.  (We can NOT deduce that the exteriors intersect,
						   since some other segments in the geometries might cover the points in the
						   neighbourhood of the intersection.)
						   It is important that the point be known to be an interior point of
						   both Geometries, since it is possible in a self-intersecting point to
						   have a proper intersection on one segment that is also a boundary point of another segment.
						*/
						else if (dimA == Dimensions::Curve && dimB == Dimensions::Curve)
						{
							if (hasProperInterior)
							{
								im->SetAtLeast("0FFFFFFFF");
							}
						}
					}

					void RelateComputer::CopyNodesAndLabels(int argIndex)
					{
						for (IEnumerator ^i = arg[argIndex]->GetNodeEnumerator(); i->MoveNext();)
						{
							Node ^graphNode = safe_cast<Node^>(i->Current);
							Node ^newNode = nodes->AddNode(graphNode->Coordinate);
							newNode->SetLabel(argIndex, graphNode->Label->GetLocation(argIndex));
						}
					}

					void RelateComputer::ComputeIntersectionNodes(int argIndex)
					{
						for (IEnumerator ^i = arg[argIndex]->GetEdgeEnumerator(); i->MoveNext();)
						{
							Edge ^e = safe_cast<Edge^>(i->Current);
							Locations ^eLoc = e->Label->GetLocation(argIndex);
							for (IEnumerator ^eiIt = e->EdgeIntersectionList->GetEnumerator(); eiIt->MoveNext();)
							{
								EdgeIntersection ^ei = safe_cast<EdgeIntersection^>(eiIt->Current);
								RelateNode ^n = safe_cast<RelateNode^>(nodes->AddNode(ei->Coordinate));
								if (eLoc == Locations::Boundary)
								{
									n->SetLabelBoundary(argIndex);
								}
								else
								{
									if (n->Label->IsNull(argIndex))
									{
										n->SetLabel(argIndex, Locations::Interior);
									}
								}
							}
						}
					}

					void RelateComputer::LabelIntersectionNodes(int argIndex)
					{
						for (IEnumerator ^i = arg[argIndex]->GetEdgeEnumerator(); i->MoveNext();)
						{
							Edge ^e = safe_cast<Edge^>(i->Current);
							Locations ^eLoc = e->Label->GetLocation(argIndex);
							for (IEnumerator ^eiIt = e->EdgeIntersectionList->GetEnumerator(); eiIt->MoveNext();)
							{
								EdgeIntersection ^ei = safe_cast<EdgeIntersection^>(eiIt->Current);
								RelateNode ^n = safe_cast<RelateNode^>(nodes->Find(ei->Coordinate));
								if (n->Label->IsNull(argIndex))
								{
									if (eLoc == Locations::Boundary)
									{
										 n->SetLabelBoundary(argIndex);
									}
									else
									{
										n->SetLabel(argIndex, Locations::Interior);
									}
								}
							}
						}
					}

					void RelateComputer::ComputeDisjointIM(IntersectionMatrix ^im)
					{
						IGeometry ^ga = arg[0]->Geometry;
						if (!ga->IsEmpty)
						{
							im->Set(Locations::Interior, Locations::Exterior, ga->Dimension);
							im->Set(Locations::Boundary, Locations::Exterior, ga->BoundaryDimension);
						}
						IGeometry ^gb = arg[1]->Geometry;
						if (!gb->IsEmpty)
						{
							im->Set(Locations::Exterior, Locations::Interior, gb->Dimension);
							im->Set(Locations::Exterior, Locations::Boundary, gb->BoundaryDimension);
						}
					}

					void RelateComputer::LabelNodeEdges()
					{
						for (IEnumerator ^ni = nodes->GetEnumerator(); ni->MoveNext();)
						{
							RelateNode ^node = safe_cast<RelateNode^>(ni->Current);
							node->Edges->ComputeLabelling(arg);
						}
					}

					void RelateComputer::UpdateIM(IntersectionMatrix ^im)
					{
						for (IEnumerator ^ei = isolatedEdges->GetEnumerator(); ei->MoveNext();)
						{
							Edge ^e = safe_cast<Edge^>(ei->Current);
							e->UpdateIM(im);
						}
						for (IEnumerator ^ni = nodes->GetEnumerator(); ni->MoveNext();)
						{
							RelateNode ^node = safe_cast<RelateNode^>(ni->Current);
							node->UpdateIM(im);
							node->UpdateIMFromEdges(im);
						}
					}

					void RelateComputer::LabelIsolatedEdges(int thisIndex, int targetIndex)
					{
						for (IEnumerator ^ei = arg[thisIndex]->GetEdgeEnumerator(); ei->MoveNext();)
						{
							Edge ^e = safe_cast<Edge^>(ei->Current);
							if (e->IsIsolated)
							{
								LabelIsolatedEdge(e, targetIndex, arg[targetIndex]->Geometry);
								isolatedEdges->Add(e);
							}
						}
					}

					void RelateComputer::LabelIsolatedEdge(Edge ^e, int targetIndex, IGeometry ^target)
					{
						// this won't work for GeometryCollections with both dim 2 and 1 geoms
						if (target->Dimension > 0)
						{
							// since edge is not in boundary, may not need the full generality of PointLocator?
							// Possibly should use ptInArea locator instead?  We probably know here
							// that the edge does not touch the bdy of the target Geometry
							Locations ^loc = ptLocator->Locate(e->Coordinate, target);
							e->Label->SetAllLocations(targetIndex, loc);
						}
						else
						{
							e->Label->SetAllLocations(targetIndex, Locations::Exterior);
						}
					}

					void RelateComputer::LabelIsolatedNodes()
					{
						for (IEnumerator ^ni = nodes->GetEnumerator(); ni->MoveNext();)
						{
							Node ^n = safe_cast<Node^>(ni->Current);
							Label ^label = n->Label;
							// isolated nodes should always have at least one point in their label
							Assert::IsTrue(label->GeometryCount > 0, "node with empty label found");
							if (n->IsIsolated)
							{
								if (label->IsNull(0))
								{
									 LabelIsolatedNode(n, 0);
								}
								else
								{
									LabelIsolatedNode(n, 1);
								}
							}
						}
					}

					void RelateComputer::LabelIsolatedNode(Node ^n, int targetIndex)
					{
						Locations ^loc = ptLocator->Locate(n->Coordinate, arg[targetIndex]->Geometry);
						n->Label->SetAllLocations(targetIndex, loc);
					}
				}
			}
		}
	}
}
