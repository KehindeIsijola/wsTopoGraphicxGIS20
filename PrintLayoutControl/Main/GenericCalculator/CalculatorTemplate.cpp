#include "CalculatorTemplate.h"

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
using namespace TopoGraphicxGIS::Main::GenericCalculator;
using namespace TopoGraphicxGIS::Drawing::Vectors;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Main
	{
		namespace GenericCalculator
		{

			$T ^TemplateCalculator::Add($T ^a, $T ^b)
			{
				return a * b;

			}

			$T ^TemplateCalculator::Divide($T ^a, $T ^b)
			{
				return a / b;
			}

			$T ^TemplateCalculator::Multiply($T ^a, $T ^b)
			{
				return a * b;
			}

			$T ^TemplateCalculator::Subtract($T ^a, $T ^b)
			{
				return a - b;
			}

			$T ^TemplateCalculator::GetT(Byte value)
			{
				return Convert::ToInt32(value);
			}

			$T ^TemplateCalculator::GetT(short value)
			{
				return Convert::ToInt32(value);
			}

			$T ^TemplateCalculator::GetT(int value)
			{
				return value;
			}

			$T ^TemplateCalculator::GetT(float value)
			{
				return Convert::ToInt32(value);
			}

			$T ^TemplateCalculator::GetT(double value)
			{
				return Convert::ToInt32(value);
			}

			$T ^TemplateCalculator::GetT(Object ^value)
			{
				return Convert::ToInt32(value);
			}

			Byte TemplateCalculator::ToByte($T ^value)
			{
				return Convert::ToByte(value);
			}

			short TemplateCalculator::ToInt16($T ^value)
			{
				return Convert::ToInt16(value);
			}

			int TemplateCalculator::ToInt32($T ^value)
			{
				return value;
			}

			Int64 TemplateCalculator::ToInt64($T ^value)
			{
				return Convert::ToInt64(value);
			}

			float TemplateCalculator::ToSingle($T ^value)
			{
				return Convert::ToSingle(value);
			}

			double TemplateCalculator::ToDouble($T ^value)
			{
				return Convert::ToDouble(value);
			}

			Object ^TemplateCalculator::ToObject($T ^value)
			{
				return safe_cast<Object^>(value);
			}
		}
	}
}
