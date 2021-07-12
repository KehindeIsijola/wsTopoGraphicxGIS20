#include "Interval.h"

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
				namespace Bintree
				{

					double Interval::Min::get()
					{
						return min;
					}

					void Interval::Min::set(double value)
					{
						min = value;
					}

					double Interval::Max::get()
					{
						return max;
					}

					void Interval::Max::set(double value)
					{
						max = value;
					}

					double Interval::Width::get()
					{
						return Max - Min;
					}

					Interval::Interval()
					{
						min = 0.0;
						max = 0.0;
					}

					Interval::Interval(double min, double max)
					{
						Init(min, max);
					}

					Interval::Interval(Interval ^interval)
					{
						Init(interval->Min, interval->Max);
					}

					void Interval::Init(double min, double max)
					{
						this->Min = min;
						this->Max = max;

						if (min > max)
						{
							this->Min = max;
							this->Max = min;
						}
					}

					void Interval::ExpandToInclude(Interval ^interval)
					{
						if (interval->Max > Max)
						{
							Max = interval->Max;
						}
						if (interval->Min < Min)
						{
							Min = interval->Min;
						}
					}

					bool Interval::Overlaps(Interval ^interval)
					{
						return Overlaps(interval->Min, interval->Max);
					}

					bool Interval::Overlaps(double min, double max)
					{
						if (this->Min > max || this->Max < min)
						{
							return false;
						}
						return true;
					}

					bool Interval::Contains(Interval ^interval)
					{
						return Contains(interval->Min, interval->Max);
					}

					bool Interval::Contains(double min, double max)
					{
						return (min >= this->Min && max <= this->Max);
					}

					bool Interval::Contains(double p)
					{
						return (p >= this->Min && p <= this->Max);
					}
				}
			}
		}
	}
}
