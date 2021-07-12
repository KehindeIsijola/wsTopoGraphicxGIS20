#include "Number.h"
#include "Global.h"
#include "Exceptions/NonNumericLogException.h"

using namespace System::Text;
using namespace System;
namespace TopoGraphicxGIS
{
	namespace Main
	{

		Number::Number(Object ^value)
		{
			if (Global::IsShort(value))
			{
				_value = Global::GetDouble(value);
				_significantFigures = 5;
				_decimalCount = 0;
				_format = NumberFormats::General;
				_hasValue = true;
				return;
			}
			else if (Global::IsInteger(value))
			{
				_value = Global::GetDouble(value);
				_significantFigures = 10;
				_decimalCount = 0;
				_format = NumberFormats::General;
				_hasValue = true;
				return;
			}
			else if (Global::IsFloat(value))
			{
				_value = Global::GetDouble(value);
				_significantFigures = 8;
				_decimalCount = 7;
				_format = NumberFormats::General;
				_hasValue = true;
				return;
			}
			else if (Global::IsDouble(value))
			{
				// doubles can have 16 digits, so in scientific notation
				_value = Global::GetDouble(value);
				_significantFigures = 16;
				_decimalCount = 15;
				_format = NumberFormats::General;
				_hasValue = true;
				return;
			}
			throw gcnew TopoGraphicxGIS::Main::NonNumericLogException("value");
		}

		Number::Number(double value)
		{
			// doubles can have 16 digits, so in scientific notation
			_value = value;
			_significantFigures = 16;
			_decimalCount = 15;
			_format = NumberFormats::General;
			_hasValue = true;
		}

		Number::Number(int value)
		{
			_value = value;
			_significantFigures = 10;
			_decimalCount = 0;
			_format = NumberFormats::General;
			_hasValue = true;
		}

		Number::Number(float value)
		{
			_value = value;
			_significantFigures = 8;
			_decimalCount = 7;
			_format = NumberFormats::General;
			_hasValue = true;
		}

		Number::Number(short value)
		{
			_value = value;
			_significantFigures = 5;
			_decimalCount = 0;
			_format = NumberFormats::General;
			_hasValue = true;
		}

		String ^Number::Code::get()
		{
			switch (_format)
			{
				case NumberFormats::Currency:
					return "C";
				case NumberFormats::Exponential:
					return "E";
				case NumberFormats::FixedPoint:
					return "F";
				case NumberFormats::General:
					return "G";
				case NumberFormats::Number:
					return "N";
				case NumberFormats::Percent:
					return "P";
				case NumberFormats::Unspecified:
					return "G";
			}
			return "G";
		}

		NumberFormats Number::Format::get()
		{
			return _format;
		}

		void Number::Format::set(NumberFormats value)
		{
			_format = value;
		}

		bool Number::IsEmpty::get()
		{
			return !_hasValue;
		}

		int Number::DecimalsCount::get()
		{
			return _decimalCount;
		}

		void Number::DecimalsCount::set(int value)
		{
			_decimalCount = value;
		}

		int Number::SignificantFigures::get()
		{
			return _significantFigures;
		}

		double Number::Value::get()
		{
			return _value;
		}

		void Number::Value::set(double value)
		{
			_value = value;
			_hasValue = true;
		}

		String ^Number::ToString()
		{
			return _value.ToString(Code + DecimalsCount.ToString(), TopoGraphicxGIS::Globalization::CulturePreferences::CultureInformation::NumberFormat);
		}

		String ^Number::ToString(IFormatProvider ^provider)
		{
			return _value.ToString(Code + DecimalsCount.ToString(), provider);
		}

		String ^Number::ToString(String ^format)
		{
			return _value.ToString(format, TopoGraphicxGIS::Globalization::CulturePreferences::CultureInformation::NumberFormat);
		}

		String ^Number::ToString(String ^format, IFormatProvider ^provider)
		{
			return _value.ToString(format, provider);
		}

		int Number::ToInt32()
		{
			if (_value > int::MaxValue)
			{
				return int::MaxValue;
			}
			if (_value < int::MinValue)
			{
				return int::MinValue;
			}
			return Convert::ToInt32(_value);
		}

		short Number::ToInt16()
		{
			if (_value > short::MaxValue)
			{
				return short::MaxValue;
			}
			if (_value < short::MinValue)
			{
				return short::MinValue;
			}
			return Convert::ToInt16(_value);
		}

		float Number::ToFloat()
		{
			if (_value > float::MaxValue)
			{
				return float::MaxValue;
			}
			if (_value > float::MinValue)
			{
				return float::MinValue;
			}
			return Convert::ToSingle(_value);
		}

		int Number::CompareTo(Object ^other)
		{
			if (Global::IsDouble(other) == false)
			{
				throw gcnew TopoGraphicxGIS::Main::NonNumericLogException("other");
			}
			return _value.CompareTo(Global::GetDouble(other));
		}

		int Number::CompareTo(double other)
		{
			return _value.CompareTo(other);
		}

		int Number::CompareTo(Number other)
		{
			return _value.CompareTo(other.Value);
		}
	}
}
