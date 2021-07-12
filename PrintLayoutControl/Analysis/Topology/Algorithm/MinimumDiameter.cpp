#include "MinimumDiameter.h"
#include "ConvexHull.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Algorithm
			{

				MinimumDiameter::MinimumDiameter(IGeometry ^inputGeom) : MinimumDiameter(inputGeom, false)
				{
				}

				MinimumDiameter::MinimumDiameter(IGeometry ^inputGeom, bool isConvex)
				{
					_inputGeom = inputGeom;
					_isConvex = isConvex;
				}

				double MinimumDiameter::Length::get()
				{
					ComputeMinimumDiameter();
					return _minWidth;
				}

				Coordinate ^MinimumDiameter::WidthCoordinate::get()
				{
					ComputeMinimumDiameter();
					return _minWidthPt;
				}

				ILineString ^MinimumDiameter::SupportingSegment::get()
				{
					ComputeMinimumDiameter();
					return _inputGeom->Factory->CreateLineString(gcnew array<Object^> {_minBaseSeg->CP0, _minBaseSeg->cP1});
				}

				ILineString ^MinimumDiameter::Diameter::get()
				{
					ComputeMinimumDiameter();

					// return empty linearRing if no minimum width calculated
					if (_minWidthPt->IsEmpty())
					{
						return _inputGeom->Factory->CreateLineString(nullptr);
					}

					Coordinate ^basePt = gcnew Coordinate(_minBaseSeg->Project(_minWidthPt));
					return _inputGeom->Factory->CreateLineString(gcnew array<Coordinate^> {basePt, _minWidthPt});
				}

				void MinimumDiameter::ComputeMinimumDiameter()
				{
					// check if computation is cached
					if (_minWidthPt->IsEmpty())
					{
						return;
					}

					if (_isConvex)
					{
						ComputeWidthConvex(_inputGeom);
					}
					else
					{
						IGeometry ^convexGeom = (gcnew ConvexHull(_inputGeom))->GetConvexHull();
						ComputeWidthConvex(convexGeom);
					}
				}

				void MinimumDiameter::ComputeWidthConvex(IGeometry ^geom)
				{
					IList<Coordinate^> ^pts;
					if (dynamic_cast<Polygon^>(geom) != nullptr)
					{
						pts = (safe_cast<Polygon^>(geom))->Shell.Coordinates;
					}
					else
					{
						pts = geom->Coordinates;
					}

					// special cases for lines or points or degenerate rings
					if (pts->Count == 0)
					{
						_minWidth = 0.0;
						_minWidthPt = Coordinate::Empty;
						_minBaseSeg = nullptr;
					}
					else if (pts->Count == 1)
					{
						_minWidth = 0.0;
						_minWidthPt = pts[0];
						_minBaseSeg->P0 = pts[0];
						_minBaseSeg->P1 = pts[0];
					}
					else if (pts->Count == 2 || pts->Count == 3)
					{
						_minWidth = 0.0;
						_minWidthPt = pts[0];
						_minBaseSeg->P0 = pts[0];
						_minBaseSeg->P1 = pts[1];
					}
					else
					{
						ComputeConvexRingMinDiameter(pts);
					}
				}

				void MinimumDiameter::ComputeConvexRingMinDiameter(IList<Coordinate^> ^pts)
				{
					// for each segment in the ring
					_minWidth = Double::MaxValue;
					int currMaxIndex = 1;

					LineSegment ^seg = gcnew LineSegment();
					// compute the max distance for all segments in the ring, and pick the minimum
					for (int i = 0; i < pts->Count - 1; i++)
					{
						seg->P0 = pts[i];
						seg->P1 = pts[i + 1];
						currMaxIndex = FindMaxPerpDistance(pts, seg, currMaxIndex);
					}
				}

				int MinimumDiameter::FindMaxPerpDistance(IList<Coordinate^> ^pts, ILineSegment ^seg, int startIndex)
				{
					double maxPerpDistance = seg->DistancePerpendicular(pts[startIndex]);
					double nextPerpDistance = maxPerpDistance;
					int maxIndex = startIndex;
					int nextIndex = maxIndex;
					while (nextPerpDistance >= maxPerpDistance)
					{
						maxPerpDistance = nextPerpDistance;
						maxIndex = nextIndex;

						nextIndex = NextIndex(pts, maxIndex);
						nextPerpDistance = seg->DistancePerpendicular(pts[nextIndex]);
					}

					// found maximum width for this segment - update global min dist if appropriate
					if (maxPerpDistance < _minWidth)
					{
						_minPtIndex = maxIndex;
						_minWidth = maxPerpDistance;
						_minWidthPt = pts[_minPtIndex];
						_minBaseSeg = gcnew LineSegment(seg);
					}
					return maxIndex;
				}

				int MinimumDiameter::NextIndex(ICollection<Coordinate^> ^pts, int index)
				{
					index++;
					if (index >= pts->Count)
					{
						index = 0;
					}
					return index;
				}
			}
		}
	}
}
