#include "BufferBuilder.h"
#include "OffsetCurveSetBuilder.h"
#include "BufferSubgraph.h"
#include "SubgraphDepthLocater.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace MapWindow::GeometriesGraph;
using namespace MapWindow::Analysis::Topology::Algorithm;
using namespace MapWindow::Analysis::Topology::Operation::Overlay;
using namespace MapWindow::Analysis::Topology::Noding;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Buffer
				{

					int BufferBuilder::DepthDelta(Label ^label)
					{
						Locations ^lLoc = label->GetLocation(0, Positions::Left);
						Locations ^rLoc = label->GetLocation(0, Positions::Right);
						if (lLoc == Locations::Interior && rLoc == Locations::Exterior)
						{
							return 1;
						}
						else if (lLoc == Locations::Exterior && rLoc == Locations::Interior)
						{
							return -1;
						}
						return 0;
					}

					BufferBuilder::BufferBuilder()
					{
					}

					int BufferBuilder::QuadrantSegments::get()
					{
						return quadrantSegments;
					}

					void BufferBuilder::QuadrantSegments::set(int value)
					{
						quadrantSegments = value;
					}

					PrecisionModel ^BufferBuilder::WorkingPrecisionModel::get()
					{
						return workingPrecisionModel;
					}

					void BufferBuilder::WorkingPrecisionModel::set(PrecisionModel ^value)
					{
						workingPrecisionModel = value;
					}

					BufferStyles ^BufferBuilder::EndCapStyle::get()
					{
						return endCapStyle;
					}

					void BufferBuilder::EndCapStyle::set(BufferStyles ^value)
					{
						endCapStyle = value;
					}

					IGeometry ^BufferBuilder::Buffer(IGeometry ^g, double distance)
					{
						PrecisionModel ^precisionModel = workingPrecisionModel;
						if (precisionModel == nullptr)
						{
							precisionModel = gcnew PrecisionModel(g->PrecisionModel);
						}

						// factory must be the same as the one used by the input
						geomFact = g->Factory;

						OffsetCurveBuilder ^curveBuilder = gcnew OffsetCurveBuilder(precisionModel, quadrantSegments);
						curveBuilder->EndCapStyle = endCapStyle;
						OffsetCurveSetBuilder ^curveSetBuilder = gcnew OffsetCurveSetBuilder(g, distance, curveBuilder);

						IList ^bufferSegStrList = curveSetBuilder->GetCurves();

						// short-circuit test
						if (bufferSegStrList->Count <= 0)
						{
							IGeometry ^emptyGeom = geomFact->CreateGeometryCollection(gcnew array<Geometry^>(0));
							return emptyGeom;
						}

						ComputeNodedEdges(bufferSegStrList, precisionModel);
						graph = gcnew PlanarGraph(gcnew OverlayNodeFactory());
						graph->AddEdges(edgeList->Edges);

						IList ^subgraphList = CreateSubgraphs(graph);
						PolygonBuilder ^polyBuilder = gcnew PolygonBuilder(geomFact);
						BuildSubgraphs(subgraphList, polyBuilder);
						IList ^resultPolyList = polyBuilder->Polygons;

						IGeometry ^resultGeom = geomFact->BuildGeometry(resultPolyList);
						return resultGeom;
					}

					INoder ^BufferBuilder::GetNoder(PrecisionModel ^precisionModel)
					{
						if (workingNoder != nullptr)
						{
							return workingNoder;
						}

						// otherwise use a fast (but non-robust) noder
						LineIntersector ^li = gcnew RobustLineIntersector();
						li->PrecisionModel = precisionModel;
						MCIndexNoder ^noder = gcnew MCIndexNoder(gcnew IntersectionAdder(li));
						return noder;
					}

					void BufferBuilder::ComputeNodedEdges(IList ^bufferSegStrList, PrecisionModel ^precisionModel)
					{
						INoder ^noder = GetNoder(precisionModel);
						noder->ComputeNodes(bufferSegStrList);
						IList ^nodedSegStrings = noder->GetNodedSubstrings();

						for each (Object ^obj in nodedSegStrings)
						{
							SegmentString ^segStr = safe_cast<SegmentString^>(obj);
							Label ^oldLabel = safe_cast<Label^>(segStr->Data);
							Edge ^edge = gcnew Edge(segStr->Coordinates, gcnew Label(oldLabel));
							InsertEdge(edge);
						}
					}

					void BufferBuilder::InsertEdge(Edge ^e)
					{
						//<FIX> MD 8 Oct 03  speed up identical edge lookup
						// fast lookup
						Edge ^existingEdge = edgeList->FindEqualEdge(e);

						// If an identical edge already exists, simply update its label
						if (existingEdge != nullptr)
						{
							Label ^existingLabel = existingEdge->Label;

							Label ^labelToMerge = e->Label;
							// check if new edge is in reverse direction to existing edge
							// if so, must flip the label before merging it
							if (!existingEdge->IsPointwiseEqual(e))
							{
								labelToMerge = gcnew Label(e->Label);
								labelToMerge->Flip();
							}
							existingLabel->Merge(labelToMerge);

							// compute new depth delta of sum of edges
							int mergeDelta = DepthDelta(labelToMerge);
							int existingDelta = existingEdge->DepthDelta;
							int newDelta = existingDelta + mergeDelta;
							existingEdge->DepthDelta = newDelta;
						}
						else
						{ // no matching existing edge was found
							// add this new edge to the list of edges in this graph
							//e.setName(name + edges.size());
							edgeList->Add(e);
							e->DepthDelta = DepthDelta(e->Label);
						}
					}

					IList ^BufferBuilder::CreateSubgraphs(PlanarGraph ^graph)
					{
						ArrayList ^subgraphList = gcnew ArrayList();
						for each (Object ^obj in graph->Nodes)
						{
							Node ^node = safe_cast<Node^>(obj);
							if (!node->IsVisited)
							{
								BufferSubgraph ^subgraph = gcnew BufferSubgraph();
								subgraph->Create(node);
								subgraphList->Add(subgraph);
							}
						}

						/*
						 * Sort the subgraphs in descending order of their rightmost coordinate.
						 * This ensures that when the Polygons for the subgraphs are built,
						 * subgraphs for shells will have been built before the subgraphs for
						 * any holes they contain.
						 */
						subgraphList->Sort();
						subgraphList->Reverse();
						return subgraphList;
					}

					void BufferBuilder::BuildSubgraphs(IList ^subgraphList, PolygonBuilder ^polyBuilder)
					{
						IList ^processedGraphs = gcnew ArrayList();
						for each (Object ^obj in subgraphList)
						{
							BufferSubgraph ^subgraph = safe_cast<BufferSubgraph^>(obj);
							Coordinate ^p = subgraph->RightMostCoordinate;
							SubgraphDepthLocater ^locater = gcnew SubgraphDepthLocater(processedGraphs);
							int outsideDepth = locater->GetDepth(p);
							subgraph->ComputeDepth(outsideDepth);
							subgraph->FindResultEdges();
							processedGraphs->Add(subgraph);
							polyBuilder->Add(subgraph->DirectedEdges, subgraph->Nodes);
						}
					}
				}
			}
		}
	}
}
