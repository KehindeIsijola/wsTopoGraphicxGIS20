using namespace System;

#include "CustomLineSymbolProvider.h"
#include "CustomLineSymbolizer.h"
#include "../Vectors/Lines/LineSymbolizer.h"
#include "../Vectors/Lines/Strokes/SimpleStroke.h"
#include "../Vectors/Lines/Strokes/CartographicStroke.h"

using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Linq;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		CustomLineSymbolProvider::CustomLineSymbolProvider()
		{
			_list = GetLineSymbols();
		}

		List<String^> ^CustomLineSymbolProvider::GetAvailableCategories()
		{
			auto query = (from item in _list select item::Category)->Distinct();
			return query->ToList();
		}

		List<CustomLineSymbolizer^> ^CustomLineSymbolProvider::GetAllSymbols()
		{
			return _list;
		}

		List<CustomLineSymbolizer^> ^CustomLineSymbolProvider::GetSymbolsByCategory(String ^categoryName)
		{
			if (categoryName != String::Empty)
			{
				auto query = (from item in _list where item->Category == categoryName select item);

				return query->ToList();
			}
			return GetAllSymbols();
		}

		List<CustomLineSymbolizer^> ^CustomLineSymbolProvider::GetLineSymbols()
		{
			List<CustomLineSymbolizer^> ^lst = gcnew List<CustomLineSymbolizer^>();




			LineSymbolizer ^sym1 = gcnew LineSymbolizer();
			sym1->Strokes->Clear();
			SimpleStroke ^stroke11 = gcnew SimpleStroke(Color::DarkGray);
			sym1->Strokes->Add(stroke11);
			CustomLineSymbolizer ^cust1 = gcnew CustomLineSymbolizer();
			cust1->Symbolizer = sym1;
			cust1->UniqueName = "line_0001";
			cust1->Name = "simple line";
			cust1->Category = "Transportation";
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
			cust2->Name = "Road";
			cust2->Category = "Transportation";
			lst->Add(cust2);

			LineSymbolizer ^sym3 = gcnew LineSymbolizer();
			sym3->Strokes->Clear();
			CartographicStroke ^stroke3 = gcnew CartographicStroke(Color::Brown);
			stroke3->DashStyle = System::Drawing::Drawing2D::DashStyle::Dash;
			sym3->Strokes->Add(stroke3);
			CustomLineSymbolizer ^cust3 = gcnew CustomLineSymbolizer();
			cust3->Symbolizer = sym3;
			cust3->UniqueName = "line_0003";
			cust3->Category = "Transportation";
			cust3->Name = "Path";
			lst->Add(cust3);

			LineSymbolizer ^sym4 = gcnew LineSymbolizer();
			sym4->Strokes->Clear();
			SimpleStroke ^stroke41 = gcnew SimpleStroke(4.5,Color::Gray);
			SimpleStroke ^stroke42 = gcnew SimpleStroke(2.5, Color::Yellow);
			SimpleStroke ^stroke43 = gcnew SimpleStroke(0.5, Color::Gray);
			sym4->Strokes->Add(stroke41);
			sym4->Strokes->Add(stroke42);
			sym4->Strokes->Add(stroke43);
			CustomLineSymbolizer ^cust4 = gcnew CustomLineSymbolizer();
			cust4->Symbolizer = sym4;
			cust4->UniqueName = "line_0004";
			cust4->Category = "Transportation";
			cust4->Name = "Highway";
			lst->Add(cust4);

			LineSymbolizer ^sym5 = gcnew LineSymbolizer();
			sym5->Strokes->Clear();
			CartographicStroke ^stroke51 = gcnew CartographicStroke(Color::Gray);
			CartographicStroke ^stroke52 = gcnew CartographicStroke(Color::LightPink);
			stroke52->Width = 4.0;
			stroke52->Offset = 2.5f;
			stroke52->DashStyle = System::Drawing::Drawing2D::DashStyle::DashDotDot;
			sym5->Strokes->Add(stroke51);
			sym5->Strokes->Add(stroke52);
			CustomLineSymbolizer ^cust5 = gcnew CustomLineSymbolizer();
			cust5->Symbolizer = sym5;
			cust5->UniqueName = "line_0005";
			cust5->Category = "Boundaries";
			cust5->Name = "Boundary 1";
			lst->Add(cust5);


			LineSymbolizer ^sym6 = gcnew LineSymbolizer();
			sym6->Strokes->Clear();
			SimpleStroke ^stroke53 = gcnew SimpleStroke(Color::DarkBlue);
			SimpleStroke ^stroke54 = gcnew SimpleStroke(Color::LightBlue);
			stroke53->Width = 3;
			sym6->Strokes->Add(stroke53);
			sym6->Strokes->Add(stroke54);
			CustomLineSymbolizer ^cust6 = gcnew CustomLineSymbolizer();
			cust6->Symbolizer = sym6;
			cust6->UniqueName = "line_0006";
			cust6->Category = "Rivers";
			cust6->Name = "River";
			lst->Add(cust6);

			return lst;
		}

		IEnumerable<CustomLineSymbolizer^> ^CustomLineSymbolProvider::Load(String ^fileName)
		{
			_list->Load(fileName);
			return _list;
		}

		void CustomLineSymbolProvider::Save(String ^fileName)
		{
			_list->Save(fileName);
		}
	}
}
