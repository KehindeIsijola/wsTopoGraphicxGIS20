#include "LineBuilder.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace MapWindow::GeometriesGraph;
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
				namespace Overlay
				{

					LineBuilder::LineBuilder(OverlayOp ^op, IGeometryFactory ^geometryFactory, PointLocator ^ptLocator)
					{
						this->op = op;
						this->geometryFactory = geometryFactory;
						this->ptLocator = ptLocator;
					}

					IList ^LineBuilder::Build(SpatialFunctions opCode)
					{
						FindCoveredLineEdges();
						CollectLines(opCode);
						BuildLines(opCode);
						return resultLineList;
					}

					void LineBuilder::FindCoveredLineEdges()
					{
						// first set covered for all L edges at nodes which have A edges too
						IEnumerator ^nodeit = op->Graph->Nodes->GetEnumerator();
						while (nodeit->MoveNext())
						{
							Node ^node = safe_cast<Node^>(nodeit->Current);
							(safe_cast<DirectedEdgeStar^>(node->Edges))->FindCoveredLineEdges();
						}

						/*
						 * For all Curve edges which weren't handled by the above,
						 * use a point-in-poly test to determine whether they are covered
						 */
						IEnumerator ^it = op->Graph->EdgeEnds->GetEnumerator();
						while (it->MoveNext())
						{
							DirectedEdge ^de = safe_cast<DirectedEdge^>(it->Current);
							Edge ^e = de->Edge;
							if (de->IsLineEdge && !e->IsCoveredSet)
							{
								bool isCovered = op->IsCoveredByA(de->Coordinate);
								e->IsCovered = isCovered;
							}
						}
					}

					void LineBuilder::CollectLines(SpatialFunctions opCode)
					{
						IEnumerator ^it = op->Graph->EdgeEnds->GetEnumerator();
						while (it->MoveNext())
						{
							DirectedEdge ^de = safe_cast<DirectedEdge^>(it->Current);
							CollectLineEdge(de, opCode, lineEdgesList);
							CollectBoundaryTouchEdge(de, opCode, lineEdgesList);
						}
					}

					void LineBuilder::CollectLineEdge(DirectedEdge ^de, SpatialFunctions opCode, IList ^edges)
					{
						Label ^label = de->Label;
						Edge ^e = de->Edge;
						// include Curve edges which are in the result
						if (de->IsLineEdge)
						{
							if (!de->IsVisited && OverlayOp::IsResultOfOp(label, opCode) && !e->IsCovered)
							{
								edges->Add(e);
								de->VisitedEdge = true;
							}
						}
					}

					void LineBuilder::CollectBoundaryTouchEdge(DirectedEdge ^de, SpatialFunctions opCode, IList ^edges)
					{
						Label ^label = de->Label;
						if (de->IsLineEdge)
						{
							return; // only interested in area edges
						}
						if (de->IsVisited)
						{
							return; // already processed
						}
						if (de->IsInteriorAreaEdge)
						{
							return; // added to handle dimensional collapses
						}
						if (de->Edge->IsInResult)
						{
							return; // if the edge linework is already included, don't include it again
						}

						// sanity check for labelling of result edgerings
						Assert::IsTrue(!(de->IsInResult || de->Sym->IsInResult) || !de->Edge->IsInResult);
						// include the linework if it's in the result of the operation
						if (OverlayOp::IsResultOfOp(label, opCode) && opCode == SpatialFunctions::Intersection)
						{
							edges->Add(de->Edge);
							de->VisitedEdge = true;
						}
					}

					void LineBuilder::BuildLines(SpatialFunctions opCode)
					{
						for (IEnumerator ^it = lineEdgesList->GetEnumerator(); it->MoveNext();)
						{
							Edge ^e = safe_cast<Edge^>(it->Current);
							ILineString ^line = geometryFactory->CreateLineString(e->Coordinates);
							resultLineList->Add(line);
							e->IsInResult = true;
						}
					}

					void LineBuilder::LabelIsolatedLines(IList ^edgesList)
					{
						IEnumerator ^it = edgesList->GetEnumerator();
						while (it->MoveNext())
						{
							Edge ^e = safe_cast<Edge^>(it->Current);
							Label ^label = e->Label;
							if (e->IsIsolated)
							{
								if (label->IsNull(0))
								{
									 LabelIsolatedLine(e, 0);
								}
								else
								{
									LabelIsolatedLine(e, 1);
								}
							}
						}
					}

					void LineBuilder::LabelIsolatedLine(Edge ^e, int targetIndex)
					{
						Locations ^loc = ptLocator->Locate(e->Coordinate, op->GetArgGeometry(targetIndex));
						e->Label->SetLocation(targetIndex, loc);
					}
				}
			}
		}
	}
}
