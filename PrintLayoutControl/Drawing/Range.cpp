#include "Range.h"

using namespace System;
using namespace System::ComponentModel;
using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		Range::Range(Nullable<double> value1, Nullable<double> value2)
		{
			Minimum = value1;
			Maximum = value2;
			FixOrder();
		}

		Range::Range(double value)
		{
			Minimum = value;
			Maximum = value;
			MinIsInclusive = true;
			MaxIsInclusive = true;
		}

		Range::Range(String ^expression)
		{
			String ^exp = expression;
			if (exp == nullptr)
			{
				exp = "-";
			}
			if (exp->Contains(">=") || exp->Contains(">"))
			{
				_minIsInclusive = exp->Contains(">=");
				_maximum = Nullable<double>();
				double min;
				if (double::TryParse(exp->Replace(">=", "")->Replace(">", ""), min))
				{
					_minimum = min;
				}
			}
			else if (exp->Contains("<=") || exp->Contains("<"))
			{
				_maxIsInclusive = exp->Contains("<=");
				_minimum = Nullable<double>();
				double max;
				if (double::TryParse(exp->Replace("<=", "")->Replace("<", ""), max))
				{
					_maximum = max;
				}
			}
			else if (exp->Contains("-"))
			{
				// The default is to actually include the maximums, but not the minimums.
				_maxIsInclusive = true;
				// - can mean negative or the break.  A minus before any numbers means
				// it is negative.  Two dashes in the middle means the second number is negative.
				// If there is only one dash, treat it like a break, not a negative.
				int numDashes = CountOf(exp, "-");
				array<String^> ^args = exp->Split(gcnew array<Char> {'-'});
				bool minNegative = false;
				bool maxNegative = false;
				int minIndex = 0;
				int maxIndex = 1;

				if (numDashes > 1)
				{
					// -10 - 20 |  10 - -20 | -20 - -10
					if (args[0] == "")
					{
						// -10 - 20
						minNegative = true;
						minIndex = 1;
						maxIndex = 2;
						if (numDashes > 2)
						{
							// -20 - -10
							maxNegative = true;
							maxIndex = 3;
						}
					}
					else
					{
						// the range could be out of order, like 10 - -20.
						maxNegative = true;
						maxIndex = 2;
					}
				}
				double min;
				double max;
				if (double::TryParse(args[minIndex], min))
				{
					Minimum = minNegative ? -min : min;
				}
				if (double::TryParse(args[maxIndex], max))
				{
					Maximum = maxNegative ? -max : max;
				}
				FixOrder();
			}
		}

		String ^Range::ToString()
		{
			if (!_minimum.HasValue && !_maximum.HasValue)
			{
				return "[All Values]";
			}
			if (!_minimum.HasValue)
			{
//C# TO C++ CONVERTER TODO TASK: Arithmetic operations involving nullable type instances are not converted to null-value logic:
				return _maxIsInclusive ? "<= " + _maximum : "< " + _maximum;
			}
			if (!_maximum.HasValue)
			{
//C# TO C++ CONVERTER TODO TASK: Arithmetic operations involving nullable type instances are not converted to null-value logic:
				return _minIsInclusive ? ">= " + _minimum : "> " + _minimum;
			}
//C# TO C++ CONVERTER TODO TASK: Arithmetic operations involving nullable type instances are not converted to null-value logic:
			return _minimum + " - " + _maximum;
		}

		String ^Range::ToString(IntervalSnapMethods method, int digits)
		{

			if (!_minimum.HasValue && !_maximum.HasValue)
			{
				return "[All Values]";
			}
			if (!_minimum.HasValue)
			{
				String ^max = Format(_maximum.Value, method, digits);
				return _maxIsInclusive ? "<= " + max : "< " + max;
			}
			if (!_maximum.HasValue)
			{
				String ^min = Format(_minimum.Value, method, digits);
				return _minIsInclusive ? ">= " + min : "> " + min;
			}
			return Format(_minimum.Value, method, digits) + " - " + Format(_maximum.Value, method, digits);
		}

		String ^Range::ToExpression(String ^field)
		{
			if (!_minimum.HasValue && !_maximum.HasValue)
			{
				return "";
			}
//C# TO C++ CONVERTER TODO TASK: Arithmetic operations involving nullable type instances are not converted to null-value logic:
			String ^maxExp = _maxIsInclusive ? field + " <= " + _maximum : field + " < " + _maximum;
//C# TO C++ CONVERTER TODO TASK: Arithmetic operations involving nullable type instances are not converted to null-value logic:
			String ^minExp = _minIsInclusive ? field + " >= " + _minimum : field + " > " + _minimum;
			if (!_minimum.HasValue)
			{
				return maxExp;
			}
			if (!_maximum.HasValue)
			{
				return minExp;
			}
			return minExp + " AND " + maxExp;
		}

		bool Range::Contains(double value)
		{
			if (!_minimum.HasValue && !_maximum.HasValue)
			{
				return true;
			}
			if (!_minimum.HasValue)
			{
//C# TO C++ CONVERTER TODO TASK: Comparisons involving nullable type instances are not converted to null-value logic:
				return _maxIsInclusive ? (value <= _maximum) : (value < _maximum);
			}
			if (!_maximum.HasValue)
			{
//C# TO C++ CONVERTER TODO TASK: Comparisons involving nullable type instances are not converted to null-value logic:
				return _minIsInclusive ? (value >= _minimum) : (value > _minimum);
			}
			if (_maxIsInclusive && _minIsInclusive)
			{
//C# TO C++ CONVERTER TODO TASK: Comparisons involving nullable type instances are not converted to null-value logic:
				return value >= _minimum && value <= _maximum;
			}
			if (_maxIsInclusive)
			{
//C# TO C++ CONVERTER TODO TASK: Comparisons involving nullable type instances are not converted to null-value logic:
				return value > _minimum && value <= _maximum;
			}
			if (_minIsInclusive)
			{
//C# TO C++ CONVERTER TODO TASK: Comparisons involving nullable type instances are not converted to null-value logic:
				return value >= _minimum && value < _maximum;
			}
//C# TO C++ CONVERTER TODO TASK: Comparisons involving nullable type instances are not converted to null-value logic:
			return value > _minimum && value < _maximum;
		}

		Nullable<double> Range::Minimum::get()
		{
			return _minimum;
		}

		void Range::Minimum::set(Nullable<double> value)
		{
			_minimum = value;
		}

		Nullable<double> Range::Maximum::get()
		{
			return _maximum;
		}

		void Range::Maximum::set(Nullable<double> value)
		{
			_maximum = value;
		}

		bool Range::MinIsInclusive::get()
		{
			return _minIsInclusive;
		}

		void Range::MinIsInclusive::set(bool value)
		{
			_minIsInclusive = value;
		}

		bool Range::MaxIsInclusive::get()
		{
			return _maxIsInclusive;
		}

		void Range::MaxIsInclusive::set(bool value)
		{
			_maxIsInclusive = value;
		}

		String ^Range::Format(double value, IntervalSnapMethods method, int digits)
		{
			if (method == IntervalSnapMethods::None)
			{
				return value.ToString();
			}
			if (method == IntervalSnapMethods::DataValue)
			{
				return value.ToString();
			}
			if (method == IntervalSnapMethods::Rounding)
			{
				return value.ToString("N" + digits);
			}
			if (method == IntervalSnapMethods::SignificantFigures)
			{
				int dig = safe_cast<int>(Math::Ceiling(Math::Log10(value)));
				dig = digits - dig;
				if (dig < 0)
				{
					dig = 0;
				}
				if (dig > 10)
				{
					return value.ToString("E" + digits);
				}
				return value.ToString("N" + dig);
			}
			return value.ToString("N");
		}

		void Range::FixOrder()
		{
			if (!Maximum.HasValue || !Minimum.HasValue || Maximum.Value >= Minimum.Value)
			{
				return;
			}
			Nullable<double> temp = _maximum;
			Maximum = Minimum;
			Minimum = temp;
		}

		int Range::CountOf(String ^source, String ^instance)
		{
			int iStart = 0;
			int count = 0;
			while ((iStart = source->IndexOf(instance, iStart + 1)) > 0)
			{
				count++;
			}
			return count;
		}
	}
}
