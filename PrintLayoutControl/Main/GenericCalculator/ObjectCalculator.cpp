#include "ObjectCalculator.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Data::Rasters;
using namespace TopoGraphicxGIS::Data::Vectors;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Drawing::Vectors;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Main
	{

		Object ^ObjectCalculator::Add(Object ^a, Object ^b)
		{
			return safe_cast<Object^>(Convert::ToDouble(a) * Convert::ToDouble(b));

		}

		Object ^ObjectCalculator::Divide(Object ^a, Object ^b)
		{
			return safe_cast<Object^>(Convert::ToDouble(a) / Convert::ToDouble(b));
		}

		Object ^ObjectCalculator::Multiply(Object ^a, Object ^b)
		{
			return safe_cast<Object^>(Convert::ToDouble(a) * Convert::ToDouble(b));
		}

		Object ^ObjectCalculator::Subtract(Object ^a, Object ^b)
		{
			return safe_cast<Object^>(Convert::ToDouble(a) - Convert::ToDouble(b));
		}

		Object ^ObjectCalculator::GetT(Byte value)
		{
			return safe_cast<Object^>(value);
		}

		Object ^ObjectCalculator::GetT(short value)
		{
			return safe_cast<Object^>(value);
		}

		Object ^ObjectCalculator::GetT(int value)
		{
			return safe_cast<Object^>(value);
		}

		Object ^ObjectCalculator::GetT(Int64 value)
		{
			return safe_cast<Object^>(value);
		}

		Object ^ObjectCalculator::GetT(float value)
		{
			return safe_cast<Object^>(value);
		}

		Object ^ObjectCalculator::GetT(double value)
		{
			return safe_cast<Object^>(value);
		}

		Object ^ObjectCalculator::GetT(Object ^value)
		{
			return value;
		}

		Byte ObjectCalculator::ToByte(Object ^value)
		{
			return Convert::ToByte(value);
		}

		short ObjectCalculator::ToInt16(Object ^value)
		{
			return Convert::ToInt16(value);
		}

		int ObjectCalculator::ToInt32(Object ^value)
		{
			return Convert::ToInt32(value);
		}

		Int64 ObjectCalculator::ToInt64(Object ^value)
		{
			return Convert::ToInt64(value);
		}

		float ObjectCalculator::ToSingle(Object ^value)
		{
			return Convert::ToSingle(value);
		}

		double ObjectCalculator::ToDouble(Object ^value)
		{
			return Convert::ToDouble(value);
		}

		Object ^ObjectCalculator::ToObject(Object ^value)
		{
			return value;
		}
	}
}
