#include "Statistics.h"

using namespace System;
using namespace System::Collections::Generic;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		Statistics::Statistics()
		{

		}

		void Statistics::Clear()
		{
			_count = 0;
			_minimum = 0;
			_maximum = 0;
			_mean = 0;
			_median = 0;
			_sum = 0;
			_std = 0;
		}

		void Statistics::Calculate(List<double> ^values)
		{

			values->Sort(); // Linear solutions for finding median can be problematic.  Easier to simply sort values.
			if (values->Count == 0)
			{
				Clear();
				return;
			}
			if (values->Count % 2 == 0)
			{
				// In the even case, take the average of the two middle values
				int lowIndex = values->Count / 2;
				_median = (values[lowIndex] + values[lowIndex + 1]) / 2;
			}
			else
			{
				int index = values->Count / 2 + 1; // integer division causes 5-> 2, not 2.5.
				_median = values[index];
			}
			_count = values->Count;
			_minimum = values[0];
			_maximum = values[values->Count - 1];

			double total = 0;
			double sqrTotal = 0;
			for each (double val in values)
			{
				total += val;
				sqrTotal += val * val;
			}
			_sum = total;
			_mean = total / _count;
			_std = Math::Sqrt((sqrTotal / _count) - (total / _count) * (total / _count));

		}

		int Statistics::Count::get()
		{
			return _count;
		}

		void Statistics::Count::set(int value)
		{
			_count = value;
		}

		double Statistics::Maximum::get()
		{
			return _maximum;
		}

		void Statistics::Maximum::set(double value)
		{
			_maximum = value;
		}

		double Statistics::Mean::get()
		{
			return _mean;
		}

		void Statistics::Mean::set(double value)
		{
			_mean = value;
		}

		double Statistics::Median::get()
		{
			return _median;
		}

		void Statistics::Median::set(double value)
		{
			_median = value;
		}

		double Statistics::Minimum::get()
		{
			return _minimum;
		}

		void Statistics::Minimum::set(double value)
		{
			_minimum = value;
		}

		double Statistics::StandardDeviation::get()
		{
			return _std;
		}

		void Statistics::StandardDeviation::set(double value)
		{
			_std = value;
		}

		double Statistics::Sum::get()
		{
			return _sum;
		}

		void Statistics::Sum::set(double value)
		{
			_sum = value;
		}
	}
}
