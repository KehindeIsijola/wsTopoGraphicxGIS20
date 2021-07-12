#include "HueHandle.h"
#include "HueSlider.h"

using namespace System;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Drawing;
using namespace System::ComponentModel;
using namespace System::Drawing::Drawing2D;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		HueHandle::HueHandle()
		{

			_width = 5;
			_roundingRadius = 2;
			_color = Color->SteelBlue;
			_visible = true;
		}

		HueHandle::HueHandle(HueSlider ^parent)
		{
			_parent = parent;
			_width = 5;
			_roundingRadius = 2;
			_color = Color->SteelBlue;
			_visible = true;
		}

		void HueHandle::Draw(Graphics ^g)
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

		Rectangle ^HueHandle::GetBounds()
		{
			float sx = (_position - _parent->Minimum) / (_parent->Maximum - _parent->Minimum);
			int x = Convert::ToInt32(sx * (_parent->Width - _width));
			Rectangle ^bounds = gcnew Rectangle(x, 0, _width, _parent->Height);
			return bounds;
		}

		bool HueHandle::IsDragging::get()
		{
			return _isDragging;
		}

		void HueHandle::IsDragging::set(bool value)
		{
			_isDragging = value;
		}

		HueSlider ^HueHandle::Parent::get()
		{
			return _parent;
		}

		void HueHandle::Parent::set(HueSlider ^value)
		{
			_parent = value;
		}

		float HueHandle::Position::get()
		{
			float w = Width * (_parent->Maximum - _parent->Minimum) / safe_cast<float>(_parent->Width);
			return _left ? _position + w: _position;
		}

		void HueHandle::Position::set(float value)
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

		bool HueHandle::Left::get()
		{
			return _left;
		}

		void HueHandle::Left::set(bool value)
		{
			_left = value;
		}

		int HueHandle::Width::get()
		{
			return _width;
		}

		void HueHandle::Width::set(int value)
		{
			_width = value;
		}

		Color ^HueHandle::Color::get()
		{
			return _color;
		}

		void HueHandle::Color::set(Color ^value)
		{
			_color = value;
		}

		int HueHandle::RoundingRadius::get()
		{
			return _roundingRadius;
		}

		void HueHandle::RoundingRadius::set(int value)
		{
			_roundingRadius = value;
		}

		bool HueHandle::Visible::get()
		{
			return _visible;
		}

		void HueHandle::Visible::set(bool value)
		{
			_visible = value;
		}
	}
}
