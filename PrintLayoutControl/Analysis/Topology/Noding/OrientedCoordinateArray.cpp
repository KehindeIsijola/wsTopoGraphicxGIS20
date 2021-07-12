#include "OrientedCoordinateArray.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Noding
			{

				OrientedCoordinateArray::OrientedCoordinateArray(IList<Coordinate^> ^pts)
				{
					_pts = pts;
					_orientation = Orientation(pts);
				}

				bool OrientedCoordinateArray::Orientation(IList<Coordinate^> ^pts)
				{
					return CoordinateArrays::IncreasingDirection(pts) == 1;
				}

				int OrientedCoordinateArray::CompareTo(Object ^o1)
				{
					OrientedCoordinateArray ^oca = safe_cast<OrientedCoordinateArray^>(o1);
					return CompareOriented(_pts, _orientation, oca->_pts, oca->_orientation);
				}

				int OrientedCoordinateArray::CompareOriented(IList<Coordinate^> ^pts1, bool orientation1, IList<Coordinate^> ^pts2, bool orientation2)
				{
					int dir1 = orientation1 ? 1 : -1;
					int dir2 = orientation2 ? 1 : -1;
					int limit1 = orientation1 ? pts1->Count : -1;
					int limit2 = orientation2 ? pts2->Count : -1;

					int i1 = orientation1 ? 0 : pts1->Count - 1;
					int i2 = orientation2 ? 0 : pts2->Count - 1;
					while (true)
					{
						int compPt = pts1[i1]->CompareTo(pts2[i2]);
						if (compPt != 0)
						{
							return compPt;
						}

						i1 += dir1;
						i2 += dir2;
						bool done1 = i1 == limit1;
						bool done2 = i2 == limit2;
						if (done1 && !done2)
						{
							return -1;
						}
						if (!done1 && done2)
						{
							return 1;
						}
						if (done1)
						{
							return 0;
						}
					}
				}
			}
		}
	}
}
