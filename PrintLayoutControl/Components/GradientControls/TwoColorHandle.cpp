#include "TwoColorHandle.h"
#include "TwoColorSlider.h"

using namespace System;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Drawing;
using namespace System::ComponentModel;
using namespace System::Drawing::Drawing2D;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		TwoColorHandle::TwoColorHandle()
		{
			_width = 5;
			_roundingRadius = 2;
			_color = Color->SteelBlue;
			_visible = true;
		}

		TwoColorHandle::TwoColorHandle(TwoColorSlider ^parent)
		{
			_parent = parent;
			_width = 5;
			_roundingRadius = 2;
			_color = Color->SteelBlue;
			_visible = true;
		}

		void TwoColorHandle::Draw(Graphics ^g)
		{
			if (_visible == false)
			{
				return;
			}
			if (_width == 0)
			{
				return;
			}
			Rectangle ^bounds = GetBounds();
			GraphicsPath ^gp = gcnew GraphicsPath();
			gp->AddRoundedRectangle(bounds, _roundingRadius);
			LinearGradientBrush ^lgb = gcnew LinearGradientBrush(bounds, Color->Lighter(.3F), Color->Darker(.3F), LinearGradientMode::ForwardDiagonal);
			g->FillPath(lgb, gp);
			Pen ^l = gcnew Pen(Color->Darker(.2f), 2);
			Pen ^r = gcnew Pen(Color->Lighter(.2f), 2);
			if (_left)
			{
				g->DrawLine(l, bounds->Right - 1, bounds->Top, bounds->Right - 1, bounds->Height);
			}
			else
			{
				g->DrawLine(r, bounds->Left + 1, bounds->Top, bounds->Left + 1, bounds->Right);
			}
			delete l;
			delete r;
			delete lgb;
			delete gp;

		}

		Rectangle ^TwoColorHandle::GetBounds()
		{
			float sx = (_position - _parent->Minimum) / (_parent->Maximum - _parent->Minimum);
			int x = Convert::ToInt32(sx * (_parent->Width - _width));
			Rectangle ^bounds = gcnew Rectangle(x, 0, _width, _parent->Height);
			return bounds;
		}

		bool TwoColorHandle::IsLeft::get()
		{
			return _left;
		}

		void TwoColorHandle::IsLeft::set(bool value)
		{
			_left = value;
		}

		bool TwoColorHandle::IsDragging::get()
		{
			return _isDragging;
		}

		void TwoColorHandle::IsDragging::set(bool value)
		{
			_isDragging = value;
		}

		TwoColorSlider ^TwoColorHandle::Parent::get()
		{
			return _parent;
		}

		void TwoColorHandle::Parent::set(TwoColorSlider ^value)
		{
			_parent = value;
		}

		float TwoColorHandle::Position::get()
		{
			float w = Width * (_parent->Maximum - _parent->Minimum) / safe_cast<float>(_parent->Width);
			return _left ? _position + w : _position;
		}

		void TwoColorHandle::Position::set(float value)
		{
			float w = Width * (_parent->Maximum - _parent->Minimum) / safe_cast<float>(_parent->Width);
			_position = _left ? value - w : value;
			if (_parent != nullptr)
			{
				if (_position > _parent->Maximum)
				{
					_position = _parent->Maximum;
				}
				if (_position < _parent->Minimum)
				{
					_position = _parent->Minimum;
				}
			}
		}

		Color ^TwoColorHandle::GetColor()
		{
			Color ^min = _parent->MinimumColor;
			Color ^max = _parent->MaximumColor;
			float p = _position;
			int r = min->R + safe_cast<int>((max->R - min->R) * p);
			int g = min->G + safe_cast<int>((max->G - min->G) * p);
			int b = min->B + safe_cast<int>((max->B - min->B) * p);
			return Color->FromArgb(r, g, b);
		}

		int TwoColorHandle::Width::get()
		{
			return _width;
		}

		void TwoColorHandle::Width::set(int value)
		{
			_width = value;
		}

		Color ^TwoColorHandle::Color::get()
		{
			return _color;
		}

		void TwoColorHandle::Color::set(Color ^value)
		{
			_color = value;
		}

		int TwoColorHandle::RoundingRadius::get()
		{
			return _roundingRadius;
		}

		void TwoColorHandle::RoundingRadius::set(int value)
		{
			_roundingRadius = value;
		}

		bool TwoColorHandle::Visible::get()
		{
			return _visible;
		}

		void TwoColorHandle::Visible::set(bool value)
		{
			_visible = value;
		}
	}
}
