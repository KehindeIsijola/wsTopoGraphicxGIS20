using namespace System;

#include "PointSymbolView.h"

using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		PointSymbolView::PointSymbolView()
		{

		}

		void PointSymbolView::OnDraw(Graphics ^g, Rectangle ^clip)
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

			if (_symbolizer == nullptr)
			{
				return;
			}
			Size2D ^size = _symbolizer->GetSize();
			int w = safe_cast<int>(size->Width);
			int h = safe_cast<int>(size->Height);
			if (w < 1 || h < 1)
			{
				return;
			}
			Rectangle ^symbolBounds = gcnew Rectangle(Width / 2 - w / 2, Height / 2 - h / 2, w, h);
			if (!symbolBounds->IntersectsWith(clip))
			{
				return;
			}
			_symbolizer->Draw(g, symbolBounds);
		}

		void PointSymbolView::OnPaintBackground(PaintEventArgs ^pevent)
		{
			//base.OnPaintBackground(pevent);
		}

		void PointSymbolView::OnPaint(PaintEventArgs ^e)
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

		IPointSymbolizer ^PointSymbolView::Symbolizer::get()
		{
			return _symbolizer;
		}

		void PointSymbolView::Symbolizer::set(IPointSymbolizer ^value)
		{
			_symbolizer = value;
			Invalidate();
		}

		BorderStyle ^PointSymbolView::BorderStyle::get()
		{
			return _borderStyle;
		}

		void PointSymbolView::BorderStyle::set(BorderStyle ^value)
		{
			_borderStyle = value;
		}
	}
}
