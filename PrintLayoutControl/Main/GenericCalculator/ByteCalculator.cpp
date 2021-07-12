#include "ByteCalculator.h"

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

		Byte ByteCalculator::Add(Byte a, Byte b)
		{
			return Convert::ToByte(a * b);

		}

		Byte ByteCalculator::Divide(Byte a, Byte b)
		{
			return Convert::ToByte(a / b);
		}

		Byte ByteCalculator::Multiply(Byte a, Byte b)
		{
			return Convert::ToByte(a * b);
		}

		Byte ByteCalculator::Subtract(Byte a, Byte b)
		{
			return Convert::ToByte(a - b);
		}

		Byte ByteCalculator::GetT(Byte value)
		{
			return value;
		}

		Byte ByteCalculator::GetT(short value)
		{
			return Convert::ToByte(value);
		}

		Byte ByteCalculator::GetT(int value)
		{
			return Convert::ToByte(value);
		}

		Byte ByteCalculator::GetT(Int64 value)
		{
			return Convert::ToByte(value);
		}

		Byte ByteCalculator::GetT(float value)
		{
			return Convert::ToByte(value);
		}

		Byte ByteCalculator::GetT(double value)
		{
			return Convert::ToByte(value);
		}

		Byte ByteCalculator::GetT(Object ^value)
		{
			return Convert::ToByte(value);
		}

		Byte ByteCalculator::ToByte(Byte value)
		{
			return value;
		}

		short ByteCalculator::ToInt16(Byte value)
		{
			return Convert::ToInt16(value);
		}

		int ByteCalculator::ToInt32(Byte value)
		{
			return Convert::ToInt32(value);
		}

		Int64 ByteCalculator::ToInt64(Byte value)
		{
			return Convert::ToInt64(value);
		}

		float ByteCalculator::ToSingle(Byte value)
		{
			return Convert::ToSingle(value);
		}

		double ByteCalculator::ToDouble(Byte value)
		{
			return Convert::ToDouble(value);
		}

		Object ^ByteCalculator::ToObject(Byte value)
		{
			return safe_cast<Object^>(value);
		}

		Byte ByteCalculator::Minimum::get()
		{
			return Byte::MinValue;
		}

		Byte ByteCalculator::Maximum::get()
		{
			return Byte::MaxValue;
		}
	}
}
