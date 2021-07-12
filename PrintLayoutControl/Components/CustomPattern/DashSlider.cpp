using namespace System;

#include "DashSlider.h"

using namespace System::Drawing;
using namespace TopoGraphicxGIS::Main;
using namespace System::Windows::Forms;
using namespace System::ComponentModel;
using namespace System::Drawing::Drawing2D;
using namespace TopoGraphicxGIS::Forms;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		DashSlider::DashSlider(Orientation ^sliderOrientation)
		{
			_orientation = sliderOrientation;
			_visible = true;
			_size = gcnew SizeF(20.0F, 20.0F);
		}

		void DashSlider::Draw(Graphics ^g, Rectangle ^clipRectangle)
		{
			g->SmoothingMode = SmoothingMode::AntiAlias;
			if (_visible == false)
			{
				return;
			}
			if (_image != nullptr)
			{
				g->DrawImage(_image, Position);
			}
			else
			{
				LinearGradientBrush ^br = CreateGradientBrush(Color, Bounds->Location, gcnew PointF(Bounds->Right, Bounds->Bottom));
				g->FillRectangle(br, Bounds);
				delete br;
				g->DrawRectangle(Pens::Black, Bounds->X, Bounds->Y, Bounds->Width, Bounds->Height);
			}
		}

		Image ^DashSlider::Image::get()
		{
			return _image;
		}

		void DashSlider::Image::set(Image ^value)
		{
			_image = value;
		}

		LinearGradientBrush ^DashSlider::CreateGradientBrush(Color ^color, PointF ^topLeft, PointF ^bottomRight)
		{
			float b = color->GetBrightness();
			b += .3F;
			if (b > 1.0F)
			{
				b = 1.0F;
			}
			Color ^light = Global::ColorFromHSL(color->GetHue(), color->GetSaturation(), b);
			float d = color->GetBrightness();
			d -= .3F;
			if (b < 0.0F)
			{
				b = 0.0F;
			}
			Color ^dark = Global::ColorFromHSL(color->GetHue(), color->GetSaturation(), d);
			return gcnew LinearGradientBrush(topLeft, bottomRight, light, dark);
		}

		Orientation ^DashSlider::Orientation::get()
		{
			return _orientation;
		}

		RectangleF ^DashSlider::Bounds::get()
		{
			return gcnew RectangleF(_position, _size);
		}

		Color ^DashSlider::Color::get()
		{
			return _color;
		}

		void DashSlider::Color::set(Color ^value)
		{
			_color = value;
		}

		bool DashSlider::IsDragging::get()
		{
			return _isDragging;
		}

		void DashSlider::IsDragging::set(bool value)
		{
			_isDragging = value;
		}

		PointF ^DashSlider::Position::get()
		{
			return _position;
		}

		void DashSlider::Position::set(PointF ^value)
		{
			_position = value;
		}

		SizeF ^DashSlider::Size::get()
		{
			return _size;
		}

		void DashSlider::Size::set(SizeF ^value)
		{
			_size = value;
		}

		bool DashSlider::Visible::get()
		{
			return _visible;
		}

		void DashSlider::Visible::set(bool value)
		{
			_visible = value;
		}
	}
}
