#include "IsValidOp.h"
#include "TopologyValidationError.h"
#include "ConsistentAreaTester.h"
#include "QuadtreeNestedRingTester.h"
#include "ConnectedInteriorTester.h"

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace Iesi::Collections;
using namespace MapWindow::Analysis::Topology::Algorithm;
using namespace MapWindow::Analysis::Topology::Utilities;
using namespace MapWindow::Geometries;
using namespace MapWindow::GeometriesGraph;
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

					bool IsValidOp::IsValidCoordinate(Coordinate ^coord)
					{
						if (Double::IsNaN(coord->X))
						{
							return false;
						}
						if (Double::IsInfinity(coord->X))
						{
							return false;
						}
						if (Double::IsNaN(coord->Y))
						{
							return false;
						}
						if (Double::IsInfinity(coord->Y))
						{
							return false;
						}
						return true;
					}

					Coordinate ^IsValidOp::FindPointNotNode(IList<Coordinate^> ^testCoords, ILinearRing ^searchRing, GeometryGraph ^graph)
					{
						// find edge corresponding to searchRing.
						Edge ^searchEdge = graph->FindEdge(searchRing);
						// find a point in the testCoords which is not a node of the searchRing
						EdgeIntersectionList ^eiList = searchEdge->EdgeIntersectionList;
						// somewhat inefficient - is there a better way? (Use a node map, for instance?)
						for each (Coordinate ^pt in testCoords)
						{
							if (!eiList->IsIntersection(pt))
							{
								return pt;
							}
						}
						return nullptr;
					}

					IsValidOp::IsValidOp(Geometry ^parentGeometry)
					{
						this->parentGeometry = parentGeometry;
					}

					bool IsValidOp::IsSelfTouchingRingFormingHoleValid::get()
					{
						return _isSelfTouchingRingFormingHoleValid;
					}

					void IsValidOp::IsSelfTouchingRingFormingHoleValid::set(bool value)
					{
						_isSelfTouchingRingFormingHoleValid = value;
					}

					bool IsValidOp::IsValid::get()
					{
						CheckValid(parentGeometry);
						return _validErr == nullptr;
					}

					TopologyValidationError ^IsValidOp::ValidationError::get()
					{
						CheckValid(parentGeometry);
						return _validErr;
					}

					void IsValidOp::CheckValid(IGeometry ^g)
					{

						_validErr = nullptr;

						if (g->IsEmpty)
						{
							return;
						}
						CheckValidCoordinates(g);
						if (dynamic_cast<ILineString^>(g) != nullptr)
						{
							CheckValidLineString(g);
						}
						ILinearRing ^r = dynamic_cast<ILinearRing^>(g);
						if (r != nullptr)
						{
							CheckValidRing(r);
						}
						IPolygon ^p = dynamic_cast<IPolygon^>(g);
						if (p != nullptr)
						{
							CheckValidPolygon(p);
						}
						IMultiPolygon ^mp = dynamic_cast<IMultiPolygon^>(g);
						if (mp != nullptr)
						{
							CheckValidMultipolygon(mp);
						}
						else
						{
							IGeometryCollection ^gc = dynamic_cast<IGeometryCollection^>(g);
							if (gc != nullptr)
							{
								CheckValidCollection(gc);
							}
						}

					}

					void IsValidOp::CheckValidCoordinates(IBasicGeometry ^g)
					{
						CheckInvalidCoordinates(g->Coordinates);
					}

					void IsValidOp::CheckValidLineString(IGeometry ^g)
					{
						GeometryGraph ^graph = gcnew GeometryGraph(0, g);
						CheckTooFewPoints(graph);
					}

					void IsValidOp::CheckValidRing(ILinearRing ^g)
					{
						CheckClosedRing(g);
						if (_validErr != nullptr)
						{
							return;
						}
						GeometryGraph ^graph = gcnew GeometryGraph(0, g);
						LineIntersector ^li = gcnew RobustLineIntersector();
						graph->ComputeSelfNodes(li, true);
						CheckNoSelfIntersectingRings(graph);
					}

					void IsValidOp::CheckValidPolygon(IPolygon ^g)
					{

						CheckClosedRings(g);
						if (_validErr != nullptr)
						{
							return;
						}

						GeometryGraph ^graph = gcnew GeometryGraph(0, g);
						CheckConsistentArea(graph);
						if (_validErr != nullptr)
						{
							return;
						}
						if (!IsSelfTouchingRingFormingHoleValid)
						{
							CheckNoSelfIntersectingRings(graph);
							if (_validErr != nullptr)
							{
								return;
							}
						}
						CheckHolesInShell(g, graph);
						if (_validErr != nullptr)
						{
							return;
						}
						CheckHolesNotNested(g, graph);
						if (_validErr != nullptr)
						{
							return;
						}
						CheckConnectedInteriors(graph);
					}

					void IsValidOp::CheckValidMultipolygon(IMultiPolygon ^g)
					{
						for each (Polygon ^p in g->Geometries)
						{
							CheckInvalidCoordinates(p);
							if (_validErr != nullptr)
							{
								return;
							}
							CheckClosedRings(p);
							if (_validErr != nullptr)
							{
								return;
							}
						}

						GeometryGraph ^graph = gcnew GeometryGraph(0, g);
						CheckTooFewPoints(graph);
						if (_validErr != nullptr)
						{
							return;
						}
						CheckConsistentArea(graph);
						if (_validErr != nullptr)
						{
							return;
						}
						if (!IsSelfTouchingRingFormingHoleValid)
						{
							CheckNoSelfIntersectingRings(graph);
							if (_validErr != nullptr)
							{
								return;
							}
						}
						for each (Polygon ^p in g->Geometries)
						{
							CheckHolesInShell(p, graph);
							if (_validErr != nullptr)
							{
								return;
							}
						}
						for each (Polygon ^p in g->Geometries)
						{
							CheckHolesNotNested(p, graph);
							if (_validErr != nullptr)
							{
								return;
							}
						}
						CheckShellsNotNested(g, graph);
						if (_validErr != nullptr)
						{
							return;
						}
						CheckConnectedInteriors(graph);
					}

					void IsValidOp::CheckValidCollection(IGeometryCollection ^gc)
					{
						for each (Geometry ^g in gc->Geometries)
						{
							CheckValid(g);
							if (_validErr != nullptr)
							{
								return;
							}
						}
					}

					void IsValidOp::CheckInvalidCoordinates(IEnumerable<Coordinate^> ^coords)
					{
						for each (Coordinate ^c in coords)
						{
							if (!IsValidCoordinate(c))
							{
								_validErr = gcnew TopologyValidationError(TopologyValidationErrors::InvalidCoordinate, c);
								return;
							}
						}
					}

					void IsValidOp::CheckInvalidCoordinates(IPolygon ^poly)
					{
						CheckInvalidCoordinates(poly->Shell.Coordinates);
						if (_validErr != nullptr)
						{
							return;
						}
						for each (LineString ^ls in poly->Holes)
						{
							CheckInvalidCoordinates(ls->Coordinates);
							if (_validErr != nullptr)
							{
								return;
							}
						}
					}

					void IsValidOp::CheckClosedRings(IPolygon ^poly)
					{
						CheckClosedRing(poly->Shell);
						if (_validErr != nullptr)
						{
							return;
						}
						for each (LineString ^ls in poly->Holes)
						{
							CheckClosedRing(safe_cast<LinearRing^>(ls));
							if (_validErr != nullptr)
							{
								return;
							}
						}
					}

					void IsValidOp::CheckClosedRing(ILinearRing ^ring)
					{
						if (!ring->IsClosed)
						{
							_validErr = gcnew TopologyValidationError(TopologyValidationErrors::RingNotClosed, ring->Coordinates[0]);
						}
					}

					void IsValidOp::CheckTooFewPoints(GeometryGraph ^graph)
					{
						if (graph->HasTooFewPoints)
						{
							_validErr = gcnew TopologyValidationError(TopologyValidationErrors::TooFewPoints, graph->InvalidPoint);
							return;
						}
					}

					void IsValidOp::CheckConsistentArea(GeometryGraph ^graph)
					{
						ConsistentAreaTester ^cat = gcnew ConsistentAreaTester(graph);
						bool isValidArea = cat->IsNodeConsistentArea;
						if (!isValidArea)
						{
							_validErr = gcnew TopologyValidationError(TopologyValidationErrors::SelfIntersection, cat->InvalidPoint);
							return;
						}
						if (cat->HasDuplicateRings)
						{
							_validErr = gcnew TopologyValidationError(TopologyValidationErrors::DuplicateRings, cat->InvalidPoint);
							return;
						}
					}

					void IsValidOp::CheckNoSelfIntersectingRings(GeometryGraph ^graph)
					{
						for (IEnumerator ^i = graph->GetEdgeEnumerator(); i->MoveNext();)
						{
							Edge ^e = safe_cast<Edge^>(i->Current);
							CheckNoSelfIntersectingRing(e->EdgeIntersectionList);
							if (_validErr != nullptr)
							{
								return;
							}
						}
					}

					void IsValidOp::CheckNoSelfIntersectingRing(EdgeIntersectionList ^eiList)
					{
						ISet ^nodeSet = gcnew ListSet();
						bool isFirst = true;
						for each (EdgeIntersection ^ei in eiList)
						{
							if (isFirst)
							{
								isFirst = false;
								continue;
							}
							if (nodeSet->Contains(ei->Coordinate))
							{
								_validErr = gcnew TopologyValidationError(TopologyValidationErrors::RingSelfIntersection, ei->Coordinate);
								return;
							}
							nodeSet->Add(ei->Coordinate);
						}
					}

					void IsValidOp::CheckHolesInShell(IPolygon ^p, GeometryGraph ^graph)
					{
						ILinearRing ^shell = p->Shell;

						IPointInRing ^pir = gcnew McPointInRing(shell);
						for (int i = 0; i < p->NumHoles; i++)
						{
							LinearRing ^hole = safe_cast<LinearRing^>(p->GetInteriorRingN(i));
							Coordinate ^holePt = FindPointNotNode(hole->Coordinates, shell, graph);

							/*
							 * If no non-node hole vertex can be found, the hole must
							 * split the polygon into disconnected interiors.
							 * This will be caught by a subsequent check.
							 */
							if (holePt == nullptr)
							{
								return;
							}

							bool outside = !pir->IsInside(holePt);
							if (outside)
							{
								_validErr = gcnew TopologyValidationError(TopologyValidationErrors::HoleOutsideShell, holePt);
								return;
							}
						}
					}

					void IsValidOp::CheckHolesNotNested(IPolygon ^p, GeometryGraph ^graph)
					{
						QuadtreeNestedRingTester ^nestedTester = gcnew QuadtreeNestedRingTester(graph);
						for each (LinearRing ^innerHole in p->Holes)
						{
							nestedTester->Add(innerHole);
						}
						bool isNonNested = nestedTester->IsNonNested();
						if (!isNonNested)
						{
							_validErr = gcnew TopologyValidationError(TopologyValidationErrors::NestedHoles, nestedTester->NestedPoint);
						}
					}

					void IsValidOp::CheckShellsNotNested(IGeometry ^mp, GeometryGraph ^graph)
					{
						for (int i = 0; i < mp->NumGeometries; i++)
						{
							Polygon ^p = safe_cast<Polygon^>(mp->GetGeometryN(i));
							LinearRing ^shell = safe_cast<LinearRing^>(p->ExteriorRing);
							for (int j = 0; j < mp->NumGeometries; j++)
							{
								if (i == j)
								{
									continue;
								}
								Polygon ^p2 = safe_cast<Polygon^>(mp->GetGeometryN(j));
								CheckShellNotNested(shell, p2, graph);
								if (_validErr != nullptr)
								{
									return;
								}
							}
						}
					}

					void IsValidOp::CheckShellNotNested(LinearRing ^shell, Polygon ^p, GeometryGraph ^graph)
					{
						IList<Coordinate^> ^shellPts = shell->Coordinates;
						// test if shell is inside polygon shell
						LinearRing ^polyShell = safe_cast<LinearRing^>(p->ExteriorRing);
						IList<Coordinate^> ^polyPts = polyShell->Coordinates;
						Coordinate ^shellPt = FindPointNotNode(shellPts, polyShell, graph);
						// if no point could be found, we can assume that the shell is outside the polygon
						if (shellPt == nullptr)
						{
							return;
						}
						bool insidePolyShell = CGAlgorithms::IsPointInRing(shellPt, polyPts);
						if (!insidePolyShell)
						{
							return;
						}
						// if no holes, this is an error!
						if (p->NumHoles <= 0)
						{
							_validErr = gcnew TopologyValidationError(TopologyValidationErrors::NestedShells, shellPt);
							return;
						}

						/*
						 * Check if the shell is inside one of the holes.
						 * This is the case if one of the calls to checkShellInsideHole
						 * returns a null coordinate.
						 * Otherwise, the shell is not properly contained in a hole, which is an error.
						 */
						Coordinate ^badNestedPt = nullptr;
						for (int i = 0; i < p->NumHoles; i++)
						{
							LinearRing ^hole = safe_cast<LinearRing^>(p->GetInteriorRingN(i));
							badNestedPt = CheckShellInsideHole(shell, hole, graph);
							if (badNestedPt == nullptr)
							{
								return;
							}
						}
						_validErr = gcnew TopologyValidationError(TopologyValidationErrors::NestedShells, badNestedPt);
					}

					Coordinate ^IsValidOp::CheckShellInsideHole(LinearRing ^shell, LinearRing ^hole, GeometryGraph ^graph)
					{
						IList<Coordinate^> ^shellPts = shell->Coordinates;
						IList<Coordinate^> ^holePts = hole->Coordinates;
						// TODO: improve performance of this - by sorting pointlists?
						Coordinate ^shellPt = FindPointNotNode(shellPts, hole, graph);
						// if point is on shell but not hole, check that the shell is inside the hole
						if (shellPt != nullptr)
						{
							bool insideHole = CGAlgorithms::IsPointInRing(shellPt, holePts);
							if (!insideHole)
							{
								return shellPt;
							}
						}
						Coordinate ^holePt = FindPointNotNode(holePts, shell, graph);
						// if point is on hole but not shell, check that the hole is outside the shell
						if (holePt != nullptr)
						{
							bool insideShell = CGAlgorithms::IsPointInRing(holePt, shellPts);
							if (insideShell)
							{
								return holePt;
							}
							return nullptr;
						}
						Assert::ShouldNeverReachHere("points in shell and hole appear to be equal");
						return nullptr;
					}

					void IsValidOp::CheckConnectedInteriors(GeometryGraph ^graph)
					{
						ConnectedInteriorTester ^cit = gcnew ConnectedInteriorTester(graph);
						if (!cit->IsInteriorsConnected())
						{
							_validErr = gcnew TopologyValidationError(TopologyValidationErrors::DisconnectedInteriors, cit->Coordinate);
						}
					}
				}
			}
		}
	}
}
