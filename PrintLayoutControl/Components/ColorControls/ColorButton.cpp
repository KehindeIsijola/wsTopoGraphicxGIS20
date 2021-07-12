#include "ColorButton.h"

using namespace System;
using namespace System::Drawing;
//using namespace TopoGraphicxGIS::Drawing;
using namespace System::Windows::Forms;
using namespace System::ComponentModel;
using namespace System::Drawing::Drawing2D;

namespace TopoGraphicxGIS
{
	namespace Components
	{

		ColorButton::ColorButton()
		{
			_color = Color->Blue;
			_launchDialogOnClick = true;
		}

		void ColorButton::SetColorQuietly(System::Drawing::Color ^color)
		{
			_color = color;
			Invalidate();
		}

		Color ^ColorButton::Color::get()
		{
			return _color;
		}

		void ColorButton::Color::set(System::Drawing::Color ^value)
		{
			_color = value;
			Invalidate();
			OnColorChanged();
		}

		int ColorButton::BevelRadius::get()
		{
			return _bevelRadius;
		}

		void ColorButton::BevelRadius::set(int value)
		{
			_bevelRadius = value;
		}

		int ColorButton::RoundingRadius::get()
		{
			return _roundingRadius;
		}

		void ColorButton::RoundingRadius::set(int value)
		{
			_roundingRadius = value;
		}

		bool ColorButton::LaunchDialogOnClick::get()
		{
			return _launchDialogOnClick;
		}

		void ColorButton::LaunchDialogOnClick::set(bool value)
		{
			_launchDialogOnClick = value;
		}

		void ColorButton::OnColorChanged()
		{
			ColorChanged(this, gcnew EventArgs());
		}

		void ColorButton::OnDraw(Graphics ^g, Rectangle ^clipRectangle)
		{
			Brush ^b = gcnew SolidBrush(*_color);

			System::Drawing::Color ^pressedLight = _color;// ->Lighter(.2F);
			System::Drawing::Color ^pressed = _color;// ->Darker(.1F);

			System::Drawing::Color ^pressedDark = _color;// ->Darker(.4F);


			System::Drawing::Color ^light = _color;// ->Lighter(.3F);

			System::Drawing::Color ^dark = _color;// ->Darker(.3F);


			Rectangle ^bounds = gcnew Rectangle(0, 0, Width - 1, Height - 1);
			GraphicsPath ^gp = gcnew GraphicsPath();
			// Even when fully transparent, I would like to see a "glass like" reflective appearance
			LinearGradientBrush ^crystalBrush;
			System::Drawing::Color ^cLight = Color->FromArgb(80, Color->LightCyan);// .Lighter(.3F);
			System::Drawing::Color ^cDark = Color->FromArgb(80, Color->DarkCyan);// .Darker(.3F);
			if (_isDown == false)
			{

				crystalBrush = gcnew LinearGradientBrush(Point(0, 0), Point(bounds->Width, bounds->Height), *cLight, *cDark);
			}
			else
			{
				crystalBrush = gcnew LinearGradientBrush(Point(0, 0), Point(bounds->Width, bounds->Height), *cDark, *cLight);
			}

			LinearGradientBrush ^lgb;
			if (_isDown == false)
			{
				lgb = gcnew LinearGradientBrush(Point(0, 0), Point(bounds->Width, bounds->Height), *light, *dark);
			}
			else
			{
				lgb = gcnew LinearGradientBrush(Point(0, 0), Point(bounds->Width, bounds->Height), *pressedDark, *pressedLight);
			}

			int rad = Math::Min(Math::Min(_roundingRadius, Width / 2), Height / 2);
			//gp->AddRoundedRectangle(bounds, rad);
			gp->AddRectangle(*bounds);// , rad);

			g->FillPath(crystalBrush, gp);
			g->FillPath(lgb, gp);
			delete gp;
			if (Width < _bevelRadius * 2 || Height < _bevelRadius * 2)
			{



			}
			else
			{
				Rectangle ^inner = gcnew Rectangle(bounds->Left + _bevelRadius, bounds->Top + _bevelRadius, bounds->Width - _bevelRadius * 2, bounds->Height - _bevelRadius * 2);
				gp = gcnew GraphicsPath();
				int rRad = _roundingRadius - _bevelRadius;
				if (rRad < 0)
				{
					rRad = 0;
				}
		//		gp->AddRoundedRectangle(inner, rRad);
				gp->AddRectangle(*inner);// , rRad);

				System::Drawing::Color ^cPlain = Color->FromArgb(20, Color->Cyan);
				SolidBrush ^back = gcnew SolidBrush(BackColor);
				SolidBrush ^crystalFlat = gcnew SolidBrush(*cPlain);
				g->FillPath(back, gp);
				g->FillPath(crystalFlat, gp);
				delete back;
				delete crystalFlat;

				g->FillPath(b, gp);
				delete gp;
			}

			delete b;
		}

		void ColorButton::OnMouseDown(MouseEventArgs ^e)
		{
			if ((e->Button & System::Windows::Forms::MouseButtons::Left) == System::Windows::Forms::MouseButtons::Left)
			{
				_isDown = true;
			}
			Control::OnMouseDown(e);
			Invalidate();
		}

		void ColorButton::OnMouseUp(MouseEventArgs ^e)
		{
			if ((e->Button & System::Windows::Forms::MouseButtons::Left) == System::Windows::Forms::MouseButtons::Left)
			{
				_isDown = false;
			}
			Control::OnMouseUp(e);
			Invalidate();
		}

		void ColorButton::OnClick(EventArgs ^e)
		{
			if (_launchDialogOnClick)
			{
				ColorDialog ^cd = gcnew ColorDialog();
				cd->AnyColor = true;
				cd->CustomColors = gcnew array<int>{ToDialogColor(_color)};
				cd->Color = *_color;
				if (cd->ShowDialog() != DialogResult::OK)
				{
					return;
				}
				Color = cd->Color;
			}


			Control::OnClick(e);
		}

		int ColorButton::ToDialogColor(System::Drawing::Color ^color)
		{
			return (color->R + (color->G << 8) + (color->B << 16));
		}

		void ColorButton::OnPaintBackground(PaintEventArgs ^pevent)
		{
			//base.OnPaintBackground(pevent);
			//OnPaint(pevent);
		}

		void ColorButton::OnPaint(PaintEventArgs ^e)
		{
			Rectangle ^clip = e->ClipRectangle;
			if (clip->IsEmpty)
			{
				clip = ClientRectangle;
			}
			Bitmap ^bmp = gcnew Bitmap(clip->Width, clip->Height);
			Graphics ^g = Graphics::FromImage(bmp);
			g->SmoothingMode = SmoothingMode::AntiAlias;
			g->TextRenderingHint = System::Drawing::Text::TextRenderingHint::AntiAlias;
			g->Clear(BackColor);
			g->TranslateTransform(-clip->X, -clip->Y);
			OnDraw(g, clip);
			e->Graphics->DrawImage(bmp, *clip, Rectangle(0, 0, clip->Width, clip->Height), GraphicsUnit::Pixel);
			delete g;
		}
	}
}
