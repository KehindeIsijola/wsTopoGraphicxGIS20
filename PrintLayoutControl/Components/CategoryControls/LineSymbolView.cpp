#include "LineSymbolView.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		LineSymbolView::LineSymbolView()
		{

		}

		void LineSymbolView::OnDraw(Graphics ^g, Rectangle ^clip)
		{
			if (_borderStyle == BorderStyle->Fixed3D)
			{
				g->DrawLine(Pens::White, 0, Height - 1, Width - 1, Height - 1);
				g->DrawLine(Pens::White, Width - 1, 0, Width - 1, Height - 1);
				g->DrawLine(Pens::Gray, 0, 0, 0, Height - 1);
				g->DrawLine(Pens::Gray, 0, 0, Width - 1, 0);
			}
			if (_borderStyle == BorderStyle->FixedSingle)
			{
				g->DrawRectangle(Pens::Black, 0, 0, Width - 1, Height - 1);
			}
			int w = Width;
			int h = Height;
			if (_symbolizer == nullptr)
			{
				return;
			}
			int lineWidth = Convert::ToInt32(_symbolizer->GetWidth());
			if (lineWidth > 128)
			{
				lineWidth = 128;
			}
			if (lineWidth < 1)
			{
				lineWidth = 1;
			}

			GraphicsPath ^gp = gcnew GraphicsPath();
			gp->AddLines(gcnew array<Point^>
			{
				gcnew Point(lineWidth, (h * 2) / 3),
				gcnew Point(w / 3, h / 3),
				gcnew Point((w * 2) / 3, (h * 2) / 3),
				gcnew Point(w - lineWidth, h / 3)
			});
			_symbolizer->DrawPath(g, gp, 1);

		}

		void LineSymbolView::OnPaintBackground(PaintEventArgs ^pevent)
		{
			//base.OnPaintBackground(pevent);
		}

		void LineSymbolView::OnPaint(PaintEventArgs ^e)
		{
			Rectangle ^clip = e->ClipRectangle;
			if (clip->IsEmpty)
			{
				clip = ClientRectangle;
			}
			Bitmap ^bmp = gcnew Bitmap(clip->Width, clip->Height);
			Graphics ^g = Graphics::FromImage(bmp);
			g->TranslateTransform(-clip->X, -clip->Y);
			g->Clip = gcnew Region(clip);
			g->Clear(BackColor);
			g->SmoothingMode = SmoothingMode::AntiAlias;
			OnDraw(g, clip);
			delete g;
			e->Graphics.DrawImage(bmp, clip, gcnew Rectangle(0, 0, clip->Width, clip->Height), GraphicsUnit::Pixel);
		}

		ILineSymbolizer ^LineSymbolView::Symbolizer::get()
		{
			return _symbolizer;
		}

		void LineSymbolView::Symbolizer::set(ILineSymbolizer ^value)
		{
			_symbolizer = value;
			Invalidate();
		}

		BorderStyle ^LineSymbolView::BorderStyle::get()
		{
			return _borderStyle;
		}

		void LineSymbolView::BorderStyle::set(BorderStyle ^value)
		{
			_borderStyle = value;
		}
	}
}
