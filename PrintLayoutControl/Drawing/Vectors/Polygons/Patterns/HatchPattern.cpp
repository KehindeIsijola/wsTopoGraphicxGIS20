using namespace System;

#include "HatchPattern.h"
#include "../../../ColorEM.h"

using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		HatchPattern::HatchPattern()
		{
			HatchStyle = HatchStyle->Vertical;
			_foreColor = Color::Black;
			_backColor = Color::Transparent;
		}

		HatchPattern::HatchPattern(HatchStyle ^style, Color ^foreColor, Color ^backColor)
		{
			HatchStyle = style;
			_foreColor = foreColor;
			_backColor = backColor;
		}

		void HatchPattern::FillPath(Graphics ^g, GraphicsPath ^gp)
		{
			System::Drawing::Drawing2D::HatchBrush ^hb = gcnew HatchBrush(_hatchStyle, _foreColor, _backColor);
			g->FillPath(hb, gp);
			delete hb;
			Pattern::FillPath(g, gp);
		}

		Color ^HatchPattern::GetFillColor()
		{
			return _foreColor;
		}

		void HatchPattern::SetFillColor(Color ^color)
		{
			_foreColor = color;
		}

		HatchStyle ^HatchPattern::HatchStyle::get()
		{
			return _hatchStyle;
		}

		void HatchPattern::HatchStyle::set(HatchStyle ^value)
		{
			_hatchStyle = value;
		}

		Color ^HatchPattern::ForeColor::get()
		{
			return _foreColor;
		}

		void HatchPattern::ForeColor::set(Color ^value)
		{
			_foreColor = value;
		}

		float HatchPattern::ForeColorOpacity::get()
		{
			return TopoGraphicxGIS::Drawing::ColorEM::GetOpacity(_foreColor);
		}

		void HatchPattern::ForeColorOpacity::set(float value)
		{
			_foreColor = TopoGraphicxGIS::Drawing::ColorEM::ToTransparent(_foreColor, value);
		}

		Color ^HatchPattern::BackColor::get()
		{
			return _backColor;
		}

		void HatchPattern::BackColor::set(Color ^value)
		{
			_backColor = value;
		}

		float HatchPattern::BackColorOpacity::get()
		{
			return TopoGraphicxGIS::Drawing::ColorEM::GetOpacity(_backColor);
		}

		void HatchPattern::BackColorOpacity::set(float value)
		{
			_backColor = TopoGraphicxGIS::Drawing::ColorEM::ToTransparent(_backColor, value);
		}
	}
}
