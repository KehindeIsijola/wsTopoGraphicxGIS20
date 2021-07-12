#include "SweepLineInterval.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Index
			{
				namespace Sweepline
				{

					SweepLineInterval::SweepLineInterval(double min, double max) : SweepLineInterval(min, max, nullptr)
					{
					}

					SweepLineInterval::SweepLineInterval(double min, double max, Object ^item)
					{
						this->min = min < max ? min : max;
						this->max = max > min ? max : min;
						this->item = item;
					}

					double SweepLineInterval::Min::get()
					{
						return min;
					}

					double SweepLineInterval::Max::get()
					{
						return max;
					}

					Object ^SweepLineInterval::Item::get()
					{
						return item;
					}
				}
			}
		}
	}
}
