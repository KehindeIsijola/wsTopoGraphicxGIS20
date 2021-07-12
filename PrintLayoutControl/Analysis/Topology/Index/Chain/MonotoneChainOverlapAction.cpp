#include "MonotoneChainOverlapAction.h"
#include "MonotoneChain.h"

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
			namespace Index
			{
				namespace Chain
				{

					void MonotoneChainOverlapAction::Overlap(MonotoneChain ^mc1, int start1, MonotoneChain ^mc2, int start2)
					{
						mc1->GetLineSegment(start1, overlapSeg1);
						mc2->GetLineSegment(start2, overlapSeg2);
						Overlap(overlapSeg1, overlapSeg2);
					}

					void MonotoneChainOverlapAction::Overlap(LineSegment ^seg1, LineSegment ^seg2)
					{
					}
				}
			}
		}
	}
}
