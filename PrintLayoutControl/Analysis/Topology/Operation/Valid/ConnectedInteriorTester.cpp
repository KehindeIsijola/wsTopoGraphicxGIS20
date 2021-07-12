using namespace System;

#include "ConnectedInteriorTester.h"

using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace MapWindow::Geometries;
using namespace MapWindow::GeometriesGraph;
using namespace MapWindow::Analysis::Topology::Operation::Overlay;
using namespace MapWindow::Analysis::Topology::Utilities;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Valid
				{

					Coordinate ^ConnectedInteriorTester::FindDifferentPoint(IEnumerable<Coordinate^> ^coord, Coordinate ^pt)
					{
						for each (Coordinate ^c in coord)
						{
							if (!c->Equals(pt))
							{
								return c;
							}
						}
						return nullptr;
					}

					ConnectedInteriorTester::ConnectedInteriorTester(GeometryGraph ^geomGraph)
					{
						_geomGraph = geomGraph;
					}

					Coordinate ^ConnectedInteriorTester::Coordinate::get()
					{
						return _disconnectedRingcoord;
					}

					bool ConnectedInteriorTester::IsInteriorsConnected()
					{
						// node the edges, in case holes touch the shell
						IList ^splitEdges = gcnew ArrayList();
						_geomGraph->ComputeSplitEdges(splitEdges);

						// form the edges into rings
						PlanarGraph ^graph = gcnew PlanarGraph(gcnew OverlayNodeFactory());
						graph->AddEdges(splitEdges);
						SetInteriorEdgesInResult(graph);
						graph->LinkResultDirectedEdges();
						IList ^edgeRings = BuildEdgeRings(graph->EdgeEnds);
						/*
						 * Mark all the edges for the edgeRings corresponding to the shells
						 * of the input polygons.  Notice only ONE ring gets marked for each shell.
						 */
						VisitShellInteriors(_geomGraph->Geometry, graph);

						/*
						 * If there are any unvisited shell edges
						 * (i.e. a ring which is not a hole and which has the interior
						 * of the parent area on the RHS)
						 * this means that one or more holes must have split the interior of the
						 * polygon into at least two pieces.  The polygon is thus invalid.
						 */
						return !HasUnvisitedShellEdge(edgeRings);
					}

					void ConnectedInteriorTester::SetInteriorEdgesInResult(PlanarGraph ^graph)
					{
						for each (DirectedEdge ^de in graph->EdgeEnds)
						{
							if (de->Label->GetLocation(0, Positions::Right) == Locations::Interior)
							{
								de->IsInResult = true;
							}
						}
					}

					IList ^ConnectedInteriorTester::BuildEdgeRings(IList ^dirEdges)
					{
						IList ^edgeRings = gcnew ArrayList();
						for each (DirectedEdge ^de in dirEdges)
						{
							// if this edge has not yet been processed
							if (de->IsInResult && de->EdgeRing == nullptr)
							{
								MaximalEdgeRing ^er = gcnew MaximalEdgeRing(de, _geometryFactory);

								er->LinkDirectedEdgesForMinimalEdgeRings();
								IList ^minEdgeRings = er->BuildMinimalRings();
								for each (Object ^o in minEdgeRings)
								{
									edgeRings->Add(o);
								}
							}
						}
						return edgeRings;
					}

					void ConnectedInteriorTester::VisitShellInteriors(IGeometry ^g, PlanarGraph ^graph)
					{
						if (dynamic_cast<Polygon^>(g) != nullptr)
						{
							Polygon ^p = safe_cast<Polygon^>(g);
							VisitInteriorRing(p->Shell, graph);
						}
						if (dynamic_cast<MultiPolygon^>(g) != nullptr)
						{
							MultiPolygon ^mp = safe_cast<MultiPolygon^>(g);
							for each (Polygon ^p in mp->Geometries)
							{
								VisitInteriorRing(p->Shell, graph);
							}
						}
					}

					void ConnectedInteriorTester::VisitInteriorRing(IBasicGeometry ^ring, PlanarGraph ^graph)
					{
						IList<Coordinate^> ^pts = ring->Coordinates;
						Coordinate ^pt0 = pts[0];
						/*
						 * Find first point in coord list different to initial point.
						 * Need special check since the first point may be repeated.
						 */
						Coordinate ^pt1 = FindDifferentPoint(pts, pt0);
						Edge ^e = graph->FindEdgeInSameDirection(pt0, pt1);
						DirectedEdge ^de = safe_cast<DirectedEdge^>(graph->FindEdgeEnd(e));
						DirectedEdge ^intDe = nullptr;
						if (de->Label->GetLocation(0, Positions::Right) == Locations::Interior)
						{
							intDe = de;
						}
						else if (de->Sym->Label->GetLocation(0, Positions::Right) == Locations::Interior)
						{
							intDe = de->Sym;
						}
						Assert::IsTrue(intDe != nullptr, "unable to find dirEdge with Interior on RHS");
						VisitLinkedDirectedEdges(intDe);
					}

					void ConnectedInteriorTester::VisitLinkedDirectedEdges(DirectedEdge ^start)
					{
						DirectedEdge ^startDe = start;
						DirectedEdge ^de = start;
						do
						{
							Assert::IsTrue(de != nullptr, "found null Directed Edge");
							de->IsVisited = true;
							de = de->Next;


						} while (de != startDe);
					}

					bool ConnectedInteriorTester::HasUnvisitedShellEdge(IList ^edgeRings)
					{
						for (int i = 0; i < edgeRings->Count; i++)
						{
							EdgeRing ^er = safe_cast<EdgeRing^>(edgeRings[i]);
							if (er->IsHole)
							{
								continue;
							}
							IList ^edges = er->Edges;
							DirectedEdge ^de = safe_cast<DirectedEdge^>(edges[0]);
							// don't check CW rings which are holes
							if (de->Label->GetLocation(0, Positions::Right) != Locations::Interior)
							{
								continue;
							}

							// must have a CW ring which surrounds the INT of the area, so check all
							// edges have been visited
							for (int j = 0; j < edges->Count; j++)
							{
								de = safe_cast<DirectedEdge^>(edges[j]);
								if (!de->IsVisited)
								{
									_disconnectedRingcoord = de->Coordinate;
									return true;
								}
							}
						}
						return false;
					}
				}
			}
		}
	}
}
