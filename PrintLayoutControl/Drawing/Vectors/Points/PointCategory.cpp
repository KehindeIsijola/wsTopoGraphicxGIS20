#include "PointCategory.h"
#include "PointSymbolizer.h"
#include "IPointSymbolizer.h"
#include "Symbols/PictureSymbol.h"
#include "Symbols/ISymbol.h"
#include "Symbols/IColorable.h"

using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Linq;
using namespace TopoGraphicxGIS::Geometries;
using namespace System;
using namespace System::ComponentModel;
using namespace TopoGraphicxGIS::Forms;
using namespace System::Drawing::Design;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		PointCategory::PointCategory()
		{
			Symbolizer = gcnew PointSymbolizer();
			SelectionSymbolizer = gcnew PointSymbolizer(true);
		}

		PointCategory::PointCategory(IEnvelope ^extent)
		{
			Symbolizer = gcnew PointSymbolizer(false, extent);
			SelectionSymbolizer = gcnew PointSymbolizer(true, extent);
		}

		PointCategory::PointCategory(IPointSymbolizer ^pointSymbolizer)
		{
			Symbolizer = pointSymbolizer;
			SelectionSymbolizer = pointSymbolizer->Copy();
			SelectionSymbolizer->SetFillColor(Color::Cyan);
		}

		PointCategory::PointCategory(Color ^color, PointShapes shape, double size)
		{
			Symbolizer = gcnew PointSymbolizer(color, shape, size);
			SelectionSymbolizer = gcnew PointSymbolizer(Color::Cyan, shape, size);
		}

		PointCategory::PointCategory(Char character, String ^fontFamilyName, Color ^color, double size)
		{
			Symbolizer = gcnew PointSymbolizer(character, fontFamilyName, color, size);
			SelectionSymbolizer = gcnew PointSymbolizer(character, fontFamilyName, Color::Cyan, size);
		}

		PointCategory::PointCategory(Image ^picture, double size)
		{
			Symbolizer = gcnew PointSymbolizer(picture, size);
			PictureSymbol ^ps = gcnew PictureSymbol(picture, size);
			ps->OutlineColor = Color::Cyan;
			ps->OutlineWidth = 2;
			ps->OutlineOpacity = 1.0f;
			SelectionSymbolizer = gcnew PointSymbolizer();
		}

		PointCategory::PointCategory(ISymbol ^symbol)
		{
			Symbolizer = gcnew PointSymbolizer(symbol);
			ISymbol ^copy = symbol->Copy();
			IColorable ^c = dynamic_cast<IColorable^>(copy);
			if (c != nullptr)
			{
				c->Color = Color::Cyan;
			}
			SelectionSymbolizer = gcnew PointSymbolizer(copy);
		}

		PointCategory::PointCategory(IEnumerable<ISymbol^> ^symbols)
		{
			Symbolizer = gcnew PointSymbolizer(symbols);
			List<ISymbol^> ^copy = symbols->CloneList();

			if (copy->Count() > 0)
			{
				IColorable ^c = dynamic_cast<IColorable^>(symbols->Last());
				if (c != nullptr)
				{
					c->Color = Color::Cyan;
				}
			}
			SelectionSymbolizer = gcnew PointSymbolizer(copy);
		}

		Color ^PointCategory::GetColor()
		{
			if (Symbolizer == nullptr || Symbolizer->Symbols == nullptr || Symbolizer->Symbols->Count == 0)
			{
				return Color::Gray;
			}
			ISymbol ^p = Symbolizer->Symbols[0];
			return p->GetColor();
		}

		void PointCategory::SetColor(Color ^color)
		{
			if (Symbolizer == nullptr)
			{
				return;
			}
			Symbolizer->SetFillColor(color);
		}

		IPointSymbolizer ^PointCategory::Symbolizer::get()
		{
			return dynamic_cast<IPointSymbolizer^>(FeatureCategory::Symbolizer);
		}

		void PointCategory::Symbolizer::set(IPointSymbolizer ^value)
		{
			FeatureCategory::Symbolizer = value;
		}

		Size ^PointCategory::GetLegendSymbolSize()
		{
			return Symbolizer->GetLegendSymbolSize();
		}

		IPointSymbolizer ^PointCategory::SelectionSymbolizer::get()
		{
			return dynamic_cast<IPointSymbolizer^>(FeatureCategory::SelectionSymbolizer);
		}

		void PointCategory::SelectionSymbolizer::set(IPointSymbolizer ^value)
		{
			FeatureCategory::SelectionSymbolizer = value;
		}
	}
}
