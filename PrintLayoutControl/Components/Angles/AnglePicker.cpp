#include "AnglePicker.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::Linq;
using namespace System::Text;
using namespace System::Windows::Forms;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		AnglePicker::AnglePicker()
		{
			_knobVisible = true;
			_knobRadius = 5;
			_circleBorderStyle = BorderStyle->Fixed3D;
			_circleBorderColor = Color::LightGray;
			_circleFillColor = Color::LightGray;
			_pieFillColor = Color::SteelBlue;
			_knobColor = Color::Green;
			_textAlignment = ContentAlignment::BottomCenter;
			Width = 50;
			Height = 50;
			InitializeComponent();
		}

		void AnglePicker::InitializeComponent()
		{
			components = gcnew System::ComponentModel::Container();
		}

		int AnglePicker::Angle::get()
		{
			int a = _angle - _startAngle;
			if (_clockwise)
			{
				return -a;
			}
			return a;

		}

		void AnglePicker::Angle::set(int value)
		{
			_angle = value;
			if (_clockwise)
			{
				_angle = -_angle;
			}
			_angle += _startAngle;

			Invalidate();
		}

		BorderStyle ^AnglePicker::BorderStyle::get()
		{
			return _borderStyle;
		}

		void AnglePicker::BorderStyle::set(BorderStyle ^value)
		{
			_borderStyle = value;
		}

		bool AnglePicker::Clockwise::get()
		{
			return _clockwise;
		}

		void AnglePicker::Clockwise::set(bool value)
		{
			_clockwise = value;
		}

		Color ^AnglePicker::CircleFillColor::get()
		{
			return _circleFillColor;
		}

		void AnglePicker::CircleFillColor::set(Color ^value)
		{
			_circleFillColor = value;
			Invalidate();
		}

		Color ^AnglePicker::CircleBorderColor::get()
		{
			return _circleBorderColor;
		}

		void AnglePicker::CircleBorderColor::set(Color ^value)
		{
			_circleBorderColor = value;
			Invalidate();
		}

		BorderStyle ^AnglePicker::CircleBorderStyle::get()
		{
			return _circleBorderStyle;
		}

		void AnglePicker::CircleBorderStyle::set(BorderStyle ^value)
		{
			_circleBorderStyle = value;
		}

		Color ^AnglePicker::PieFillColor::get()
		{
			return _pieFillColor;
		}

		void AnglePicker::PieFillColor::set(Color ^value)
		{
			_pieFillColor = value;
			Invalidate();
		}

		ContentAlignment ^AnglePicker::TextAlignment::get()
		{
			return _textAlignment;
		}

		void AnglePicker::TextAlignment::set(ContentAlignment ^value)
		{
			_textAlignment = value;
			Invalidate();
		}

		Color ^AnglePicker::KnobColor::get()
		{
			return _knobColor;
		}

		void AnglePicker::KnobColor::set(Color ^value)
		{
			_knobColor = value;
			Invalidate();
		}

		bool AnglePicker::KnobVisible::get()
		{
			return _knobVisible;
		}

		void AnglePicker::KnobVisible::set(bool value)
		{
			_knobVisible = value;
			Invalidate();
		}

		int AnglePicker::Snap::get()
		{
			return _snap;
		}

		void AnglePicker::Snap::set(int value)
		{
			_snap = value;
		}

		int AnglePicker::StartAngle::get()
		{
			return _startAngle;
		}

		void AnglePicker::StartAngle::set(int value)
		{
			_startAngle = value;
		}

		void AnglePicker::OnAngleChanged()
		{
			AngleChanged(this, gcnew EventArgs());
		}

		void AnglePicker::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void AnglePicker::OnPaintBackground(PaintEventArgs ^pevent)
		{
			//base.OnPaintBackground(pevent);
		}

		void AnglePicker::DrawBorder(Graphics ^g, Rectangle ^r)
		{

			if (_borderStyle == BorderStyle->None)
			{
				return;
			}
			if (_borderStyle == BorderStyle->FixedSingle)
			{
				g->DrawRectangle(Pens::Black, gcnew Rectangle(0, 0, r->Width - 1, r->Height - 1));
			}
			Point ^tl = gcnew Point(0,0);
			Point ^tr = gcnew Point(r->Width - 1, 0);
			Point ^bl = gcnew Point(0, r->Height - 1);
			Point ^br = gcnew Point(r->Width - 1, r->Height - 1);
			if (BorderStyle == BorderStyle->Fixed3D)
			{
				g->DrawLine(Pens::White, bl, br);
				g->DrawLine(Pens::White, br, tr);
				g->DrawLine(Pens::Gray, tl, bl);
				g->DrawLine(Pens::Gray, tl, tr);
			}
		}

		void AnglePicker::OnPaint(PaintEventArgs ^pe)
		{
			Rectangle ^r = gcnew Rectangle(0, 0, Width, Height);
			r->Inflate(1, 1);

			Rectangle ^circle = gcnew Rectangle(_knobRadius, _knobRadius, Width - 2 * _knobRadius, Height - 2 * _knobRadius);

			Bitmap ^bmp = gcnew Bitmap(Width, Height);
			Graphics ^g = Graphics::FromImage(bmp);

			DrawBorder(g, r);

			g->SmoothingMode = System::Drawing::Drawing2D::SmoothingMode::AntiAlias;
			//string angleText = _angle.ToString() + ((char)176).ToString();
			//SizeF textSize = g.MeasureString(angleText, Font);
			//Rectangle textBox = new Rectangle(0, 0, Convert.ToInt32(textSize.Width) + 4, Convert.ToInt32(textSize.Height) + 4);

			// Erase background.  
			//Brush b = new SolidBrush(BackColor);

			// 9/23/09 LCW: try to make transparent

			g->Clear(BackColor);
			// g.Clear(Color.Transparent);


			// b.Dispose();

			//GetRectangles(ref circle, ref textBox);


			Brush ^b = gcnew SolidBrush(_circleFillColor);
			g->FillEllipse(b, circle);
			delete b;






			Pen ^p = Pens::Black;
			Point ^center = gcnew Point(circle->X + circle->Width / 2, circle->Y + circle->Height / 2);
			Point ^knob = gcnew Point();
			double a = _angle * Math::PI / 180;

			knob->X = Convert::ToInt32(center->X + safe_cast<double>(circle->Width) / 2 * Math::Cos(a));
			knob->Y = Convert::ToInt32(center->Y - safe_cast<double>(circle->Height) / 2 * Math::Sin(a));



			if (_angle != 0.0)
			{
				// not entirely sure why, but this compensation needs to exist to translate
				// elliptical angles into the correct pie angle.
				double dx = knob->X - center->X;
				double dy = -(knob->Y - center->Y);
				double angle = Math::Atan(dy / dx);
				if (dx < 0)
				{
					angle += Math::PI;
				}
				if (angle > Math::PI)
				{
					angle = angle - Math::PI * 2;
				}
				int fillAngle = Convert::ToInt32(angle * 180 / Math::PI);

				b = gcnew SolidBrush(_pieFillColor);
				if (_clockwise)
				{
					g->FillPie(b, circle, 360 - _startAngle, Angle);
				}
				else
				{
					g->FillPie(b, circle, safe_cast<float>(360 - _startAngle - fillAngle), safe_cast<float>(fillAngle));
				}

				delete b;
			}

			DrawCircleBorder(g, circle);

			g->DrawLine(p, center, knob);

			DrawKnob(g, knob);

			//b = new SolidBrush(ForeColor);
		   // g.DrawString(angleText, Font, b, (float)textBox.X, (float)textBox.Y);
		   // b.Dispose();


			delete g;
			pe->Graphics.DrawImageUnscaled(bmp, 0, 0);


			Control::OnPaint(pe);
		}

		void AnglePicker::GetRectangles(Rectangle ^%circle, Rectangle ^%textBox)
		{
			if (_textAlignment == ContentAlignment::BottomCenter || _textAlignment == ContentAlignment::BottomLeft || _textAlignment == ContentAlignment::BottomRight)
			{
				int h = Height - (textBox->Height + 4) - _knobRadius * 2; // leave room at the bottom for the text
				int x = Width / 2 - h / 2; // Center the circle on the control above the text.
				if (x < _knobRadius)
				{
					x = _knobRadius;
				}
				int y = _knobRadius;
				circle = gcnew Rectangle(x, y, h, h);
				textBox->Y = Height - textBox->Height - 2;
				if (_textAlignment == ContentAlignment::BottomCenter)
				{
					textBox->X = Width / 2 - textBox->Width / 2;
				}
				if (_textAlignment == ContentAlignment::BottomLeft)
				{
					textBox->X = 0;
				}
				if (_textAlignment == ContentAlignment::BottomRight)
				{
					textBox->X = Width - textBox->Width;
				}
			}
			if (_textAlignment == ContentAlignment::TopCenter || _textAlignment == ContentAlignment::TopLeft || _textAlignment == ContentAlignment::TopRight)
			{
				int h = Height - textBox->Height - _knobRadius * 2;
				int y = textBox->Height + _knobRadius + 2;
				int x = Width / 2 - h / 2;
				circle = gcnew Rectangle(x, y, h, h);
				textBox->Y = 2;
				if (_textAlignment == ContentAlignment::TopLeft)
				{
					textBox->X = 0;
				}
				if (_textAlignment == ContentAlignment::TopCenter)
				{
					textBox->X = Width / 2 - textBox->Width / 2;
				}
				if (_textAlignment == ContentAlignment::TopRight)
				{
					textBox->X = Width - textBox->Width;
				}
			}
			if (_textAlignment == ContentAlignment::MiddleLeft)
			{
				int w = Width - textBox->Width - _knobRadius * 2;
				int x = textBox->Width;
				int y = Height / 2 - w / 2;
				circle = gcnew Rectangle(x, y, w, w);
				textBox->Y = Height / 2 - textBox->Height / 2;
				textBox->X = 2;
			}
			if (_textAlignment == ContentAlignment::MiddleRight)
			{
				int w = Width - textBox->Width - _knobRadius * 2;
				int y = Height / 2 - w / 2;
				if (y < _knobRadius)
				{
					y = _knobRadius;
				}
				int x = _knobRadius;
				circle = gcnew Rectangle(x, y, w, w);
				textBox->Y = Height / 2 - textBox->Height / 2;
				textBox->X = Width - textBox->Width + 2;
			}
			if (_textAlignment == ContentAlignment::MiddleCenter)
			{
				int diameter, x, y;
				if (Width < Height)
				{
					diameter = Width;
					y = Height / 2 - diameter / 2;
				}
				else
				{
					diameter = Height;
					x = Width / 2 - diameter / 2;
				}
				textBox->Y = Height / 2 - textBox->Height / 2;
				textBox->X = Width / 2 - textBox->Width / 2;
			}
		}

		void AnglePicker::DrawCircleBorder(Graphics ^g, Rectangle ^circle)
		{
			Pen ^p;
			if (_circleBorderStyle == BorderStyle->None)
			{
				return;
			}
			if (_circleBorderStyle == BorderStyle->FixedSingle)
			{
				p = gcnew Pen(_circleBorderColor);
				g->DrawEllipse(p, circle);
				delete p;
				return;
			}

			Brush ^b = gcnew System::Drawing::Drawing2D::LinearGradientBrush(circle, Darken(_circleBorderColor, 150), Lighten(_circleBorderColor, 150), 45.0f);
			p = gcnew Pen(b);
			g->DrawEllipse(p, circle);
			delete p;


		}

		void AnglePicker::DrawKnob(Graphics ^g, Point ^location)
		{
			if (_knobVisible == false)
			{
				return;
			}
			Color ^light = Lighten(_knobColor, 50);
			Color ^dark = Darken(_knobColor, 50);
			Rectangle ^r = gcnew Rectangle(location->X - _knobRadius, location->Y - _knobRadius, _knobRadius * 2, _knobRadius * 2);
			Brush ^b = gcnew System::Drawing::Drawing2D::LinearGradientBrush(r, light, dark, 315.0f);
			g->FillEllipse(b, r);
			delete b;
		}

		Color ^AnglePicker::Lighten(Color ^color, int shift)
		{
			int r, g, b;
			r = color->R + shift;
			if (r > 255)
			{
				r = 255;
			}
			g = color->G + shift;
			if (g > 255)
			{
				g = 255;
			}
			b = color->B + shift;
			if (b > 255)
			{
				b = 255;
			}
			return Color::FromArgb(color->A, r, g, b);
		}

		Color ^AnglePicker::Darken(Color ^color, int shift)
		{
			int r, g, b;
			r = color->R - shift;
			if (r < 0)
			{
				r = 0;
			}
			g = color->G - shift;
			if (g < 0)
			{
				g = 0;
			}
			b = color->B - shift;
			if (b < 0)
			{
				b = 0;
			}
			return Color::FromArgb(color->A, r, g, b);
		}

		void AnglePicker::OnMouseMove(MouseEventArgs ^e)
		{
			if (e->Button == MouseButtons->Left && _cancelRotation == false)
			{
				double dx = Convert::ToDouble(e->X - Width / 2) / Width;
				double dy = Convert::ToDouble(Height / 2 - e->Y) / Height;
				if (dx == 0 && dy == 0)
				{
					return;
				}
				double angle = Math::Atan(dy / dx);
				if (dx < 0)
				{
					angle += Math::PI;
				}
				if (angle > Math::PI)
				{
					angle = angle - Math::PI * 2;
				}
				_angle = Convert::ToInt32(angle * 180 / Math::PI);






				if (_snap > 0)
				{
					if (_angle < -180 + _snap)
					{
						_angle = -180;
					}
					if (_angle > -135 - _snap && _angle < -135 + _snap)
					{
						_angle = -135;
					}
					if (_angle > -90 - _snap && _angle < -90 + _snap)
					{
						_angle = -90;
					}
					if (_angle > -45 - _snap && _angle < -45 + _snap)
					{
						_angle = -45;
					}
					if (_angle > 0 - _snap && _angle < 0 + _snap)
					{
						_angle = 0;
					}
					if (_angle > 45 - _snap && _angle < 45 + _snap)
					{
						_angle = 45;
					}
					if (_angle > 90 - _snap && _angle < 90 + _snap)
					{
						_angle = 90;
					}
					if (_angle > 135 - _snap && _angle < 135 + _snap)
					{
						_angle = 135;
					}
					if (_angle > 180 - _snap)
					{
						_angle = 180;
					}
				}



				Invalidate();
				OnAngleChanged();
			}
			Control::OnMouseMove(e);
		}

		void AnglePicker::OnMouseUp(MouseEventArgs ^e)
		{

			_cancelRotation = false;
			if (e->Button == MouseButtons->Left)
			{
				OnAngleChosen();
			}
			Control::OnMouseUp(e);

		}

		void AnglePicker::OnAngleChosen()
		{
			AngleChosen(this, gcnew EventArgs());
		}

		void AnglePicker::OnResize(EventArgs ^e)
		{
			Invalidate();
			Control::OnResize(e);
		}
	}
}
