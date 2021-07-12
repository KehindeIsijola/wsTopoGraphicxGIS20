#include "NumberConverter.h"
#include "NumberException.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Text;
namespace TopoGraphicxGIS
{
	namespace Data
	{

		NumberConverter::NumberConverter(int inLength, int inDecimalCount)
		{
			_length = inLength;
			if (_length > MaximumLength)
			{
				_length = MaximumLength;
			}
			_decimalCount = inDecimalCount;
			if (_length < 4)
			{
				_decimalCount = 0;
			}
			else if (_decimalCount > _length - 3)
			{
				_decimalCount = _length - 3;
			}
			_rnd = gcnew Random();
		}

		NumberConverter::NumberConverter(IList<double> ^values)
		{
			int maxExp = 0;
			int minExp = 0;
			for (int i = 0; i < values->Count; i++)
			{
				int exp = safe_cast<int>(Math::Log10(Math::Abs(values[i])));
				if (exp > MaximumLength - 1)
				{
					throw gcnew NumberException(MessageStrings::NumberException_TooLarge_S->Replace("%S", values[i].ToString()));
				}
				if (exp < -(MaximumLength - 1))
				{
					throw gcnew NumberException(MessageStrings::NumberException_TooSmall_S->Replace("%S", values[i].ToString()));
				}
				if (exp > maxExp)
				{
					maxExp = exp;
				}
				if (exp < minExp)
				{
					minExp = exp;
				}
				if (exp < MaximumLength - 2)
				{
					continue;
				}
				// If this happens, we know that we need all the characters for values greater than 1, so no characters are left
				// for storing both the decimal itself and the numbers beyond the decimal.
				_length = MaximumLength;
				_decimalCount = 0;
				return;
			}
		}

		double NumberConverter::RandomDouble()
		{
			String ^test = gcnew String(RandomChars(14));
			return double::Parse(test);
		}

		float NumberConverter::RandomFloat()
		{
			String ^test = gcnew String(RandomChars(6));
			return float::Parse(test);
		}

		Decimal NumberConverter::RandomDecimal()
		{
			String ^test = gcnew String(RandomChars(16));
			return Decimal::Parse(test);
		}

		array<Char> ^NumberConverter::RandomChars(int numDigits)
		{


			if (numDigits > _length - 1)
			{
				numDigits = _length - 1; // crop digits to length (reserve one spot for negative sign)
			}
			else if (numDigits < _length - 2)
			{
				if (_decimalCount > 0 && numDigits >= _decimalCount)
				{
					numDigits += 1; // extend digits by decimal
				}
			}
			bool isNegative = (_rnd->Next(0, 1) == 0);

			array<Char> ^c = gcnew array<Char>(_length);

			// i represents the distance from the end, moving backwards
			for (int i = 0; i < _length; i++)
			{
				if (_decimalCount > 0 && i == _decimalCount - 2)
				{
					c[i] = '.';
				}
				else if (i < numDigits)
				{
					c[i] = safe_cast<Char>(_rnd->Next(48, 57));
				}
				else if (i < _decimalCount - 2)
				{
					c[i] = '0';
				}
				else
				{
					c[i] = ' ';
				}
			}
			if (isNegative)
			{
				c[numDigits] = '-';
			}
			Array::Reverse(c);
			return c;
		}

		double NumberConverter::FromString(String ^value)
		{
			double result;
			double::TryParse(value, result);
			return result;
		}

		String ^NumberConverter::ToString(double number)
		{
			StringBuilder ^sb = gcnew StringBuilder();
			String ^format = "{0:";
			for (int i = 0; i < _decimalCount; i++)
			{
				if (i == 0)
				{
					format = format + "0.";
				}
				format = format + "0";
			}
			format = format + "}";
			String ^str = String::Format(format, number);
			for (int i = 0; i < _length - str->Length; i++)
			{
				sb->Append(' ');
			}
			sb->Append(str);
			return sb->ToString();
		}

		String ^NumberConverter::ToString(Decimal number)
		{
			StringBuilder ^sb = gcnew StringBuilder();
			String ^format = "{0:";
			for (int i = 0; i < _decimalCount; i++)
			{
				if (i == 0)
				{
					format = format + "0.";
				}
				format = format + "0";
			}
			format = format + "}";
			String ^str = String::Format(format, number);
			for (int i = 0; i < _length - str->Length; i++)
			{
				sb->Append(' ');
			}
			sb->Append(str);
			return sb->ToString();
		}

		array<Char> ^NumberConverter::ToChar(double number)
		{
			array<Char> ^c = gcnew array<Char>(_length);
			String ^format = "{0:";
			for (int i = 0; i < _decimalCount; i++)
			{
				if (i == 0)
				{
					format = format + "0.";
				}
				format = format + "0";
			}
			format = format + "}";
			String ^str = String::Format(format, number);
			if (str->Length >= _length)
			{
				for (int i = 0; i < _length; i++)
				{
					c[i] = str[i]; // keep the left characters, and chop off lesser characters
				}
			}
			else
			{
				for (int i = 0; i < _length; i++)
				{
					int ci = i - (_length - str->Length);
					c[i] = ci < 0 ? ' ' : str[ci];
				}
			}
			return c;
		}

		array<Char> ^NumberConverter::ToChar(float number)
		{
			array<Char> ^c = gcnew array<Char>(_length);
			String ^format = "{0:";
			for (int i = 0; i < _decimalCount; i++)
			{
				if (i == 0)
				{
					format = format + "0.";
				}
				format = format + "0";
			}
			format = format + "}";
			String ^str = String::Format(format, number);
			if (str->Length >= _length)
			{
				for (int i = 0; i < _length; i++)
				{
					c[i] = str[i]; // keep the left characters, and chop off lesser characters
				}
			}
			else
			{
				for (int i = 0; i < _length; i++)
				{
					int ci = i - (_length - str->Length);
					c[i] = ci < 0 ? ' ' : str[ci];
				}
			}
			return c;
		}

		array<Char> ^NumberConverter::ToChar(Decimal number)
		{
			array<Char> ^c = gcnew array<Char>(_length);
			String ^format = "{0:";
			for (int i = 0; i < _decimalCount; i++)
			{
				if (i == 0)
				{
					format = format + "0.";
				}
				format = format + "0";
			}
			format = format + "}";
			String ^str = String::Format(format, number);
			if (str->Length >= _length)
			{
				for (int i = 0; i < _length; i++)
				{
					c[i] = str[i]; // keep the left characters, and chop off lesser characters
				}
			}
			else
			{
				for (int i = 0; i < _length; i++)
				{
					int ci = i - (_length - str->Length);
					c[i] = ci < 0 ? ' ' : str[ci];
				}
			}
			return c;
		}

		String ^NumberConverter::ToString(float number)
		{
			return ToString(safe_cast<double>(number));
		}

		int NumberConverter::Length::get()
		{
			return _length;
		}

		void NumberConverter::Length::set(int value)
		{
			_length = value;
		}

		int NumberConverter::DecimalCount::get()
		{
			return _length;
		}

		void NumberConverter::DecimalCount::set(int value)
		{
			_decimalCount = value;
		}
	}
}
