#include "PointSchemeFactory.h"
#include "Symbols/ISymbol.h"
#include "Symbols/PointTypes.h"
#include "Symbols/SimpleSymbol.h"
#include "PointScheme.h"
#include "../../RandomEM.h"
#include "Symbols/IColorable.h"
#include "PointCategory.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		PointSchemeFactory::PointSchemeFactory(DataTable ^table)
		{
			_random = gcnew Random(DateTime::Now.Millisecond);
			_table = table;
			_template = gcnew SimpleSymbol(Color::Green, PointShapes::Ellipse, 4);
		}

		PointScheme ^PointSchemeFactory::ColorRamp(Color ^startColor, Color ^endColor, QuickSchemeTypes schemeType)
		{
			switch (schemeType)
			{
				case QuickSchemeTypes::Box:
				{
					List<Color^> ^colors = RampColors(startColor, endColor, 6);
					return ColorBox(colors);


				}
			}
			return nullptr;
		}

		ISymbol ^PointSchemeFactory::Template::get()
		{
			return _template;
		}

		void PointSchemeFactory::Template::set(ISymbol ^value)
		{
			_template = value;
		}

		DataTable ^PointSchemeFactory::Table::get()
		{
			return _table;
		}

		void PointSchemeFactory::Table::set(DataTable ^value)
		{
			_table = value;
		}

		String ^PointSchemeFactory::ClassificationField::get()
		{
			return _classificationField;
		}

		void PointSchemeFactory::ClassificationField::set(String ^value)
		{
			_classificationField = value;
		}

		String ^PointSchemeFactory::NormalizationField::get()
		{
			return _normalizationField;
		}

		void PointSchemeFactory::NormalizationField::set(String ^value)
		{
			_normalizationField = value;
		}

		int PointSchemeFactory::NumCategories::get()
		{
			return _numCategories;
		}

		void PointSchemeFactory::NumCategories::set(int value)
		{
			_numCategories = value;
		}

		List<Color^> ^PointSchemeFactory::RandomColors(int numCategories)
		{
			List<Color^> ^randomColors = gcnew List<Color^>();
			for (int i = 0; i < numCategories; i++)
			{
				randomColors->Add(TopoGraphicxGIS::Drawing::RandomEM::NextColor(_random));
			}
			return randomColors;
		}

		List<Color^> ^PointSchemeFactory::RampColors(Color ^startColor, Color ^endColor, int numCategories)
		{
			List<Color^> ^result = gcnew List<Color^>();
			if (numCategories <= 0)
			{
				return result;
			}
			if (numCategories < 2)
			{
				result->Add(startColor);
				return result;
			}
			if (numCategories == 2)
			{
				result->Add(startColor);
				result->Add(endColor);
				return result;
			}
			double dR = (endColor->R - startColor->R) / safe_cast<double>(numCategories - 1);
			double dG = (endColor->G - startColor->G) / safe_cast<double>(numCategories - 1);
			double dB = (endColor->B - startColor->B) / safe_cast<double>(numCategories - 1);
			double dA = (endColor->A - startColor->A) / safe_cast<double>(numCategories - 1);
			for (int i = 0; i < numCategories; i++)
			{
				int A = Convert::ToInt32(startColor->A + dA * i);
				int R = Convert::ToInt32(startColor->R + dR * i);
				int G = Convert::ToInt32(startColor->G + dG * i);
				int B = Convert::ToInt32(startColor->B + dB * i);
				result->Add(Color::FromArgb(A, R, G, B));
			}
			return result;
		}

		PointScheme ^PointSchemeFactory::ColorBox(List<Color^> ^colors)
		{
			PointScheme ^ps = gcnew PointScheme();
			ps->Categories->Clear();
			for each (Color ^color in colors)
			{
				IColorable ^c = dynamic_cast<IColorable^>(_template);
				if (c != nullptr)
				{
					c->Color = color;
				}
				PointCategory ^pc = gcnew PointCategory(_template);
				ps->Categories->Add(pc);
			}
			ps->Categories[0]->FilterExpression = "[" + _classificationField + "] < ";
			return ps;
		}
	}
}
