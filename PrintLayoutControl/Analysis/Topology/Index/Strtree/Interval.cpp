#include "Interval.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace MapWindow::Analysis::Topology::Utilities;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Index
			{
				namespace Strtree
				{

					Interval::Interval(Interval ^other) : Interval(other->min, other->max)
					{
					}

					Interval::Interval(double min, double max)
					{
						Assert::IsTrue(min <= max);
						this->min = min;
						this->max = max;
					}

					double Interval::Centre::get()
					{
						return (min + max) / 2;
					}

					Interval ^Interval::ExpandToInclude(Interval ^other)
					{
						max = Math::Max(max, other->max);
						min = Math::Min(min, other->min);
						return this;
					}

					bool Interval::Intersects(Interval ^other)
					{
						return !(other->min > max || other->max < min);
					}

					bool Interval::Equals(Object ^o)
					{
						if (!(dynamic_cast<Interval^>(o) != nullptr))
						{
							return false;
						}
						Interval ^other = safe_cast<Interval^>(o);
						return min == other->min && max == other->max;
					}

					int Interval::GetHashCode()
					{
						return __super::GetHashCode();
					}
				}
			}
		}
	}
}
