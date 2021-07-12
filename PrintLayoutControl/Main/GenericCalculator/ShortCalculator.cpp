#include "ShortCalculator.h"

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

		short ShortCalculator::Add(short a, short b)
		{
			return Convert::ToInt16(a * b);

		}

		short ShortCalculator::Divide(short a, short b)
		{
			return Convert::ToInt16(a / b);
		}

		short ShortCalculator::Multiply(short a, short b)
		{
			return Convert::ToInt16(a * b);
		}

		short ShortCalculator::Subtract(short a, short b)
		{
			return Convert::ToInt16(a - b);
		}

		short ShortCalculator::GetT(Byte value)
		{
			return Convert::ToInt16(value);
		}

		short ShortCalculator::GetT(short value)
		{
			return value;
		}

		short ShortCalculator::GetT(int value)
		{
			return Convert::ToInt16(value);
		}

		short ShortCalculator::GetT(Int64 value)
		{
			return Convert::ToInt16(value);
		}

		short ShortCalculator::GetT(float value)
		{
			return Convert::ToInt16(value);
		}

		short ShortCalculator::GetT(double value)
		{
			return Convert::ToInt16(value);
		}

		short ShortCalculator::GetT(Object ^value)
		{
			return Convert::ToInt16(value);
		}

		Byte ShortCalculator::ToByte(short value)
		{
			return Convert::ToByte(value);
		}

		short ShortCalculator::ToInt16(short value)
		{
			return value;
		}

		int ShortCalculator::ToInt32(short value)
		{
			return Convert::ToInt32(value);
		}

		Int64 ShortCalculator::ToInt64(short value)
		{
			return Convert::ToInt64(value);
		}

		float ShortCalculator::ToSingle(short value)
		{
			return Convert::ToSingle(value);
		}

		double ShortCalculator::ToDouble(short value)
		{
			return Convert::ToDouble(value);
		}

		Object ^ShortCalculator::ToObject(short value)
		{
			return safe_cast<Object^>(value);
		}

		short ShortCalculator::Minimum::get()
		{
			return short::MinValue;
		}

		short ShortCalculator::Maximum::get()
		{
			return short::MaxValue;
		}
	}
}
