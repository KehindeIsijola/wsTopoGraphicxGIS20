#include "SegmentNode.h"
#include "SegmentString.h"
#include "SegmentPointComparator.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Noding
			{

				SegmentNode::SegmentNode(SegmentString ^segString, Coordinate ^coord, int segmentIndex, Octants segmentOctant)
				{
					this->segString = segString;
					this->Coordinate = gcnew Coordinate(coord);
					this->SegmentIndex = segmentIndex;
					this->segmentOctant = segmentOctant;
					isInterior = !coord->Equals2D(segString->GetCoordinate(segmentIndex));
				}

				bool SegmentNode::IsInterior::get()
				{
					return isInterior;
				}

				bool SegmentNode::IsEndPoint(int maxSegmentIndex)
				{
					if (SegmentIndex == 0 && !isInterior)
					{
						return true;
					}
					if (SegmentIndex == maxSegmentIndex)
					{
						return true;
					}
					return false;
				}

				int SegmentNode::CompareTo(Object ^obj)
				{
					SegmentNode ^other = safe_cast<SegmentNode^>(obj);
					if (SegmentIndex < other->SegmentIndex)
					{
						return -1;
					}
					if (SegmentIndex > other->SegmentIndex)
					{
						return 1;
					}
					if (Coordinate->Equals2D(other->Coordinate))
					{
						return 0;
					}
					return SegmentPointComparator::Compare(segmentOctant, Coordinate, other->Coordinate);
				}

				void SegmentNode::Write(System::IO::StreamWriter ^outstream)
				{
					outstream->Write(Coordinate);
					outstream->Write(" seg # = " + SegmentIndex);
				}
			}
		}
	}
}
