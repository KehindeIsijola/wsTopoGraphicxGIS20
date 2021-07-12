#include "IntervalSize.h"

namespace TopoGraphicxGIS
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Index
			{
				namespace Quadtree
				{

					IntervalSize::IntervalSize()
					{
					}

					bool IntervalSize::IsZeroWidth(double min, double max)
					{
						double width = max - min;
						if (width == 0.0)
						{
							return true;
						}
						double maxAbs = Math::Max(Math::Abs(min), Math::Abs(max));
						double scaledInterval = width / maxAbs;
						int level = DoubleBits::GetExponent(scaledInterval);
						return level <= MinBinaryExponent;
					}
				}
			}
		}
	}
}
