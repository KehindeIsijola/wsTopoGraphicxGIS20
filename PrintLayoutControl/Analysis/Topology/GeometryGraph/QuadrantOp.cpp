#include "QuadrantOp.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace GeometriesGraph
	{

		QuadrantOp::QuadrantOp()
		{
		}

		int QuadrantOp::Quadrant(double dx, double dy)
		{
			if (dx == 0.0 && dy == 0.0)
			{
				throw gcnew ArgumentException("Cannot compute the quadrant for point ( " + dx + ", " + dy + " )");
			}
			if (dx >= 0)
			{
				if (dy >= 0)
				{
					 return 0;
				}
				else
				{
					return 3;
				}
			}
			else
			{
				if (dy >= 0)
				{
					 return 1;
				}
				else
				{
					return 2;
				}
			}
		}

		int QuadrantOp::Quadrant(Coordinate ^p0, Coordinate ^p1)
		{
			double dx = p1->X - p0->X;
			double dy = p1->Y - p0->Y;
			if (dx == 0.0 && dy == 0.0)
			{
				throw gcnew ArgumentException("Cannot compute the quadrant for two identical points " + p0);
			}
			return Quadrant(dx, dy);
		}

		bool QuadrantOp::IsOpposite(int quad1, int quad2)
		{
			if (quad1 == quad2)
			{
				return false;
			}
			int diff = (quad1 - quad2 + 4) % 4;
			// if quadrants are not adjacent, they are opposite
			if (diff == 2)
			{
				return true;
			}
			return false;
		}

		int QuadrantOp::CommonHalfPlane(int quad1, int quad2)
		{
			// if quadrants are the same they do not determine a unique common halfplane.
			// Simply return one of the two possibilities
			if (quad1 == quad2)
			{
				return quad1;
			}
			int diff = (quad1 - quad2 + 4) % 4;
			// if quadrants are not adjacent, they do not share a common halfplane
			if (diff == 2)
			{
				return -1;
			}

			int min = (quad1 < quad2) ? quad1 : quad2;
			int max = (quad1 > quad2) ? quad1 : quad2;
			// for this one case, the righthand plane is NOT the minimum index;
			if (min == 0 && max == 3)
			{
				return 3;
			}
			// in general, the halfplane index is the minimum of the two adjacent quadrants
			return min;
		}

		bool QuadrantOp::IsInHalfPlane(int quad, int halfPlane)
		{
			if (halfPlane == 3)
			{
				return quad == 3 || quad == 0;
			}
			return quad == halfPlane || quad == halfPlane + 1;
		}

		bool QuadrantOp::IsNorthern(int quad)
		{
			return quad == 0 || quad == 1;
		}
	}
}
