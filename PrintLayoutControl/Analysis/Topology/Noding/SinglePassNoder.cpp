#include "SinglePassNoder.h"
#include "ISegmentIntersector.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Noding
			{

				SinglePassNoder::SinglePassNoder()
				{
				}

				SinglePassNoder::SinglePassNoder(ISegmentIntersector ^segInt)
				{
					this->segInt = segInt;
				}

				ISegmentIntersector ^SinglePassNoder::SegmentIntersector::get()
				{
					return segInt;
				}

				void SinglePassNoder::SegmentIntersector::set(ISegmentIntersector ^value)
				{
					segInt = value;
				}
			}
		}
	}
}
