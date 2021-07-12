using namespace System;

#include "SimpleNoder.h"
#include "ISegmentIntersector.h"
#include "SegmentString.h"

using namespace System::Collections;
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

				SimpleNoder::SimpleNoder()
				{
				}

				SimpleNoder::SimpleNoder(ISegmentIntersector ^segInt) : SinglePassNoder(segInt)
				{
				}

				IList ^SimpleNoder::GetNodedSubstrings()
				{
					return SegmentString::GetNodedSubstrings(_nodedSegStrings);
				}

				void SimpleNoder::ComputeNodes(IList ^inputSegStrings)
				{
					_nodedSegStrings = inputSegStrings;
					for each (Object ^obj0 in inputSegStrings)
					{
						SegmentString ^edge0 = safe_cast<SegmentString^>(obj0);
						for each (Object ^obj1 in inputSegStrings)
						{
							SegmentString ^edge1 = safe_cast<SegmentString^>(obj1);
							ComputeIntersects(edge0, edge1);
						}
					}
				}

				void SimpleNoder::ComputeIntersects(SegmentString ^e0, SegmentString ^e1)
				{
					IList<Coordinate^> ^pts0 = e0->Coordinates;
					IList<Coordinate^> ^pts1 = e1->Coordinates;
					for (int i0 = 0; i0 < pts0->Count - 1; i0++)
					{
						for (int i1 = 0; i1 < pts1->Count - 1; i1++)
						{
							SegmentIntersector->ProcessIntersections(e0, i0, e1, i1);
						}
					}
				}
			}
		}
	}
}
