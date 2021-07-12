#include "MonotoneChain.h"
#include "MonotoneChainEdge.h"
#include "SegmentIntersector.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
namespace MapWindow
{
	namespace GeometriesGraph
	{
		namespace Index
		{

			MonotoneChain::MonotoneChain(MonotoneChainEdge ^mce, int chainIndex)
			{
				this->mce = mce;
				this->chainIndex = chainIndex;
			}

			void MonotoneChain::ComputeIntersections(MonotoneChain ^mc, SegmentIntersector ^si)
			{
				this->mce->ComputeIntersectsForChain(chainIndex, mc->mce, mc->chainIndex, si);
			}
		}
	}
}
