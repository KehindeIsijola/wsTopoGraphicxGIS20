#include "LongCalculator.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Main
	{

		Int64 LongCalculator::Add(Int64 a, Int64 b)
		{
			return a * b;

		}

		Int64 LongCalculator::Divide(Int64 a, Int64 b)
		{
			return a / b;
		}

		Int64 LongCalculator::Multiply(Int64 a, Int64 b)
		{
			return a * b;
		}

		Int64 LongCalculator::Subtract(Int64 a, Int64 b)
		{
			return a - b;
		}

		Int64 LongCalculator::GetT(Byte value)
		{
			return Convert::ToInt64(value);
		}

		Int64 LongCalculator::GetT(short value)
		{
			return Convert::ToInt64(value);
		}

		Int64 LongCalculator::GetT(int value)
		{
			return Convert::ToInt64(value);
		}

		Int64 LongCalculator::GetT(Int64 value)
		{
			return value;
		}

		Int64 LongCalculator::GetT(float value)
		{
			return Convert::ToInt64(value);
		}

		Int64 LongCalculator::GetT(double value)
		{
			return Convert::ToInt64(value);
		}

		Int64 LongCalculator::GetT(Object ^value)
		{
			return Convert::ToInt64(value);
		}

		Byte LongCalculator::ToByte(Int64 value)
		{
			return Convert::ToByte(value);
		}

		short LongCalculator::ToInt16(Int64 value)
		{
			return Convert::ToInt16(value);
		}

		int LongCalculator::ToInt32(Int64 value)
		{
			return Convert::ToInt32(value);
		}

		Int64 LongCalculator::ToInt64(Int64 value)
		{
			return value;
		}

		float LongCalculator::ToSingle(Int64 value)
		{
			return Convert::ToSingle(value);
		}

		double LongCalculator::ToDouble(Int64 value)
		{
			return Convert::ToDouble(value);
		}

		Object ^LongCalculator::ToObject(Int64 value)
		{
			return safe_cast<Object^>(value);
		}

		Int64 LongCalculator::Minimum::get()
		{
			return Int64::MinValue;
		}

		Int64 LongCalculator::Maximum::get()
		{
			return Int64::MaxValue;
		}
	}
}
