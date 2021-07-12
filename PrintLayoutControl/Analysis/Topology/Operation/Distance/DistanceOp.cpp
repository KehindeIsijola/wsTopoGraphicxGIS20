#include "DistanceOp.h"

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Geometries::Utilities;
using namespace TopoGraphicxGIS::Analysis::Topology::Algorithm;
namespace TopoGraphicxGIS
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Distance
				{

					double DistanceOp::Distance(Geometry ^g0, Geometry ^g1)
					{
						DistanceOp ^distOp = gcnew DistanceOp(g0, g1);
						return distOp->Distance();
					}

					bool DistanceOp::IsWithinDistance(Geometry ^g0, Geometry ^g1, double distance)
					{
						DistanceOp ^distOp = gcnew DistanceOp(g0, g1, distance);
						return distOp->Distance() <= distance;
					}

					array<Coordinate^> ^DistanceOp::ClosestPoints(Geometry ^g0, Geometry ^g1)
					{
						DistanceOp ^distOp = gcnew DistanceOp(g0, g1);
						return distOp->ClosestPoints();
					}

					DistanceOp::DistanceOp(Geometry ^g0, Geometry ^g1) : DistanceOp(g0, g1, 0)
					{
					}

					DistanceOp::DistanceOp(Geometry ^g0, Geometry ^g1, double terminateDistance)
					{
						_geom = gcnew array<Geometry^>(2);
						_geom[0] = g0;
						_geom[1] = g1;
						_terminateDistance = terminateDistance;
					}

					double DistanceOp::Distance()
					{
						ComputeMinDistance();
						return _minDistance;
					}

					array<Coordinate^> ^DistanceOp::ClosestPoints()
					{
						ComputeMinDistance();
						array<Coordinate^> ^closestPts = gcnew array<Coordinate^> {_minDistanceLocation[0]->Coordinate, _minDistanceLocation[1]->Coordinate};
						return closestPts;
					}

					array<GeometryLocation^> ^DistanceOp::ClosestLocations()
					{
						ComputeMinDistance();
						return _minDistanceLocation;
					}

					void DistanceOp::UpdateMinDistance(array<GeometryLocation^> ^locGeom, bool flip)
					{
						// if not set then don't update
						if (locGeom[0] == nullptr)
						{
							return;
						}
						if (flip)
						{
							_minDistanceLocation[0] = locGeom[1];
							_minDistanceLocation[1] = locGeom[0];
						}
						else
						{
							_minDistanceLocation[0] = locGeom[0];
							_minDistanceLocation[1] = locGeom[1];
						}
					}

					void DistanceOp::ComputeMinDistance()
					{
						if (_minDistanceLocation != nullptr)
						{
							return;
						}
						_minDistanceLocation = gcnew array<GeometryLocation^>(2);
						ComputeContainmentDistance();
						if (_minDistance <= _terminateDistance)
						{
							return;
						}
						ComputeLineDistance();
					}

					void DistanceOp::ComputeContainmentDistance()
					{
						Collections::IList ^polys0 = PolygonExtracter::GetPolygons(_geom[0]);
						Collections::IList ^polys1 = PolygonExtracter::GetPolygons(_geom[1]);

						array<GeometryLocation^> ^locPtPoly = gcnew array<GeometryLocation^>(2);
						// test if either point is wholely inside the other
						if (polys1->Count > 0)
						{
							Collections::IList ^insideLocs0 = ConnectedElementLocationFilter::GetLocations(_geom[0]);
							ComputeInside(insideLocs0, polys1, locPtPoly);
							if (_minDistance <= _terminateDistance)
							{
								_minDistanceLocation[0] = locPtPoly[0];
								_minDistanceLocation[1] = locPtPoly[1];
								return;
							}
						}
						if (polys0->Count > 0)
						{
							Collections::IList ^insideLocs1 = ConnectedElementLocationFilter::GetLocations(_geom[1]);
							ComputeInside(insideLocs1, polys0, locPtPoly);
							if (_minDistance <= _terminateDistance)
							{
								// flip locations, since we are testing geom 1 VS geom 0
								_minDistanceLocation[0] = locPtPoly[1];
								_minDistanceLocation[1] = locPtPoly[0];
								return;
							}
						}
					}

					void DistanceOp::ComputeInside(Collections::IList ^locs, Collections::IList ^polys, array<GeometryLocation^> ^locPtPoly)
					{
						for (int i = 0; i < locs->Count; i++)
						{
							GeometryLocation ^loc = safe_cast<GeometryLocation^>(locs[i]);
							for (int j = 0; j < polys->Count; j++)
							{
								Polygon ^poly = safe_cast<Polygon^>(polys[j]);
								ComputeInside(loc, poly, locPtPoly);
								if (_minDistance <= _terminateDistance)
								{
									return;
								}
							}
						}
					}

					void DistanceOp::ComputeInside(GeometryLocation ^ptLoc, Geometry ^poly, array<GeometryLocation^> ^locPtPoly)
					{
						Coordinate ^pt = ptLoc->Coordinate;
						if (Locations::Exterior == _ptLocator->Locate(pt, poly))
						{
							return;
						}
						_minDistance = 0.0;
						locPtPoly[0] = ptLoc;
						GeometryLocation ^locPoly = gcnew GeometryLocation(poly, pt);
						locPtPoly[1] = locPoly;
						return;
					}

					void DistanceOp::ComputeLineDistance()
					{
						array<GeometryLocation^> ^locGeom = gcnew array<GeometryLocation^>(2);

						/*
						 * Geometries are not wholely inside, so compute distance from lines and points
						 * of one to lines and points of the other
						 */
						Collections::IList ^lines0 = LinearComponentExtracter::GetLines(_geom[0]);
						Collections::IList ^lines1 = LinearComponentExtracter::GetLines(_geom[1]);

						Collections::IList ^pts0 = PointExtracter::GetPoints(_geom[0]);
						Collections::IList ^pts1 = PointExtracter::GetPoints(_geom[1]);

						// bail whenever minDistance goes to zero, since it can't get any less
						ComputeMinDistanceLines(lines0, lines1, locGeom);
						UpdateMinDistance(locGeom, false);
						if (_minDistance <= _terminateDistance)
						{
							return;
						}

						locGeom[0] = nullptr;
						locGeom[1] = nullptr;
						ComputeMinDistanceLinesPoints(lines0, pts1, locGeom);
						UpdateMinDistance(locGeom, false);
						if (_minDistance <= _terminateDistance)
						{
							return;
						}

						locGeom[0] = nullptr;
						locGeom[1] = nullptr;
						ComputeMinDistanceLinesPoints(lines1, pts0, locGeom);
						UpdateMinDistance(locGeom, true);
						if (_minDistance <= _terminateDistance)
						{
							return;
						}

						locGeom[0] = nullptr;
						locGeom[1] = nullptr;
						ComputeMinDistancePoints(pts0, pts1, locGeom);
						UpdateMinDistance(locGeom, false);
					}

					void DistanceOp::ComputeMinDistanceLines(Collections::IList ^lines0, Collections::IList ^lines1, array<GeometryLocation^> ^locGeom)
					{
						for (int i = 0; i < lines0->Count; i++)
						{
							LineString ^line0 = safe_cast<LineString^>(lines0[i]);
							for (int j = 0; j < lines1->Count; j++)
							{
								LineString ^line1 = safe_cast<LineString^>(lines1[j]);
								ComputeMinDistance(line0, line1, locGeom);
								if (_minDistance <= _terminateDistance)
								{
									return;
								}
							}
						}
					}

					void DistanceOp::ComputeMinDistancePoints(Collections::IList ^points0, Collections::IList ^points1, array<GeometryLocation^> ^locGeom)
					{
						for (int i = 0; i < points0->Count; i++)
						{
							Drawing::Point ^pt0 = safe_cast<Point^>(points0[i]);
							for (int j = 0; j < points1->Count; j++)
							{
								Point ^pt1 = safe_cast<Point^>(points1[j]);
								double dist = pt0->Coordinate.Distance(pt1->Coordinate);
								if (dist < _minDistance)
								{
									_minDistance = dist;
									// this is wrong - need to determine closest points on both segments!!!
									locGeom[0] = gcnew GeometryLocation(pt0, 0, pt0->Coordinate);
									locGeom[1] = gcnew GeometryLocation(pt1, 0, pt1->Coordinate);
								}
								if (_minDistance <= _terminateDistance)
								{
									return;
								}
							}
						}
					}

					void DistanceOp::ComputeMinDistanceLinesPoints(Collections::IList ^lines, Collections::IList ^points, array<GeometryLocation^> ^locGeom)
					{
						for (int i = 0; i < lines->Count; i++)
						{
							LineString ^line = safe_cast<LineString^>(lines[i]);
							for (int j = 0; j < points->Count; j++)
							{
								Point ^pt = safe_cast<Point^>(points[j]);
								ComputeMinDistance(line, pt, locGeom);
								if (_minDistance <= _terminateDistance)
								{
									return;
								}
							}
						}
					}

					void DistanceOp::ComputeMinDistance(ILineString ^line0, ILineString ^line1, array<GeometryLocation^> ^locGeom)
					{
						if (line0->EnvelopeInternal.Distance(line1->EnvelopeInternal) > _minDistance)
						{
							return;
						}
						Generic::IList<Coordinate^> ^coord0 = line0->Coordinates;
						Generic::IList<Coordinate^> ^coord1 = line1->Coordinates;
						// brute force approach!
						for (int i = 0; i < coord0->Count - 1; i++)
						{
							for (int j = 0; j < coord1->Count - 1; j++)
							{
								double dist = CGAlgorithms::DistanceLineLine(coord0[i], coord0[i + 1], coord1[j], coord1[j + 1]);
								if (dist < _minDistance)
								{
									_minDistance = dist;
									LineSegment ^seg0 = gcnew LineSegment(coord0[i], coord0[i + 1]);
									LineSegment ^seg1 = gcnew LineSegment(coord1[j], coord1[j + 1]);
									array<Coordinate^> ^closestPt = seg0->ClosestPoints(seg1);
									locGeom[0] = gcnew GeometryLocation(line0, i, gcnew Coordinate(closestPt[0]));
									locGeom[1] = gcnew GeometryLocation(line1, j, gcnew Coordinate(closestPt[1]));
								}
								if (_minDistance <= _terminateDistance)
								{
									return;
								}
							}
						}
					}

					void DistanceOp::ComputeMinDistance(ILineString ^line, Point ^pt, array<GeometryLocation^> ^locGeom)
					{
						if (line->EnvelopeInternal.Distance(pt->EnvelopeInternal) > _minDistance)
						{
							return;
						}
						Generic::IList<Coordinate^> ^coord0 = line->Coordinates;
						Coordinate ^coord = pt->Coordinate;
						// brute force approach!
						for (int i = 0; i < coord0->Count - 1; i++)
						{
							double dist = CGAlgorithms::DistancePointLine(coord, coord0[i], coord0[i + 1]);
							if (dist < _minDistance)
							{
								_minDistance = dist;
								LineSegment ^seg = gcnew LineSegment(coord0[i], coord0[i + 1]);
								Coordinate ^segClosestPoint = gcnew Coordinate(seg->ClosestPoint(coord));
								locGeom[0] = gcnew GeometryLocation(line, i, segClosestPoint);
								locGeom[1] = gcnew GeometryLocation(pt, 0, coord);
							}
							if (_minDistance <= _terminateDistance)
							{
								return;
							}
						}
					}
				}
			}
		}
	}
}
