#include "ColorLever.h"

using namespace System;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Drawing;
using namespace System::Windows::Forms;
using namespace System::ComponentModel;
using namespace TopoGraphicxGIS::Forms;
using namespace System::Drawing::Design;
using namespace System::Drawing::Drawing2D;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		ColorLever::ColorLever()
		{
			_color = Global::RandomLightColor(1.0F);
			_borderWidth = 5;
			_knobRadius = 7;
			_barLength = 5;
			_barWidth = 5;
			_knobColor = Color->SteelBlue;
			_ttHelp = gcnew ToolTip();
			_ttHelp->SetToolTip(this, "Click to change the color, or rotate the lever to control opacity.");
		}

		double ColorLever::Angle::get()
		{
			return _angle;
		}

		void ColorLever::Angle::set(double value)
		{
			_angle = value;
		}

		int ColorLever::BarLength::get()
		{
			return _barLength;
		}

		void ColorLever::BarLength::set(int value)
		{
			_barLength = value;
		}

		int ColorLever::BarWidth::get()
		{
			return _barWidth;
		}

		void ColorLever::BarWidth::set(int value)
		{
			_barWidth = value;
		}

		int ColorLever::BorderWidth::get()
		{
			return _borderWidth;
		}

		void ColorLever::BorderWidth::set(int value)
		{
			_borderWidth = value;
		}

		Color ^ColorLever::Color::get()
		{
			return _color;
		}

		void ColorLever::Color::set(Color ^value)
		{
			_color = value;
		}

		int ColorLever::KnobRadius::get()
		{
			return _knobRadius;
		}

		void ColorLever::KnobRadius::set(int value)
		{
			_knobRadius = value;
		}

		Color ^ColorLever::KnobColor::get()
		{
			return _knobColor;
		}

		void ColorLever::KnobColor::set(Color ^value)
		{
			_knobColor = value;
		}

		bool ColorLever::Flip::get()
		{
			return _flip;
		}

		void ColorLever::Flip::set(bool value)
		{
			_flip = value;
		}

		float ColorLever::Opacity::get()
		{
			return _color->GetOpacity();
		}

		void ColorLever::Opacity::set(float value)
		{
			_color = _color->ToTransparent(value);
			Invalidate();
		}

		void ColorLever::OnPaintBackground(PaintEventArgs ^pevent)
		{
			//base.OnPaintBackground(pevent);
		}

		void ColorLever::OnPaint(PaintEventArgs ^e)
		{
			Rectangle ^clip = e->ClipRectangle;
			if (clip->IsEmpty)
			{
				clip = ClientRectangle;
			}
			Bitmap ^bmp = gcnew Bitmap(clip->Width, clip->Height);
			Graphics ^g = Graphics::FromImage(bmp);
			g->TranslateTransform(-clip->X, -clip->Y);
			g->Clip = gcnew Region(clip);
			g->Clear(BackColor);

			g->SmoothingMode = SmoothingMode::AntiAlias;
			OnDraw(g, clip);
			delete g;
			e->Graphics.DrawImage(bmp, clip, gcnew Rectangle(0, 0, clip->Width, clip->Height), GraphicsUnit::Pixel);

		}

		void ColorLever::OnDraw(Graphics ^g, Rectangle ^clipRectangle)
		{
			Matrix ^old = g->Transform;
			Matrix ^flipRot = g->Transform;


			Transform(flipRot);

			g->Transform = flipRot;
			DrawColorSemicircle(g);
			DrawKnob(g);
			DrawLever(g, clipRectangle);
			DrawHand(g);
			g->Transform = old;

		}

		void ColorLever::Transform(Matrix ^flipRot)
		{
			flipRot->Translate(Width / 2.0F, Height / 2.0F);
			if (_flip)
			{
				flipRot->Scale(-1.0F, 1.0F);
			}
			flipRot->Rotate(-safe_cast<float>(_angle));
			double ang = _angle * Math::PI / 180;
			float scale = safe_cast<float>(1 / (1 + (Math::Sqrt(2) - 1) * Math::Abs(Math::Sin(ang))));
			flipRot->Scale(scale, scale); // A rotated square would go outside the bounds of the control, so resize.
			flipRot->Translate(-Width / 2.0F, -Height / 2.0F);

		}

		void ColorLever::DrawHand(Graphics ^g)
		{
			if (_isDragging == false)
			{
				return;
			}
			Rectangle ^r = GetKnobBounds();
			Icon ^ico = Images::Pan;
			g->DrawIcon(Images::Pan, r->X + r->Width / 2 - ico->Width / 2, r->Y + r->Height / 2 - ico->Height / 2);
		}

		void ColorLever::DrawColorSemicircle(Graphics ^g)
		{
			Rectangle ^bounds = GetSemicircleBounds();
			if (bounds->Width <= 0 || bounds->Height <= 0)
			{
				return;
			}

			GraphicsPath ^gp = gcnew GraphicsPath();

			gp->AddPie(gcnew Rectangle(-bounds->Width, bounds->Y, bounds->Width * 2, bounds->Height), -90, 180);
			Rectangle ^roundBounds = gcnew Rectangle(bounds->X, bounds->Y, bounds->Width, bounds->Height);
			LinearGradientBrush ^lgb = gcnew LinearGradientBrush(roundBounds, BackColor::Lighter(.5F), BackColor::Darker(.5F), LinearGradientMode::ForwardDiagonal);
			g->FillPath(lgb, gp);
			delete lgb;
			delete gp;

			gp = gcnew GraphicsPath();

			Rectangle ^innerRound = GetInnerSemicircleBounds();
			if (innerRound->Width <= 0 || innerRound->Height <= 0)
			{
				return;
			}
			gp->AddPie(gcnew Rectangle(innerRound->X - innerRound->Width, innerRound->Y, innerRound->Width * 2, innerRound->Height), -90, 180);
			PointF ^center = gcnew PointF(innerRound->X + innerRound->Width / 2, innerRound->Y + innerRound->Height / 2);
			float x = center->X - innerRound->Width;
			float y = center->Y - innerRound->Height;
			float w = innerRound->Width * 2;
			float h = innerRound->Height * 2;
			RectangleF ^circum = gcnew RectangleF(x, y, w, h);

			GraphicsPath ^coloring = gcnew GraphicsPath();
			coloring->AddEllipse(circum);
			PathGradientBrush ^pgb = gcnew PathGradientBrush(coloring);
			pgb->CenterColor = _color->Lighter(.2F);
			pgb->SurroundColors = gcnew array<Object^> {_color->Darker(.2F)};
			pgb->CenterPoint = gcnew PointF(innerRound->X + 3, innerRound->Y + innerRound->Height / 3);
			g->FillPath(pgb, gp);
			delete lgb;
			delete gp;

		}

		Rectangle ^ColorLever::GetSemicircleBounds()
		{
			int l = _barLength + _knobRadius * 2;
			Rectangle ^result = gcnew Rectangle(0, l, Width - l, Height - 2 * l);
			return result;
		}

		Rectangle ^ColorLever::GetInnerSemicircleBounds()
		{
			Rectangle ^result = GetSemicircleBounds();
			result->X += _borderWidth;
			result->Width -= _borderWidth * 2;
			result->Y += _borderWidth;
			result->Height -= _borderWidth * 2;


			return result;
		}

		Rectangle ^ColorLever::GetKnobBounds()
		{
			Rectangle ^result = gcnew Rectangle();
			result->Width = _knobRadius * 2;
			result->Height = _knobRadius * 2;
			double scale = Height - _knobRadius * 2 - 1;
			result->Y = Convert::ToInt32((1 - _color->GetOpacity()) * scale);
			double angle = GetKnobAngle();
			scale = Width - _knobRadius * 2 - 1;
			result->X = Convert::ToInt32(scale * Math::Sin(angle));
			return result;
		}

		double ColorLever::GetKnobAngle()
		{
			return Math::Acos(safe_cast<double>(_color->GetOpacity()) * 2 - 1);
		}

		void ColorLever::DrawKnob(Graphics ^g)
		{
			Rectangle ^bounds = GetKnobBounds();
			LinearGradientBrush ^lgb = gcnew LinearGradientBrush(bounds, _knobColor->Lighter(.3F), _knobColor->Darker(.3F), LinearGradientMode::ForwardDiagonal);
			g->FillEllipse(lgb, bounds);
			delete lgb;
		}

		void ColorLever::DrawLever(Graphics ^g, Rectangle ^clipRectangle)
		{
			Point ^start = gcnew Point(_knobRadius, Height / 2);
			Rectangle ^knob = GetKnobBounds();
			PointF ^center = gcnew PointF(knob->X + _knobRadius, knob->Y + _knobRadius);
			double dx = center->X - start->X;
			double dy = center->Y - start->Y;
			double len = Math::Sqrt(dx * dx + dy * dy);
			double sx = dx / len;
			double sy = dy / len;
			PointF ^kJoint = gcnew PointF(safe_cast<float>(center->X - sx * _knobRadius), safe_cast<float>(center->Y - sy * _knobRadius));
			PointF ^sJoint = gcnew PointF(safe_cast<float>(center->X - sx * (_knobRadius + _barLength)), safe_cast<float>(center->Y - sy * (_barLength + _knobRadius)));
			Pen ^back = gcnew Pen(BackColor::Darker(.2F), _barWidth);
			back->EndCap = LineCap::Round;
			back->StartCap = LineCap::Round;
			Pen ^front = gcnew Pen(BackColor, safe_cast<float>(_barWidth) / 2);
			front->EndCap = LineCap::Round;
			front->StartCap = LineCap::Round;
			g->DrawLine(back, sJoint, kJoint);
			g->DrawLine(front, sJoint, kJoint);
			delete back;
			delete front;


		}

		Point ^ColorLever::ClientToStandard(Point ^location)
		{
			Point ^result = location;
			Matrix ^flipRot = gcnew Matrix();
			Transform(flipRot);
			flipRot->Invert();
			array<Point^> ^transformed = gcnew array<Point^> {result};
			flipRot->TransformPoints(transformed);
			return transformed[0];
		}

		Point ^ColorLever::StandardToClient(Point ^location)
		{
			Point ^result = location;
			Matrix ^flipRot = gcnew Matrix();
			Transform(flipRot);
			array<Point^> ^transformed = gcnew array<Point^> {result};
			flipRot->TransformPoints(transformed);
			return transformed[0];
		}

		void ColorLever::OnMouseDown(MouseEventArgs ^e)
		{
			if (e->Button == MouseButtons->Left)
			{
				// turn the mouse coordinates into a standardized orientation where the control looks like the letter D
				Point ^loc = ClientToStandard(e->Location);
				Rectangle ^knob = GetKnobBounds();
				if (knob->Contains(loc))
				{
					_isDragging = true;
					Cursor->Hide();
				}
			}

			Control::OnMouseDown(e);

		}

		void ColorLever::OnMouseMove(MouseEventArgs ^e)
		{
			if (_isDragging)
			{
				// turn the mouse coordinates into a standardized orientation where the control looks like the letter D
				Point ^loc = ClientToStandard(e->Location);
				Point ^center = gcnew Point(_knobRadius, Height / 2);
				double dx = loc->X - center->X;
				double dy = (loc->Y - center->Y);
				if (dx == 0 && dy == 0)
				{
					return;
				}
				double h;
				if (dx > 0)
				{
					h = (1 - (dy / Math::Sqrt((dx * dx + dy * dy)))) / 2;
				}
				else
				{
					if (dy > 0)
					{
						h = 0;
					}
					else
					{
						h = 1;
					}
				}

				Opacity = safe_cast<float>(h);

				Rectangle ^knob = GetKnobBounds();
				if (knob->Contains(loc) == false)
				{
					// nudge the hidden mouse so that it at least stays in the balpark of the knob.
					center = gcnew Point(knob->X + knob->Width / 2, knob->Y + knob->Height / 2);
					dx = loc->X - center->X;
					dy = loc->Y - center->Y;
					double len = Math::Sqrt(dx * dx + dy * dy);
					double rx = dx / len;
					double ry = dy / len;
					Point ^c = gcnew Point(Convert::ToInt32(center->X + rx), Convert::ToInt32(center->Y + ry));
					Point ^client = StandardToClient(c);
					Point ^screen = PointToScreen(client);
					Cursor->Position = screen;
				}

				OnOpacityChanging();
				OnColorChanging();
				Invalidate();


			}
			Control::OnMouseMove(e);
		}

		void ColorLever::OnMouseUp(MouseEventArgs ^e)
		{
			if (e->Button == MouseButtons->Left)
			{
				if (_isDragging)
				{
					_isDragging = false;
					Rectangle ^knob = GetKnobBounds();
					Point ^center = gcnew Point(knob->X + knob->Width / 2, knob->Y + knob->Height / 2);
					Point ^client = StandardToClient(center);
					Point ^screen = PointToScreen(client);
					Cursor->Position = screen;
					Cursor::Show();
					OnColorChanging();
					OnColorChanged();
				}
				else
				{
					ColorDialog ^cdlg = gcnew ColorDialog();
					if (cdlg->ShowDialog() == DialogResult::OK)
					{
						_color = cdlg->Color;
						OnColorChanging();
						OnColorChanged();
					}
				}
				Invalidate();

			}

			Control::OnMouseUp(e);
		}

		void ColorLever::OnColorChanged()
		{
			ColorChanged(this, gcnew EventArgs());
		}

		void ColorLever::OnColorChanging()
		{
			ColorChanging(this, gcnew EventArgs());
		}

		void ColorLever::OnOpacityChanging()
		{
			OpacityChanging(this, gcnew EventArgs());
		}
	}
}
