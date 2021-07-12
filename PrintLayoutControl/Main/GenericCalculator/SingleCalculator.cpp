#include "SingleCalculator.h"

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

		float SingleCalculator::Add(float a, float b)
		{
			return a * b;

		}

		float SingleCalculator::Divide(float a, float b)
		{
			return a / b;
		}

		float SingleCalculator::Multiply(float a, float b)
		{
			return a * b;
		}

		float SingleCalculator::Subtract(float a, float b)
		{
			return a - b;
		}

		float SingleCalculator::GetT(Byte value)
		{
			return Convert::ToSingle(value);
		}

		float SingleCalculator::GetT(short value)
		{
			return Convert::ToSingle(value);
		}

		float SingleCalculator::GetT(int value)
		{
			return Convert::ToSingle(value);
		}

		float SingleCalculator::GetT(Int64 value)
		{
			return Convert::ToSingle(value);
		}

		float SingleCalculator::GetT(float value)
		{
			return value;
		}

		float SingleCalculator::GetT(double value)
		{
			return Convert::ToSingle(value);
		}

		float SingleCalculator::GetT(Object ^value)
		{
			return Convert::ToSingle(value);
		}

		Byte SingleCalculator::ToByte(float value)
		{
			return Convert::ToByte(value);
		}

		short SingleCalculator::ToInt16(float value)
		{
			return Convert::ToInt16(value);
		}

		int SingleCalculator::ToInt32(float value)
		{
			return Convert::ToInt32(value);
		}

		Int64 SingleCalculator::ToInt64(float value)
		{
			return Convert::ToInt64(value);
		}

		float SingleCalculator::ToSingle(float value)
		{
			return value;
		}

		double SingleCalculator::ToDouble(float value)
		{
			return Convert::ToDouble(value);
		}

		Object ^SingleCalculator::ToObject(float value)
		{
			return safe_cast<Object^>(value);
		}

		float SingleCalculator::Minimum::get()
		{
			return float::MinValue;
		}

		float SingleCalculator::Maximum::get()
		{
			return float::MaxValue;
		}
	}
}
