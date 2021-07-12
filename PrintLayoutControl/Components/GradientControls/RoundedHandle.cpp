#include "RoundedHandle.h"
#include "GradientSlider.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace System::ComponentModel;
using namespace System::Drawing::Drawing2D;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		RoundedHandle::RoundedHandle()
		{
			_width = 10;
			_roundingRadius = 4;
			_color = Color->SteelBlue;
			_visible = true;
		}

		RoundedHandle::RoundedHandle(GradientSlider ^parent)
		{
			_parent = parent;
			_width = 10;
			_roundingRadius = 4;
			_color = Color->SteelBlue;
			_visible = true;
		}

		void RoundedHandle::Draw(Graphics ^g)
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
			delete lgb;
			delete gp;

		}

		Rectangle ^RoundedHandle::GetBounds()
		{
			float sx = (_position - _parent->Minimum) / (_parent->Maximum - _parent->Minimum);
			int x = Convert::ToInt32(sx * (_parent->Width - _width));
			Rectangle ^bounds = gcnew Rectangle(x, 0, _width, _parent->Height);
			return bounds;
		}

		bool RoundedHandle::IsDragging::get()
		{
			return _isDragging;
		}

		void RoundedHandle::IsDragging::set(bool value)
		{
			_isDragging = value;
		}

		GradientSlider ^RoundedHandle::Parent::get()
		{
			return _parent;
		}

		void RoundedHandle::Parent::set(GradientSlider ^value)
		{
			_parent = value;
		}

		float RoundedHandle::Position::get()
		{
			return _position;
		}

		void RoundedHandle::Position::set(float value)
		{
			_position = value;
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

		int RoundedHandle::Width::get()
		{
			return _width;
		}

		void RoundedHandle::Width::set(int value)
		{
			_width = value;
		}

		Color ^RoundedHandle::Color::get()
		{
			return _color;
		}

		void RoundedHandle::Color::set(Color ^value)
		{
			_color = value;
		}

		int RoundedHandle::RoundingRadius::get()
		{
			return _roundingRadius;
		}

		void RoundedHandle::RoundingRadius::set(int value)
		{
			_roundingRadius = value;
		}

		bool RoundedHandle::Visible::get()
		{
			return _visible;
		}

		void RoundedHandle::Visible::set(bool value)
		{
			_visible = value;
		}
	}
}
