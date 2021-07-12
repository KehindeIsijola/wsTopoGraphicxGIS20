#include "LabelAlignmentButton.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		LabelAlignmentButton::LabelAlignmentButton()
		{

		}

		LabelAlignmentButton::LabelAlignmentButton(Rectangle ^bounds, Color ^backColor)
		{
			_bounds = bounds;
			_backColor = backColor;
		}

		void LabelAlignmentButton::Draw(Graphics ^g)
		{
			if (_bounds->Width == 0 || _bounds->Height == 0)
			{
				return;
			}
			Pen ^border = nullptr;
			// Pen innerBorder = Pens.White;
			Brush ^fill = nullptr;
			if (!_selected && !_highlighted)
			{
				border = gcnew Pen(Color::Gray);
				fill = gcnew LinearGradientBrush(Bounds, BackColor->Lighter(.2f), BackColor->Darker(.2f), 45);
			}
			if (!_selected && _highlighted)
			{
				border = gcnew Pen(Color::FromArgb(216, 240, 250));
				fill = gcnew LinearGradientBrush(Bounds, Color::FromArgb(245, 250, 253), Color::FromArgb(232, 245, 253), LinearGradientMode::Vertical);
			}
			if (_selected && !_highlighted)
			{
				border = gcnew Pen(Color::FromArgb(153, 222, 253));
				fill = gcnew LinearGradientBrush(Bounds, Color::FromArgb(241, 248, 253), Color::FromArgb(213, 239, 252), LinearGradientMode::Vertical);
			}
			if (_selected && _highlighted)
			{
				border = gcnew Pen(Color::FromArgb(182, 230, 251));
				fill = gcnew LinearGradientBrush(Bounds, Color::FromArgb(232, 246, 253), Color::FromArgb(196, 232, 250), LinearGradientMode::Vertical);
			}
			GraphicsPath ^gp = gcnew GraphicsPath();
			gp->AddRoundedRectangle(Bounds, 2);
			if (fill != nullptr)
			{
				g->FillPath(fill, gp);
			}
			if (border != nullptr)
			{
				g->DrawPath(border, gp);
			}
			delete gp;
			if (fill != nullptr)
			{
				delete fill;
			}
		}

		Rectangle ^LabelAlignmentButton::Bounds::get()
		{
			return _bounds;
		}

		void LabelAlignmentButton::Bounds::set(Rectangle ^value)
		{
			_bounds = value;
		}

		Color ^LabelAlignmentButton::BackColor::get()
		{
			return _backColor;
		}

		void LabelAlignmentButton::BackColor::set(Color ^value)
		{
			_backColor = value;
		}

		bool LabelAlignmentButton::Highlighted::get()
		{
			return _highlighted;
		}

		void LabelAlignmentButton::Highlighted::set(bool value)
		{
			_highlighted = value;
		}

		bool LabelAlignmentButton::Selected::get()
		{
			return _selected;
		}

		void LabelAlignmentButton::Selected::set(bool value)
		{
			_selected = value;
		}
	}
}
