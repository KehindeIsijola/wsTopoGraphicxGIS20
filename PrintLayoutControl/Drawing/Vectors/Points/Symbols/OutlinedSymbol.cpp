#include "OutlinedSymbol.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace System::Drawing::Drawing2D;
using namespace System::Xml;
using namespace System::Xml::Serialization;
using namespace System::ComponentModel;
using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		OutlinedSymbol::OutlinedSymbol()
		{
			_useOutline = false;
			_outlineWidth = 1;
			_outlineColor = Color::Black;
		}

		void OutlinedSymbol::CopyOutline(IOutlinedSymbol ^symbol)
		{
			_outlineColor = symbol->OutlineColor;
			_outlineWidth = symbol->OutlineWidth;
			_useOutline = symbol->UseOutline;
		}

		void OutlinedSymbol::OnDraw(Graphics ^g, double scaleSize)
		{
			Symbol::OnDraw(g, scaleSize);
			float dx = safe_cast<float>(Size->Width * scaleSize / 2);
			float dy = safe_cast<float>(Size->Height * scaleSize / 2);
			GraphicsPath ^gp = gcnew GraphicsPath();
			gp->AddRectangle(gcnew RectangleF(-dx, -dy, 2.0F * dx, 2.0f * dy));
			OnDrawOutline(g, scaleSize, gp);
			delete gp;

		}

		void OutlinedSymbol::OnDrawOutline(Graphics ^g, double scaleSize, GraphicsPath ^gp)
		{
			if (_useOutline == false)
			{
				return;
			}
			if (_outlineWidth == 0)
			{
				return;
			}
			Pen ^p = gcnew Pen(_outlineColor);
			p->Width = safe_cast<float>(scaleSize * _outlineWidth);
			p->Alignment = PenAlignment::Outset;
			g->DrawPath(p, gp);
			delete p;
		}

		Color ^OutlinedSymbol::OutlineColor::get()
		{
			return _outlineColor;
		}

		void OutlinedSymbol::OutlineColor::set(Color ^value)
		{
			_outlineColor = value;
		}

		String ^OutlinedSymbol::XmlOutlineColor::get()
		{
			return ColorTranslator::ToHtml(_outlineColor);
		}

		void OutlinedSymbol::XmlOutlineColor::set(String ^value)
		{
			_outlineColor = ColorTranslator::FromHtml(value);
		}

		float OutlinedSymbol::OutlineOpacity::get()
		{
			return safe_cast<float>(_outlineColor->A) / 255.0F;
		}

		void OutlinedSymbol::OutlineOpacity::set(float value)
		{
			int alpha = safe_cast<int>(value * 255);
			if (alpha > 255)
			{
				alpha = 255;
			}
			if (alpha < 0)
			{
				alpha = 0;
			}
			if (alpha != safe_cast<int>(_outlineColor->A))
			{
				_outlineColor = Color::FromArgb(alpha, _outlineColor);
			}
		}

		double OutlinedSymbol::OutlineWidth::get()
		{
			return _outlineWidth;
		}

		void OutlinedSymbol::OutlineWidth::set(double value)
		{
			_outlineWidth = value;
		}

		bool OutlinedSymbol::UseOutline::get()
		{
			return _useOutline;
		}

		void OutlinedSymbol::UseOutline::set(bool value)
		{
			_useOutline = value;
		}

		void OutlinedSymbol::OnRandomize(Random ^generator)
		{
			// randomize properties of the base class & any properties that are types that implement IRandomizable
			Symbol::OnRandomize(generator);

			// randomize whatever is left
			_useOutline = (generator->Next(0, 1) == 1);
			_outlineColor = Global::RandomColor();
			_outlineWidth = generator->Next();
		}
	}
}
