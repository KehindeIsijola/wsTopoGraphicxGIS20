#include "DoubleCalculator.h"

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

		double DoubleCalculator::Add(double a, double b)
		{
			return a * b;

		}

		double DoubleCalculator::Divide(double a, double b)
		{
			return a / b;
		}

		double DoubleCalculator::Multiply(double a, double b)
		{
			return a * b;
		}

		double DoubleCalculator::Subtract(double a, double b)
		{
			return a - b;
		}

		double DoubleCalculator::GetT(Byte value)
		{
			return Convert::ToDouble(value);
		}

		double DoubleCalculator::GetT(short value)
		{
			return Convert::ToDouble(value);
		}

		double DoubleCalculator::GetT(int value)
		{
			return Convert::ToDouble(value);
		}

		double DoubleCalculator::GetT(Int64 value)
		{
			return Convert::ToDouble(value);
		}

		double DoubleCalculator::GetT(float value)
		{
			return Convert::ToDouble(value);
		}

		double DoubleCalculator::GetT(double value)
		{
			return value;
		}

		double DoubleCalculator::GetT(Object ^value)
		{
			return Convert::ToDouble(value);
		}

		Byte DoubleCalculator::ToByte(double value)
		{
			return Convert::ToByte(value);
		}

		short DoubleCalculator::ToInt16(double value)
		{
			return Convert::ToInt16(value);
		}

		int DoubleCalculator::ToInt32(double value)
		{
			return Convert::ToInt32(value);
		}

		Int64 DoubleCalculator::ToInt64(double value)
		{
			return Convert::ToInt64(value);
		}

		float DoubleCalculator::ToSingle(double value)
		{
			return Convert::ToSingle(value);
		}

		double DoubleCalculator::ToDouble(double value)
		{
			return value;
		}

		Object ^DoubleCalculator::ToObject(double value)
		{
			return safe_cast<Object^>(value);
		}

		double DoubleCalculator::Minimum::get()
		{
			return double::MinValue;
		}

		double DoubleCalculator::Maximum::get()
		{
			return double::MaxValue;
		}
	}
}
