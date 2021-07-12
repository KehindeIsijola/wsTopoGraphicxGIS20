#include "SegmentPointComparator.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace MapWindow::Geometries;
using namespace MapWindow::Analysis::Topology::Utilities;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Noding
			{

				int SegmentPointComparator::Compare(Octants octant, Coordinate ^p0, Coordinate ^p1)
				{
					// nodes can only be equal if their coordinates are equal
					if (p0->Equals2D(p1))
					{
						return 0;
					}

					int xSign = RelativeSign(p0->X, p1->X);
					int ySign = RelativeSign(p0->Y, p1->Y);

					switch (octant)
					{
						case Octants::Zero:
							return CompareValue(xSign, ySign);
						case Octants::One:
							return CompareValue(ySign, xSign);
						case Octants::Two:
							return CompareValue(ySign, -xSign);
						case Octants::Three:
							return CompareValue(-xSign, ySign);
						case Octants::Four:
							return CompareValue(-xSign, -ySign);
						case Octants::Five:
							return CompareValue(-ySign, -xSign);
						case Octants::Six:
							return CompareValue(-ySign, xSign);
						case Octants::Seven:
							return CompareValue(xSign, -ySign);
					}

					Assert::ShouldNeverReachHere("invalid octant value: " + octant);
					return 0;
				}

				int SegmentPointComparator::RelativeSign(double x0, double x1)
				{
					if (x0 < x1)
					{
						return -1;
					}
					if (x0 > x1)
					{
						return 1;
					}
					return 0;
				}

				int SegmentPointComparator::CompareValue(int compareSign0, int compareSign1)
				{
					if (compareSign0 < 0)
					{
						return -1;
					}
					if (compareSign0 > 0)
					{
						return 1;
					}
					if (compareSign1 < 0)
					{
						return -1;
					}
					if (compareSign1 > 0)
					{
						return 1;
					}
					return 0;

				}
			}
		}
	}
}
