#include "SymbolPreview.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Data;
using namespace System::Linq;
using namespace System::Text;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Drawing;
using namespace System::Drawing::Drawing2D;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		SymbolPreview::SymbolPreview()
		{
			_symbolizer = gcnew PointSymbolizer();
		}

		void SymbolPreview::UpdatePreview(IFeatureSymbolizer ^symbolizer)
		{
			if (symbolizer == nullptr)
			{
				return;
			}

			_symbolizer = symbolizer;
			Graphics ^g = CreateGraphics();
			Rectangle ^rect = gcnew Rectangle(0, 0, this->Width, this->Height);

			if (dynamic_cast<PointSymbolizer^>(symbolizer) != nullptr)
			{
				DrawPointSymbolizer(dynamic_cast<PointSymbolizer^>(symbolizer), g, rect);
			}
			else if (dynamic_cast<LineSymbolizer^>(symbolizer) != nullptr)
			{
				DrawLineSymbolizer(dynamic_cast<LineSymbolizer^>(symbolizer), g, rect);
			}
			else if (dynamic_cast<PolygonSymbolizer^>(symbolizer) != nullptr)
			{
				DrawPolygonSymbolizer(dynamic_cast<PolygonSymbolizer^>(symbolizer), g, rect);
			}
			else
			{
				symbolizer->Draw(g, rect);
			}
			delete g;
		}

		void SymbolPreview::DrawLineSymbolizer(LineSymbolizer ^sym, Graphics ^g, Rectangle ^rect)
		{
			if (sym != nullptr)
			{
				g->FillRectangle(Brushes::White, rect);
				System::Drawing::Drawing2D::GraphicsPath ^gp = gcnew System::Drawing::Drawing2D::GraphicsPath();
				gp->AddLine(10, rect->Height / 2, rect->Width - 20, rect->Height / 2);
				for each (IStroke ^stroke in sym->Strokes)
				{
					stroke->DrawPath(g, gp, 1);
				}
				delete gp;
			}
		}

		void SymbolPreview::DrawPointSymbolizer(PointSymbolizer ^sym, Graphics ^g, Rectangle ^rect)
		{
			if (sym != nullptr)
			{
				g->Clear(Color::White);
				Matrix ^shift = g->Transform;
				shift->Translate(rect->Width / 2, rect->Height / 2);
				g->Transform = shift;
				double scale = 1;
				if (sym->ScaleMode == ScaleModes::Geographic || sym->GetSize()->Height > (rect->Height - 6))
				{
					scale = (rect->Height - 6) / sym->GetSize()->Height;
				}
				sym->Draw(g, scale);
			}
		}

		void SymbolPreview::DrawPolygonSymbolizer(PolygonSymbolizer ^sym, Graphics ^g, Rectangle ^rect)
		{
			if (sym != nullptr)
			{
				g->Clear(Color::White);
				Rectangle ^rect2 = gcnew Rectangle(5, 5, rect->Width - 10, rect->Height - 10);
				sym->Draw(g, rect2);
			}
		}

		void SymbolPreview::OnPaintBackground(PaintEventArgs ^pevent)
		{
			//base.OnPaintBackground(pevent);
			//OnPaint(pevent);
		}

		void SymbolPreview::OnPaint(PaintEventArgs ^e)
		{
			UpdatePreview(_symbolizer);
		}

		IFeatureSymbolizer ^SymbolPreview::Symbolizer::get()
		{
			return _symbolizer;
		}

		void SymbolPreview::Symbolizer::set(IFeatureSymbolizer ^value)
		{
			_symbolizer = value;
			UpdatePreview(_symbolizer);
		}
	}
}
