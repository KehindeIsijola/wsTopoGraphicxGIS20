using namespace System;

#include "RectangleContains.h"

using namespace System::Collections::Generic;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Predicate
				{

					bool RectangleContains::Contains(Polygon ^rectangle, IGeometry ^b)
					{
						RectangleContains ^rc = gcnew RectangleContains(rectangle);
						return rc->Contains(b);
					}

					RectangleContains::RectangleContains(Polygon ^rectangle)
					{
						_rectangle = rectangle;
						_rectEnv = rectangle->EnvelopeInternal;
					}

					bool RectangleContains::Contains(IGeometry ^geom)
					{
						if (!_rectEnv->Contains(geom->EnvelopeInternal))
						{
							return false;
						}
						// check that geom is not contained entirely in the rectangle boundary
						if (IsContainedInBoundary(geom))
						{
							return false;
						}
						return true;
					}

					bool RectangleContains::IsContainedInBoundary(IGeometry ^geom)
					{
						// polygons can never be wholely contained in the boundary
						if (dynamic_cast<IPolygon^>(geom) != nullptr || dynamic_cast<IMultiPolygon^>(geom) != nullptr)
						{
							return false;
						}
						if (dynamic_cast<IPoint^>(geom) != nullptr)
						{
							return IsPointContainedInBoundary(geom->Coordinate);
						}
						if (dynamic_cast<ILineString^>(geom) != nullptr)
						{
							return IsLineStringContainedInBoundary(geom);
						}

						for (int i = 0; i < geom->NumGeometries; i++)
						{
							IGeometry ^comp = (safe_cast<Geometry^>(geom))->GetGeometryN(i);
							if (!IsContainedInBoundary(comp))
							{
								return false;
							}
						}
						return true;
					}

					bool RectangleContains::IsPointContainedInBoundary(Coordinate ^pt)
					{
						// we already know that the point is contained in the rectangle envelope
						if (!(pt->X == _rectEnv->Minimum.X || pt->X == _rectEnv->Maximum.X))
						{
							return false;
						}
						if (!(pt->Y == _rectEnv->Minimum.Y || pt->Y == _rectEnv->Maximum.Y))
						{
							return false;
						}
						return true;
					}

					bool RectangleContains::IsLineStringContainedInBoundary(IBasicGeometry ^line)
					{
						IList<Coordinate^> ^seq = line->Coordinates;

						for (int i = 0; i < seq->Count - 1; i++)
						{
							if (!IsLineSegmentContainedInBoundary(seq[i], seq[i + 1]))
							{
								return false;
							}
						}
						return true;
					}

					bool RectangleContains::IsLineSegmentContainedInBoundary(Coordinate ^p0, Coordinate ^p1)
					{
						if (p0->Equals(p1))
						{
							return IsPointContainedInBoundary(p0);
						}
						// we already know that the segment is contained in the rectangle envelope
						if (p0->X == p1->X)
						{
							if (p0->X == _rectEnv->Minimum.X || p0->X == _rectEnv->Maximum.X)
							{
									return true;
							}
						}
						else if (p0->Y == p1->Y)
						{
							if (p0->Y == _rectEnv->Minimum.Y || p0->Y == _rectEnv->Maximum.Y)
							{
									return true;
							}
						}
						/*
						 * Either both x and y values are different
						 * or one of x and y are the same, but the other ordinate is not the same as a boundary ordinate
						 * In either case, the segment is not wholely in the boundary
						 */
						return false;
					}
				}
			}
		}
	}
}
