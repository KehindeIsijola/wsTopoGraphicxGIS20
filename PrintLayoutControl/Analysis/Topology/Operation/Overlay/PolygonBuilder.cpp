using namespace System;

#include "PolygonBuilder.h"
#include "MaximalEdgeRing.h"
#include "MinimalEdgeRing.h"

using namespace System::Collections;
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

					PolygonBuilder::PolygonBuilder(IGeometryFactory ^geometryFactory)
					{
						_geometryFactory = geometryFactory;
					}

					void PolygonBuilder::Add(PlanarGraph ^graph)
					{
						Add(graph->EdgeEnds, graph->NodeValues);
					}

					void PolygonBuilder::Add(IList ^dirEdges, IList ^nodes)
					{
						PlanarGraph::LinkResultDirectedEdges(nodes);
						IList ^maxEdgeRings = BuildMaximalEdgeRings(dirEdges);
						IList ^freeHoleList = gcnew ArrayList();
						IList ^edgeRings = BuildMinimalEdgeRings(maxEdgeRings, _shellList, freeHoleList);
						SortShellsAndHoles(edgeRings, _shellList, freeHoleList);
						PlaceFreeHoles(_shellList, freeHoleList);
						//Assert: every hole on freeHoleList has a shell assigned to it
					}

					IList ^PolygonBuilder::Polygons::get()
					{
						IList ^resultPolyList = ComputePolygons(_shellList);
						return resultPolyList;
					}

					IList ^PolygonBuilder::BuildMaximalEdgeRings(IEnumerable ^dirEdges)
					{
						IList ^maxEdgeRings = gcnew ArrayList();
						for (IEnumerator ^it = dirEdges->GetEnumerator(); it->MoveNext();)
						{
							DirectedEdge ^de = safe_cast<DirectedEdge^>(it->Current);
							if (!de->IsInResult || !de->Label->IsArea())
							{
								continue;
							}
							// if this edge has not yet been processed
							if (de->EdgeRing != nullptr)
							{
								continue;
							}
							MaximalEdgeRing ^er = gcnew MaximalEdgeRing(de, _geometryFactory);
							maxEdgeRings->Add(er);
							er->SetInResult();
						}
						return maxEdgeRings;
					}

					IList ^PolygonBuilder::BuildMinimalEdgeRings(IEnumerable ^maxEdgeRings, IList ^shellList, IList ^freeHoleList)
					{
						IList ^edgeRings = gcnew ArrayList();
						for (IEnumerator ^it = maxEdgeRings->GetEnumerator(); it->MoveNext();)
						{
							MaximalEdgeRing ^er = safe_cast<MaximalEdgeRing^>(it->Current);
							if (er->MaxNodeDegree > 2)
							{
								er->LinkDirectedEdgesForMinimalEdgeRings();
								IList ^minEdgeRings = er->BuildMinimalRings();
								// at this point we can go ahead and attempt to place holes, if this EdgeRing is a polygon
								EdgeRing ^shell = FindShell(minEdgeRings);
								if (shell != nullptr)
								{
									PlacePolygonHoles(shell, minEdgeRings);
									shellList->Add(shell);
								}
								else
								{
									// freeHoleList.addAll(minEdgeRings);
									for each (Object ^obj in minEdgeRings)
									{
										freeHoleList->Add(obj);
									}
								}
							}
							else
							{
								edgeRings->Add(er);
							}
						}
						return edgeRings;
					}

					EdgeRing ^PolygonBuilder::FindShell(IEnumerable ^minEdgeRings)
					{
						int shellCount = 0;
						EdgeRing ^shell = nullptr;
						for (IEnumerator ^it = minEdgeRings->GetEnumerator(); it->MoveNext();)
						{
							EdgeRing ^er = safe_cast<MinimalEdgeRing^>(it->Current);
							if (er->IsHole)
							{
								continue;
							}
							shell = er;
							shellCount++;
						}
						Assert::IsTrue(shellCount <= 1, "found two shells in MinimalEdgeRing list");
						return shell;
					}

					void PolygonBuilder::PlacePolygonHoles(EdgeRing ^shell, IEnumerable ^minEdgeRings)
					{
						for (IEnumerator ^it = minEdgeRings->GetEnumerator(); it->MoveNext();)
						{
							MinimalEdgeRing ^er = safe_cast<MinimalEdgeRing^>(it->Current);
							if (er->IsHole)
							{
								er->Shell = shell;
							}
						}
					}

					void PolygonBuilder::SortShellsAndHoles(IEnumerable ^edgeRings, IList ^shellList, IList ^freeHoleList)
					{
						for (IEnumerator ^it = edgeRings->GetEnumerator(); it->MoveNext();)
						{
							EdgeRing ^er = safe_cast<EdgeRing^>(it->Current);
							er->SetInResult();
							if (er->IsHole)
							{
								 freeHoleList->Add(er);
							}
							else
							{
								shellList->Add(er);
							}
						}
					}

					void PolygonBuilder::PlaceFreeHoles(IEnumerable ^shellList, IEnumerable ^freeHoleList)
					{
						for (IEnumerator ^it = freeHoleList->GetEnumerator(); it->MoveNext();)
						{
							EdgeRing ^hole = safe_cast<EdgeRing^>(it->Current);
							// only place this hole if it doesn't yet have a shell
							if (hole->Shell == nullptr)
							{
								EdgeRing ^shell = FindEdgeRingContaining(hole, shellList);
								Assert::IsTrue(shell != nullptr, "unable to assign hole to a shell");
								hole->Shell = shell;
							}
						}
					}

					EdgeRing ^PolygonBuilder::FindEdgeRingContaining(EdgeRing ^testEr, IEnumerable ^shellList)
					{
						ILinearRing ^teString = testEr->LinearRing;
						IEnvelope ^testEnv = teString->EnvelopeInternal;
						Coordinate ^testPt = teString->Coordinates[0];

						EdgeRing ^minShell = nullptr;
						IEnvelope ^minEnv = nullptr;
						for (IEnumerator ^it = shellList->GetEnumerator(); it->MoveNext();)
						{
							EdgeRing ^tryShell = safe_cast<EdgeRing^>(it->Current);
							ILinearRing ^tryRing = tryShell->LinearRing;
							IEnvelope ^tryEnv = tryRing->EnvelopeInternal;
							if (minShell != nullptr)
							{
								minEnv = minShell->LinearRing->EnvelopeInternal;
							}
							bool isContained = false;
							if (tryEnv->Contains(testEnv) && CGAlgorithms::IsPointInRing(testPt, tryRing->Coordinates))
							{
									isContained = true;
							}
							// check if this new containing ring is smaller than the current minimum ring
							if (isContained)
							{
								if (minShell == nullptr || minEnv->Contains(tryEnv))
								{
									minShell = tryShell;
								}
							}
						}
						return minShell;
					}

					IList ^PolygonBuilder::ComputePolygons(IEnumerable ^shellList)
					{
						IList ^resultPolyList = gcnew ArrayList();
						// add Polygons for all shells
						for (IEnumerator ^it = shellList->GetEnumerator(); it->MoveNext();)
						{
							EdgeRing ^er = safe_cast<EdgeRing^>(it->Current);
							IPolygon ^poly = er->ToPolygon(_geometryFactory);
							resultPolyList->Add(poly);
						}
						return resultPolyList;
					}

					bool PolygonBuilder::ContainsPoint(Coordinate ^p)
					{
						for (IEnumerator ^it = _shellList->GetEnumerator(); it->MoveNext();)
						{
							EdgeRing ^er = safe_cast<EdgeRing^>(it->Current);
							if (er->ContainsPoint(p))
							{
								return true;
							}
						}
						return false;
					}
				}
			}
		}
	}
}
