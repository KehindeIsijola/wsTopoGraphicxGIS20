#include "OffsetCurveSetBuilder.h"
#include "OffsetCurveBuilder.h"

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace MapWindow::Geometries;
using namespace MapWindow::GeometriesGraph;
using namespace MapWindow::Analysis::Topology::Algorithm;
using namespace MapWindow::Analysis::Topology::Noding;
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

					OffsetCurveSetBuilder::OffsetCurveSetBuilder(IGeometry ^inputGeom, double distance, OffsetCurveBuilder ^curveBuilder)
					{
						_inputGeom = inputGeom;
						_distance = distance;
						_curveBuilder = curveBuilder;
					}

					IList ^OffsetCurveSetBuilder::GetCurves()
					{
						Add(_inputGeom);
						return _curveList;
					}

					void OffsetCurveSetBuilder::AddCurves(IEnumerable ^lineList, Locations ^leftLoc, Locations ^rightLoc)
					{
						for (IEnumerator ^i = lineList->GetEnumerator(); i->MoveNext();)
						{
							AddCurve(dynamic_cast<IList<Coordinate^>^>(i->Current), leftLoc, rightLoc);
						}
					}

					void OffsetCurveSetBuilder::AddCurve(IList<Coordinate^> ^coord, Locations ^leftLoc, Locations ^rightLoc)
					{
						// don't add null curves!
						if (coord->Count < 2)
						{
							return;
						}
						// add the edge for a coordinate list which is a raw offset curve
						SegmentString ^e = gcnew SegmentString(coord, gcnew Label(0, Locations::Boundary, leftLoc, rightLoc));
						_curveList->Add(e);
					}

					void OffsetCurveSetBuilder::Add(IGeometry ^g)
					{
						if (g->IsEmpty)
						{
							return;
						}
						if (dynamic_cast<Polygon^>(g) != nullptr)
						{
							AddPolygon(safe_cast<Polygon^>(g));
						}
						// LineString also handles LinearRings
						else if (dynamic_cast<LineString^>(g) != nullptr)
						{
							AddLineString(safe_cast<LineString^>(g));
						}
						else if (dynamic_cast<Point^>(g) != nullptr)
						{
							AddPoint(safe_cast<Point^>(g));
						}
						else if (dynamic_cast<MultiPoint^>(g) != nullptr)
						{
							AddCollection(safe_cast<MultiPoint^>(g));
						}
						else if (dynamic_cast<MultiLineString^>(g) != nullptr)
						{
							AddCollection(safe_cast<MultiLineString^>(g));
						}
						else if (dynamic_cast<MultiPolygon^>(g) != nullptr)
						{
							AddCollection(safe_cast<MultiPolygon^>(g));
						}
						else if (dynamic_cast<GeometryCollection^>(g) != nullptr)
						{
							AddCollection(safe_cast<GeometryCollection^>(g));
						}
						else
						{
							throw gcnew NotSupportedException(g->GetType()->FullName);
						}
					}

					void OffsetCurveSetBuilder::AddCollection(IGeometryCollection ^gc)
					{
						for (int i = 0; i < gc->NumGeometries; i++)
						{
							IGeometry ^g = gc->GetGeometryN(i);
							Add(g);
						}
					}

					void OffsetCurveSetBuilder::AddPoint(IPoint ^p)
					{
						if (_distance <= 0.0)
						{
							return;
						}
						IList<Coordinate^> ^coord = p->Coordinates;
						IList ^lineList = _curveBuilder->GetLineCurve(coord, _distance);
						AddCurves(lineList, Locations::Exterior, Locations::Interior);
					}

					void OffsetCurveSetBuilder::AddLineString(ILineString ^line)
					{
						if (_distance <= 0.0)
						{
							return;
						}
						IList<Coordinate^> ^coord = CoordinateArrays::RemoveRepeatedPoints(line->Coordinates);
						IList ^lineList = _curveBuilder->GetLineCurve(coord, _distance);
						AddCurves(lineList, Locations::Exterior, Locations::Interior);
					}

					void OffsetCurveSetBuilder::AddPolygon(IPolygon ^p)
					{
						double offsetDistance = _distance;
						Positions offsetSide = Positions::Left;
						if (_distance < 0.0)
						{
							offsetDistance = -_distance;
							offsetSide = Positions::Right;
						}

						ILinearRing ^shell = p->Shell;
						IList<Coordinate^> ^shellCoord = CoordinateArrays::RemoveRepeatedPoints(shell->Coordinates);
						// optimization - don't bother computing buffer
						// if the polygon would be completely eroded
						if (_distance < 0.0 && IsErodedCompletely(shellCoord, _distance))
						{
							return;
						}

						AddPolygonRing(shellCoord, offsetDistance, offsetSide, Locations::Exterior, Locations::Interior);

						for (int i = 0; i < p->NumHoles; i++)
						{
							ILinearRing ^hole = safe_cast<ILinearRing^>(p->GetInteriorRingN(i));
							IList<Coordinate^> ^holeCoord = CoordinateArrays::RemoveRepeatedPoints(hole->Coordinates);

							// optimization - don't bother computing buffer for this hole
							// if the hole would be completely covered
							if (_distance > 0.0 && IsErodedCompletely(holeCoord, -_distance))
							{
								continue;
							}

							// Holes are topologically labelled opposite to the shell, since
							// the interior of the polygon lies on their opposite side
							// (on the left, if the hole is oriented CCW)
							AddPolygonRing(holeCoord, offsetDistance, Position::Opposite(offsetSide), Locations::Interior, Locations::Exterior);
						}
					}

					void OffsetCurveSetBuilder::AddPolygonRing(IList<Coordinate^> ^coord, double offsetDistance, Positions side, Locations ^cwLeftLoc, Locations ^cwRightLoc)
					{
						Locations ^leftLoc = cwLeftLoc;
						Locations ^rightLoc = cwRightLoc;
						if (CGAlgorithms::IsCounterClockwise(coord))
						{
							leftLoc = cwRightLoc;
							rightLoc = cwLeftLoc;
							side = Position::Opposite(side);
						}
						IList ^lineList = _curveBuilder->GetRingCurve(coord, side, offsetDistance);
						AddCurves(lineList, leftLoc, rightLoc);
					}

					bool OffsetCurveSetBuilder::IsErodedCompletely(IList<Coordinate^> ^ringCoord, double bufferDistance)
					{
						double minDiam = 0.0;
						// degenerate ring has no area
						if (ringCoord->Count < 4)
						{
							return bufferDistance < 0;
						}

						// important test to eliminate inverted triangle bug
						// also optimizes erosion test for triangles
						if (ringCoord->Count == 4)
						{
							return IsTriangleErodedCompletely(ringCoord, bufferDistance);
						}

						/*
						 * The following is a heuristic test to determine whether an
						 * inside buffer will be eroded completely.
						 * It is based on the fact that the minimum diameter of the ring pointset
						 * provides an upper bound on the buffer distance which would erode the
						 * ring.
						 * If the buffer distance is less than the minimum diameter, the ring
						 * may still be eroded, but this will be determined by
						 * a full topological computation.
						 *
						 */
						ILinearRing ^ring = _inputGeom->Factory->CreateLinearRing(ringCoord);
						MinimumDiameter ^md = gcnew MinimumDiameter(ring);
						minDiam = md->Length;
						return minDiam < 2 * Math::Abs(bufferDistance);
					}

					bool OffsetCurveSetBuilder::IsTriangleErodedCompletely(IList<Coordinate^> ^triangleCoord, double bufferDistance)
					{
						Triangle ^tri = gcnew Triangle(triangleCoord[0], triangleCoord[1], triangleCoord[2]);
						Coordinate ^inCentre = tri->InCentre;
						double distToCentre = CGAlgorithms::DistancePointLine(inCentre, tri->P0, tri->P1);
						return distToCentre < Math::Abs(bufferDistance);
					}
				}
			}
		}
	}
}
