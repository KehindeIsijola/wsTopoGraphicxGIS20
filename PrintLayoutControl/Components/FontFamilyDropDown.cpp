using namespace System;

#include "FontFamilyDropDown.h"

using namespace System::Drawing;
using namespace TopoGraphicxGIS::Main;
using namespace System::Windows::Forms;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		void FontFamilyDropDown::OnDrawItem(DrawItemEventArgs ^e)
		{

			Rectangle ^outer = e->Bounds;
			outer->Inflate(1, 1);
			e->Graphics.FillRectangle(Brushes::White, outer);
			Brush ^fontBrush = Brushes::Black;
			if ((e->State & DrawItemState::Selected) == DrawItemState::Selected)
			{
				Rectangle ^r = e->Bounds;
				r->Inflate(-1, -1);
				e->Graphics.FillRectangle(Global::HighlightBrush(r, Color::FromArgb(215, 238, 252)), r);
				Pen ^p = gcnew Pen(Color::FromArgb(215, 238, 252));
				Global::DrawRoundedRectangle(e->Graphics, p, e->Bounds);
				delete p;
			}


			String ^name = Items[e->Index].ToString();
			FontFamily ^ff = gcnew FontFamily(name);
			Font ^fnt = gcnew Font("Arial", 10, FontStyle::Regular);
			if (ff->IsStyleAvailable(FontStyle::Regular))
			{
				fnt = gcnew Font(name, 10, FontStyle::Regular);
			}
			else if (ff->IsStyleAvailable(FontStyle::Italic))
			{
				fnt = gcnew Font(name, 10, FontStyle::Italic);
			}
			SizeF ^box = e->Graphics.MeasureString(name, Font);
			e->Graphics.DrawString(name, Font, fontBrush, e->Bounds.X, e->Bounds.Y);
			e->Graphics.DrawString("ABC", fnt, fontBrush, e->Bounds.X + box->Width, e->Bounds.Y);

		}
	}
}
