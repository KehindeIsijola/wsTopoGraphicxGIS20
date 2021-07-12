#include "IntCalculator.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Main
	{

		int IntCalculator::Add(int a, int b)
		{
			return a + b;

		}

		int IntCalculator::Divide(int a, int b)
		{
			return a / b;
		}

		int IntCalculator::Multiply(int a, int b)
		{
			return a * b;
		}

		int IntCalculator::Subtract(int a, int b)
		{
			return a - b;
		}

		int IntCalculator::GetT(Byte value)
		{
			return Convert::ToInt32(value);
		}

		int IntCalculator::GetT(short value)
		{
			return Convert::ToInt32(value);
		}

		int IntCalculator::GetT(int value)
		{
			return value;
		}

		int IntCalculator::GetT(Int64 value)
		{
			return Convert::ToInt32(value);
		}

		int IntCalculator::GetT(float value)
		{
			return Convert::ToInt32(value);
		}

		int IntCalculator::GetT(double value)
		{
			return Convert::ToInt32(value);
		}

		int IntCalculator::GetT(Object ^value)
		{
			return Convert::ToInt32(value);
		}

		Byte IntCalculator::ToByte(int value)
		{
			return Convert::ToByte(value);
		}

		short IntCalculator::ToInt16(int value)
		{
			return Convert::ToInt16(value);
		}

		int IntCalculator::ToInt32(int value)
		{
			return value;
		}

		Int64 IntCalculator::ToInt64(int value)
		{
			return Convert::ToInt64(value);
		}

		float IntCalculator::ToSingle(int value)
		{
			return Convert::ToSingle(value);
		}

		double IntCalculator::ToDouble(int value)
		{
			return Convert::ToDouble(value);
		}

		Object ^IntCalculator::ToObject(int value)
		{
			return safe_cast<Object^>(value);
		}

		int IntCalculator::Minimum::get()
		{
			return int::MinValue;
		}

		int IntCalculator::Maximum::get()
		{
			return int::MaxValue;
		}
	}
}
