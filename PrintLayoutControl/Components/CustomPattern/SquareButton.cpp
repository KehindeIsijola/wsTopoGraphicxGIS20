#include "SquareButton.h"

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
namespace TopoGraphicxGIS
{
	namespace Components
	{

		SquareButton::SquareButton()
		{
			_colorUpDark = SystemColors::ControlDark;
			_colorUpLit = SystemColors::Control;
			_colorDownDark = SystemColors::ControlDark;
			_colorDownLit = SystemColors::ControlDark;
			_state = ButtonStates::Normal;
		}

		void SquareButton::Draw(Graphics ^g, Rectangle ^clipRectangle)
		{
			//Rectangle clip = Rectangle.Intersect(clipRectangle, Bounds.ToRectangle());
			//if (clip.IsEmpty) return;
			//g.TranslateTransform(Bounds.X, Bounds.Y);
			//clip.X -= (int)Bounds.X;
			//clip.Y -= (int)Bounds.Y;
			OnDraw(g, clipRectangle);
			//g.TranslateTransform(-Bounds.X, -Bounds.Y);
		}

		Color ^SquareButton::GetCurrentColor()
		{
			Color ^baseColor = Color::Empty;

			if (_state::IsPressed())
			{
				if (_state::IsLit())
				{
					baseColor = _colorDownLit;
				}
				else
				{
					baseColor = _colorDownDark;
				}
			}
			else
			{
				if (_state::IsLit())
				{
					baseColor = _colorUpLit;
				}
				else
				{
					baseColor = _colorUpDark;
				}
			}

			return baseColor;
		}

		bool SquareButton::UpdateLight(System::Drawing::Point ^mouseLocation)
		{
			PointF ^pt = gcnew PointF(safe_cast<float>(mouseLocation->X), safe_cast<float>(mouseLocation->Y));
			if (Bounds->Contains(pt))
			{
				if (_state::IsLit() == false)
				{
					_state = _state::Lit();
					return true;
				}
			}
			else
			{
				if (_state::IsLit())
				{
					_state = _state::Darkened();
					return true;
				}
			}
			return false;
		}

		bool SquareButton::UpdatePressed(System::Drawing::Point ^mouseLocation)
		{
			PointF ^pt = gcnew PointF(safe_cast<float>(mouseLocation->X), safe_cast<float>(mouseLocation->Y));
			if (Bounds->Contains(pt))
			{
				bool test = _state::IsPressed();
				_state = _state::InverseDepression();
				bool test2 = _state::IsPressed();
				return true;
			}
			return false;
		}

		RectangleF ^SquareButton::Bounds::get()
		{
			return _bounds;
		}

		void SquareButton::Bounds::set(RectangleF ^value)
		{
			_bounds = value;
		}

		Color ^SquareButton::ColorDownDark::get()
		{
			return _colorDownDark;
		}

		void SquareButton::ColorDownDark::set(Color ^value)
		{
			_colorDownDark = value;
		}

		Color ^SquareButton::ColorDownLit::get()
		{
			return _colorDownLit;
		}

		void SquareButton::ColorDownLit::set(Color ^value)
		{
			_colorDownLit = value;
		}

		Color ^SquareButton::ColorUpDark::get()
		{
			return _colorUpDark;
		}

		void SquareButton::ColorUpDark::set(Color ^value)
		{
			_colorUpDark = value;
		}

		Color ^SquareButton::ColorUpLit::get()
		{
			return _colorUpLit;
		}

		void SquareButton::ColorUpLit::set(Color ^value)
		{
			_colorUpLit = value;
		}

		ButtonStates SquareButton::State::get()
		{
			return _state;
		}

		void SquareButton::State::set(ButtonStates value)
		{
			_state = value;
		}

		bool SquareButton::IsDown::get()
		{
			return _state::IsPressed();
		}

		void SquareButton::IsDown::set(bool value)
		{
			if (value == true)
			{
				_state = _state::Pressed();
			}
			else
			{
				_state = _state::Raised();
			}
		}

		bool SquareButton::IsLit::get()
		{
			return _state::IsLit();
		}

		void SquareButton::IsLit::set(bool value)
		{
			if (value == true)
			{
				_state = _state::Lit();
			}
			else
			{
				_state = _state::Darkened();
			}
		}

		void SquareButton::OnDraw(Graphics ^g, Rectangle ^clipRectangle)
		{
			Color ^baseColor = GetCurrentColor();

			DrawFill(g, baseColor);

			// Draw the rounded outline.

		   // DrawBorders(g, baseColor);

		}

		void SquareButton::DrawFill(Graphics ^g, Color ^baseColor)
		{
			PointF ^topLeft = gcnew PointF(Bounds->X, Bounds->Y);
			PointF ^bottomRight = gcnew PointF(Bounds->Right, Bounds->Bottom);
			LinearGradientBrush ^br = nullptr;
			if (_state::IsPressed())
			{
				br = CreateGradientBrush(baseColor, bottomRight, topLeft);
			}
			else
			{
				br = CreateGradientBrush(baseColor, topLeft, bottomRight);
			}
			RectangleF ^inner = RectangleF::Inflate(Bounds, -1.0F, -1.0F);
			g->FillRectangle(br, inner);
			delete br;
		}

		void SquareButton::DrawBorders(Graphics ^g, Color ^baseColor)
		{
			Color ^light = baseColor->Lighter(.3F);
			Color ^dark = baseColor->Darker(.3F);
			Color ^topLeftColor = light;
			Color ^bottomRightColor = dark;
			if (_state::IsPressed())
			{
				topLeftColor = dark;
				bottomRightColor = light;
			}
			Pen ^topLeftPen = gcnew Pen(topLeftColor);
			Pen ^bottomRightPen = gcnew Pen(bottomRightColor);
			Pen ^middlePen = gcnew Pen(baseColor);
			float l = Bounds->Left;
			float r = Bounds->Right;
			float t = Bounds->Top;
			float b = Bounds->Bottom;

			// Straight line parts
			g->DrawLine(topLeftPen, l + 1.0F, t, r - 1.0F, t);
			g->DrawLine(bottomRightPen, l + 1.0F, b, r - 1.0F, b);
			g->DrawLine(topLeftPen, l, t + 1.0F, l, b - 1.0F);
			g->DrawLine(bottomRightPen, r, t + 1.0F, r, b - 1.0F);

			// "rounded" corner lines
			g->DrawLine(topLeftPen, l, t + 2.0F, l + 2.0F, t);
			g->DrawLine(middlePen, r - 2.0F, t, r, t + 2.0F);
			g->DrawLine(middlePen, l, b - 2.0F, l + 2.0F, b);
			g->DrawLine(bottomRightPen, r, b - 2.0F, r - 2.0F, b);

			delete topLeftPen;
			delete bottomRightPen;
			delete middlePen;

		}

		LinearGradientBrush ^SquareButton::CreateGradientBrush(Color ^color, PointF ^topLeft, PointF ^bottomRight)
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
	}
}
