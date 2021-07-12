#include "PointSymbolizer.h"
#include "Symbols/ISymbol.h"
#include "Symbols/ISimpleSymbol.h"
#include "Symbols/SimpleSymbol.h"
#include "Symbols/IPictureSymbol.h"
#include "Symbols/PictureSymbol.h"
#include "../../Size2D.h"
#include "Symbols/CharacterSymbol.h"
#include "../../ScaleModes.h"
#include "Symbols/IOutlinedSymbol.h"
#include "Symbols/SymbolListEM.h"
#include "Symbols/IColorable.h"
#include "../../RandomEM.h"
#include "Symbols/SymbolTypes.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		PointSymbolizer::PointSymbolizer()
		{
			Configure();

		}

		PointSymbolizer::PointSymbolizer(ISymbol ^symbol)
		{
			FeatureSymbolizer::Smoothing = true;
			_symbols = gcnew CopyList<ISymbol^>(gcnew array<TopoGraphicxGIS::Drawing::ISymbol^> {symbol});
		}

		PointSymbolizer::PointSymbolizer(IEnumerable<ISymbol^> ^presetSymbols)
		{
			FeatureSymbolizer::Smoothing = true;
			_symbols = gcnew CopyList<ISymbol^>();
			for each (ISymbol ^symbol in presetSymbols)
			{
				_symbols->Add(symbol);
			}
		}

		PointSymbolizer::PointSymbolizer(Color ^color, PointShapes shape, double size)
		{
			FeatureSymbolizer::Smoothing = true;
			_symbols = gcnew CopyList<ISymbol^>();
			ISimpleSymbol ^ss = gcnew SimpleSymbol(color, shape, size);
			_symbols->Add(ss);
		}

		PointSymbolizer::PointSymbolizer(Image ^image, double size)
		{
			_symbols = gcnew CopyList<ISymbol^>();
			IPictureSymbol ^ps = gcnew PictureSymbol(image);
			ps->Size = gcnew Size2D(size, size);
			_symbols->Add(ps);
		}

		PointSymbolizer::PointSymbolizer(Char character, String ^fontFamily, Color ^color, double size)
		{
			_symbols = gcnew CopyList<ISymbol^>();
			CharacterSymbol ^cs = gcnew CharacterSymbol(character, fontFamily, color, size);
			_symbols->Add(cs);
		}

		PointSymbolizer::PointSymbolizer(bool selected)
		{
			Configure();
			if (!selected)
			{
				return;
			}
			ISimpleSymbol ^ss = dynamic_cast<ISimpleSymbol^>(_symbols[0]);
			if (ss != nullptr)
			{
				ss->Color = Color::Cyan;
			}
		}

		PointSymbolizer::PointSymbolizer(bool selected, IEnvelope ^extents)
		{
			Configure();

			FeatureSymbolizer::ScaleMode = ScaleModes::Geographic;
			FeatureSymbolizer::Smoothing = false;
			ISymbol ^s = _symbols[0];
			if (s == nullptr)
			{
				return;
			}
			s->Size->Width = extents->Width / 100;
			s->Size->Height = extents->Width / 100;
			ISimpleSymbol ^ss = dynamic_cast<ISimpleSymbol^>(_symbols[0]);
			if (ss != nullptr && selected)
			{
				ss->Color = Color::Cyan;
			}


		}

		void PointSymbolizer::Configure()
		{
			_symbols = gcnew CopyList<ISymbol^>();
			ISimpleSymbol ^ss = gcnew SimpleSymbol();
			ss->Color = Global::RandomColor();
			ss->Opacity = 1.0F;
			ss->PointShape = PointShapes::Rectangle;
			Smoothing = true;
			ScaleMode = ScaleModes::Symbolic;
			_symbols->Add(ss);

		}

		void PointSymbolizer::SetOutline(Color ^outlineColor, double width)
		{
			if (_symbols == nullptr)
			{
				return;
			}
			if (_symbols->Count == 0)
			{
				return;
			}
			for each (ISymbol ^symbol in _symbols)
			{
				IOutlinedSymbol ^oSymbol = dynamic_cast<IOutlinedSymbol^>(symbol);
				if (oSymbol == nullptr)
				{
					continue;
				}
				oSymbol->OutlineColor = outlineColor;
				oSymbol->OutlineWidth = width;
				oSymbol->UseOutline = true;
			}
			FeatureSymbolizer::SetOutline(outlineColor, width);
		}

		Size2D ^PointSymbolizer::GetSize()
		{
			return TopoGraphicxGIS::Drawing::SymbolListEM::GetBoundingSize(_symbols);
		}

		void PointSymbolizer::SetSize(Size2D ^value)
		{
			Size2D ^oldSize = TopoGraphicxGIS::Drawing::SymbolListEM::GetBoundingSize(_symbols);
			double dX = value->Width / oldSize->Width;
			double dY = value->Height / oldSize->Height;
			for each (ISymbol ^symbol in _symbols)
			{
				Size2D ^os = symbol->Size;
				symbol->Size = gcnew Size2D(os->Width * dX, os->Height * dY);
			}

		}

		Size ^PointSymbolizer::GetLegendSymbolSize()
		{
			Size2D ^sz = GetSize();
			int w = safe_cast<int>(sz->Width);
			int h = safe_cast<int>(sz->Height);
			if (w < 1)
			{
				w = 1;
			}
			if (w > 128)
			{
				w = 128;
			}
			if (h < 1)
			{
				h = 1;
			}
			if (h > 128)
			{
				h = 128;
			}
			return gcnew Size(w, h);
		}

		Color ^PointSymbolizer::GetFillColor()
		{
			if (_symbols == nullptr)
			{
				return Color::Empty;
			}
			if (_symbols->Count == 0)
			{
				return Color::Empty;
			}
			IColorable ^c = dynamic_cast<IColorable^>(_symbols[_symbols->Count - 1]);
			return c == nullptr ? Color::Empty : c->Color;
		}

		void PointSymbolizer::SetFillColor(Color ^color)
		{
			if (_symbols == nullptr)
			{
				return;
			}
			if (_symbols->Count == 0)
			{
				return;
			}
			_symbols[_symbols->Count - 1]->SetColor(color);
		}

		void PointSymbolizer::Draw(Graphics ^g, Rectangle ^target)
		{
			Size2D ^size = GetSize();
			double scaleH = target->Width / size->Width;
			double scaleV = target->Height / size->Height;
			double scale = Math::Min(scaleH, scaleV);
			Matrix ^old = g->Transform;
			Matrix ^shift = g->Transform;
			shift->Translate(target->X + target->Width / 2, target->Y + target->Height / 2);
			g->Transform = shift;
			Draw(g, scale);
			g->Transform = old;
		}

		void PointSymbolizer::Draw(Graphics ^g, double scaleSize)
		{
			if (Smoothing)
			{
				g->SmoothingMode = SmoothingMode::AntiAlias;
				g->TextRenderingHint = System::Drawing->Text->TextRenderingHint.AntiAlias;
			}
			else
			{
				g->SmoothingMode = SmoothingMode::None;
				g->TextRenderingHint = System::Drawing->Text->TextRenderingHint.SystemDefault;
			}
			for each (ISymbol ^symbol in _symbols)
			{
				symbol->Draw(g, scaleSize);
			}
		}

		void PointSymbolizer::Scale(double value)
		{
			for each (ISymbol ^symbol in _symbols)
			{
				symbol->Scale(value);
			}
		}

		IList<ISymbol^> ^PointSymbolizer::Symbols::get()
		{
			return _symbols;
		}

		void PointSymbolizer::Symbols::set(IList<ISymbol^> ^value)
		{
			_symbols = value;
		}

		void PointSymbolizer::OnRandomize(Random ^generator)
		{
			SymbolTypes type = TopoGraphicxGIS::Drawing::RandomEM::NextEnum<SymbolTypes>(generator);
			_symbols->Clear();
			switch (type)
			{
				case SymbolTypes::Custom:
					_symbols->Add(gcnew SimpleSymbol());
					break;
				case SymbolTypes::Character:
					_symbols->Add(gcnew CharacterSymbol());
					break;
				case SymbolTypes::Picture:
					_symbols->Add(gcnew CharacterSymbol());
					break;
				case SymbolTypes::Simple:
					_symbols->Add(gcnew SimpleSymbol());
					break;
			}
			// This part will actually randomize the sub-member
			FeatureSymbolizer::OnRandomize(generator);
		}
	}
}
