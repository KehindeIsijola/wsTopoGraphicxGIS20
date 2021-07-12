using namespace System;

#include "CustomSymbolProvider.h"
#include "CustomSymbolizer.h"
#include "../Vectors/Points/PointSymbolizer.h"
#include "../Vectors/Points/Symbols/CharacterSymbol.h"
#include "../Vectors/Points/Symbols/PointTypes.h"
#include "../Vectors/Lines/LineSymbolizer.h"
#include "CustomLineSymbolizer.h"
#include "../Vectors/Lines/Strokes/SimpleStroke.h"
#include "../Vectors/Lines/Strokes/CartographicStroke.h"
#include "../Vectors/Polygons/PolygonSymbolizer.h"

using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Linq;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		CustomSymbolProvider::CustomSymbolProvider()
		{
			_list = gcnew List<CustomSymbolizer^>();
			_list->AddRange(getBasicPointSymbols());
			_list->AddRange(getBasicLineSymbols());
			_list->AddRange(getBasicPolygonSymbols());
		}

		array<String^> ^CustomSymbolProvider::GetAvailableCategories(SymbolizerTypes symbolType)
		{
			auto query = (from item in _list where item->SymbolType == symbolType select item::Category)->Distinct();

			return query->ToArray();
		}

		List<CustomSymbolizer^> ^CustomSymbolProvider::getBasicPointSymbols()
		{
			List<CustomSymbolizer^> ^lst = gcnew List<CustomSymbolizer^>();

			PointSymbolizer ^s1 = gcnew PointSymbolizer();
			constexpr Char ch = '\u21e6';
			s1->Symbols->Add(gcnew CharacterSymbol(ch, "arial", Color::Blue,10.0));
			lst->Add(gcnew CustomSymbolizer(s1, "symbol01", "arrow1", "arrows"));

			PointSymbolizer ^s2 = gcnew PointSymbolizer(Color::Beige, PointShapes::Ellipse, 7.0);
			lst->Add(gcnew CustomSymbolizer(s2, "symbol02", "circle1", "default"));

			return lst;
		}

		List<CustomSymbolizer^> ^CustomSymbolProvider::getBasicLineSymbols()
		{
			List<CustomSymbolizer^> ^lst = gcnew List<CustomSymbolizer^>();

			LineSymbolizer ^sym1 = gcnew LineSymbolizer();
			CustomLineSymbolizer ^cust1 = gcnew CustomLineSymbolizer();
			cust1->Symbolizer = sym1;
			cust1->UniqueName = "line_0001";
			cust1->Category = "default";
			lst->Add(cust1);


			LineSymbolizer ^sym2 = gcnew LineSymbolizer();
			sym2->Strokes->Clear();
			SimpleStroke ^stroke1 = gcnew SimpleStroke(2.5, Color::Brown);
			sym2->Strokes->Add(stroke1);
			SimpleStroke ^stroke0 = gcnew SimpleStroke(1.0, Color::Yellow);
			sym2->Strokes->Add(stroke0);
			CustomLineSymbolizer ^cust2 = gcnew CustomLineSymbolizer();
			cust2->Symbolizer = sym2;
			cust2->UniqueName = "line_0002";
			cust2->Category = "default";
			lst->Add(cust2);

			LineSymbolizer ^sym3 = gcnew LineSymbolizer();
			sym3->Strokes->Clear();
			CartographicStroke ^stroke3 = gcnew CartographicStroke(Color::Brown);
			stroke3->DashStyle = System::Drawing::Drawing2D::DashStyle::Dash;
			sym3->Strokes->Add(stroke3);
			CustomLineSymbolizer ^cust3 = gcnew CustomLineSymbolizer();
			cust3->Symbolizer = sym3;
			cust3->UniqueName = "line_0003";
			cust3->Category = "travel";
			cust3->Name = "path";
			lst->Add(cust3);
			return lst;
		}

		List<CustomSymbolizer^> ^CustomSymbolProvider::getBasicPolygonSymbols()
		{
			List<CustomSymbolizer^> ^lst = gcnew List<CustomSymbolizer^>();

			PolygonSymbolizer ^s1 = gcnew PolygonSymbolizer();
			s1->SetFillColor(Color::Beige);
			lst->Add(gcnew CustomSymbolizer(s1, "poly01", "polygon 1", "default"));

			PolygonSymbolizer ^s2 = gcnew PolygonSymbolizer();
			s2->SetFillColor(Color::LightGreen);
			s2->SetOutlineWidth(2.0);
			s2->OutlineSymbolizer->SetFillColor(Color::Red);
			lst->Add(gcnew CustomSymbolizer(s2, "poly02", "polygon 2", "category2"));

			return lst;
		}
	}
}
