#include "RampSlider.h"
#include "ColorControls/ColorButton.h"

using namespace System;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Drawing;
using namespace System::ComponentModel;
using namespace System::Windows::Forms;
using namespace System::Drawing::Drawing2D;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		RampSlider::RampSlider()
		{
			_showMaximum = true;
			_showMinimum = true;
			_showValue = true;
			_minColor = Color::FromArgb(0, Color::Green);
			_maxColor = Color::Green;
			_sliderColor = Color::Blue;
			_rampRadius = 10;
			_sliderRadius = 4;
			_rampTextColor = Color::Black;
			_rampTextFont = Control::Font;
			_rampTextPosition = ContentAlignment::MiddleCenter;
			_tickColor = Color::DarkGray;
			_value = 1;
			_max = 1;
			_tickSpacing = 5;
			_numberFormat = "#.00";
		}

		TopoGraphicxGIS::Components::ColorButton ^RampSlider::ColorButton::get()
		{
			return _colorButton;
		}

		void RampSlider::ColorButton::set(TopoGraphicxGIS::Components::ColorButton ^value)
		{
			if (_colorButton != nullptr)
			{
				_colorButton->ColorChanged -= gcnew System::EventHandler(this, &RampSlider::ColorButtonColorChanged);
			}
			_colorButton = value;
			if (_colorButton != nullptr)
			{
				_colorButton->ColorChanged += gcnew System::EventHandler(this, &RampSlider::ColorButtonColorChanged);
			}

		}

		void RampSlider::ColorButtonColorChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignore)
			{
				return; // prevent infinite loop
			}
			_ignore = true;
			Color ^c = _colorButton->Color;
			double d = c->GetOpacity() - Value;
			_maxColor = c->ToOpaque();
			_minColor = c->ToTransparent(0);
			_colorButton->Color = c->ToTransparent(safe_cast<float>(Value));
			Invalidate();
			_ignore = false;


		}

		bool RampSlider::FlipRamp::get()
		{
			return _flipRamp;
		}

		void RampSlider::FlipRamp::set(bool value)
		{
			_flipRamp = value;
			PerformLayout();
		}

		bool RampSlider::InvertRamp::get()
		{
			return _invertRamp;
		}

		void RampSlider::InvertRamp::set(bool value)
		{
			_invertRamp = value;
		}

		bool RampSlider::FlipText::get()
		{
			return _flipText;
		}

		void RampSlider::FlipText::set(bool value)
		{
			_flipText = value;
		}

		double RampSlider::Maximum::get()
		{
			return _max;
		}

		void RampSlider::Maximum::set(double value)
		{
			_max = value;
			if (_min > _max)
			{
				_min = _max;
			}
			if (_value > _max)
			{
				_value = _max;
			}
			PerformLayout(); // invalidates only if SuspendLayout is not active
		}

		Color ^RampSlider::MaximumColor::get()
		{
			return _maxColor;
		}

		void RampSlider::MaximumColor::set(Color ^value)
		{
			_maxColor = value;
			PerformLayout(); // invalidates only if SuspendLayout is not active
			Refresh();
		}

		double RampSlider::Minimum::get()
		{
			return _min;
		}

		void RampSlider::Minimum::set(double value)
		{
			_min = value;
			if (_min > _max)
			{
				_max = value;
			}
			if (_max > _value)
			{
				_value = value;
			}
			PerformLayout(); // invalidates only if SuspendLayout is not active
		}

		Color ^RampSlider::MinimumColor::get()
		{
			return _minColor;
		}

		void RampSlider::MinimumColor::set(Color ^value)
		{
			_minColor = value;
			PerformLayout(); // invalidates only if SuspendLayout is not active
		}

		String ^RampSlider::NumberFormat::get()
		{
			return _numberFormat;
		}

		void RampSlider::NumberFormat::set(String ^value)
		{
			_numberFormat = value;
			PerformLayout();
		}

		Orientation ^RampSlider::Orientation::get()
		{
			return _orientation;
		}

		void RampSlider::Orientation::set(Orientation ^value)
		{
			_orientation = value;
			PerformLayout();
		}

		float RampSlider::RampRadius::get()
		{
			return _rampRadius;
		}

		void RampSlider::RampRadius::set(float value)
		{
			_rampRadius = value;
		}

		String ^RampSlider::RampText::get()
		{
			return _rampText;
		}

		void RampSlider::RampText::set(String ^value)
		{
			_rampText = value;
		}

		bool RampSlider::RampTextBehindRamp::get()
		{
			return _rampTextBehindRamp;
		}

		void RampSlider::RampTextBehindRamp::set(bool value)
		{
			_rampTextBehindRamp = value;
		}

		Font ^RampSlider::RampTextFont::get()
		{
			return _rampTextFont;
		}

		void RampSlider::RampTextFont::set(Font ^value)
		{
			_rampTextFont = value;
		}

		Color ^RampSlider::RampTextColor::get()
		{
			return _rampTextColor;
		}

		void RampSlider::RampTextColor::set(Color ^value)
		{
			_rampTextColor = value;
		}

		ContentAlignment ^RampSlider::RampTextAlignment::get()
		{
			return _rampTextPosition;
		}

		void RampSlider::RampTextAlignment::set(ContentAlignment ^value)
		{
			_rampTextPosition = value;
		}

		bool RampSlider::ShowMaximum::get()
		{
			return _showMaximum;
		}

		void RampSlider::ShowMaximum::set(bool value)
		{
			_showMaximum = value;
			PerformLayout();
		}

		bool RampSlider::ShowMinimum::get()
		{
			return _showMinimum;
		}

		void RampSlider::ShowMinimum::set(bool value)
		{
			_showMinimum = value;
			PerformLayout();
		}

		bool RampSlider::ShowValue::get()
		{
			return _showValue;
		}

		void RampSlider::ShowValue::set(bool value)
		{
			_showValue = value;
			PerformLayout();
		}

		bool RampSlider::ShowTicks::get()
		{
			return _showTicks;
		}

		void RampSlider::ShowTicks::set(bool value)
		{
			_showTicks = value;
			PerformLayout(); // invalidates only if SuspendLayout is not active
		}

		Color ^RampSlider::SliderColor::get()
		{
			return _sliderColor;
		}

		void RampSlider::SliderColor::set(Color ^value)
		{
			_sliderColor = value;
			PerformLayout(); // invalidates only if SuspendLayout is not active
		}

		float RampSlider::SliderRadius::get()
		{
			return _sliderRadius;
		}

		void RampSlider::SliderRadius::set(float value)
		{
			_sliderRadius = value;
		}

		Color ^RampSlider::TickColor::get()
		{
			return _tickColor;
		}

		void RampSlider::TickColor::set(Color ^value)
		{
			_tickColor = value;
			PerformLayout(); // invalidates only if SuspendLayout is not active
		}

		float RampSlider::TickSpacing::get()
		{
			return _tickSpacing;
		}

		void RampSlider::TickSpacing::set(float value)
		{
			_tickSpacing = value;
		}

		double RampSlider::Value::get()
		{
			return _value;
		}

		void RampSlider::Value::set(double value)
		{
			_value = value;
			PerformLayout(); // invalidates only if SuspendLayout is not active
			Refresh();
		}

		void RampSlider::OnDraw(Graphics ^g, Rectangle ^clipRectangle)
		{
			_rampRectangle = RampBounds(g);
			if (_rampTextBehindRamp)
			{
				OnDrawRampText(g, clipRectangle);
			}
			OnDrawRamp(g, clipRectangle);
			if (_rampTextBehindRamp == false)
			{
				OnDrawRampText(g, clipRectangle);
			}
			OnDrawText(g, clipRectangle);
			OnDrawTicks(g, clipRectangle);
			OnDrawSlider(g, clipRectangle);

		}

		void RampSlider::OnDrawTicks(Graphics ^g, Rectangle ^clipRectangle)
		{
			if (_showTicks == false)
			{
				return;
			}
			SizeF ^minSize = g->MeasureString(_min.ToString(), Font);
			SizeF ^maxSize = g->MeasureString(_max.ToString(), Font);
			Rectangle ^bounds;
			bool invert;
			if (_showMaximum || _showMinimum || _showValue)
			{
				bounds = TextBounds(g);
				invert = _flipText;
			}
			else
			{
				bounds = RampBounds(g);
				bounds->Height -= 1;
				bounds->Width -= 1;
				invert = !_flipText;
			}
			Pen ^p = gcnew Pen(_tickColor);

			if (_orientation == Orientation->Horizontal)
			{
				float left = bounds->X + minSize->Width;
				float y1 = bounds->Y;
				float y2 = bounds->Y + 4;
				if (invert)
				{
					y1 = bounds->Bottom;
					y2 = bounds->Bottom - 4;
				}
				float span = bounds->Width - minSize->Width - maxSize->Width;
				if (span > 0)
				{
					int count = safe_cast<int>(span / _tickSpacing);
					for (int i = 0; i < count; i++)
					{
						float x = left + i * _tickSpacing;
						g->DrawLine(p, gcnew PointF(x, y1), gcnew PointF(x, y2));
					}
				}
			}
			else
			{
				float top = bounds->Y + maxSize->Height;
				float x1 = bounds->X;
				float x2 = bounds->X + 4;
				if (invert)
				{
					x1 = bounds->Right;
					x2 = bounds->Right - 4;
				}

				float span = bounds->Height - minSize->Height - maxSize->Height;
				if (span > 0)
				{
					int count = safe_cast<int>(span / _tickSpacing);
					for (int i = 0; i < count; i++)
					{
						float y = top + i * _tickSpacing;
						g->DrawLine(p, gcnew PointF(x1, y), gcnew PointF(x2, y));
					}
				}
			}
		}

		void RampSlider::OnDrawRampText(Graphics ^g, Rectangle ^clipRectangle)
		{
			if (_orientation == Orientation->Horizontal)
			{
				RectangleF ^bounds = gcnew RectangleF(_rampRectangle->X, _rampRectangle->Y, _rampRectangle->Width, _rampRectangle->Height);
				DrawRampTextHorizontal(g, clipRectangle, bounds);
			}
			else
			{
				DrawRampTextVertical(g, clipRectangle);
			}
		}

		void RampSlider::OnDrawRamp(Graphics ^g, Rectangle ^clipRectangle)
		{
			RectangleF ^bounds = gcnew RectangleF(_rampRectangle->X, _rampRectangle->Y, _rampRectangle->Width, _rampRectangle->Height);
			if (_orientation == Orientation->Horizontal)
			{
				DrawRampHorizontal(g, clipRectangle, bounds);
			}
			else
			{
				DrawRampVertical(g, clipRectangle);
			}
		}

		void RampSlider::OnDrawSlider(Graphics ^g, Rectangle ^clipRectangle)
		{
			Color ^light = _sliderColor->Lighter(.3F);
			Color ^dark = _sliderColor->Darker(.3F);
			Point ^tl = gcnew Point();
			Point ^br = gcnew Point();
			double val = (Value - Minimum) / (Maximum - Minimum);
			int x, y, w, h;

			if (_orientation == Orientation->Horizontal)
			{
				w = 10;
				int span = Width - w - 1;
				float vSpan = _rampRectangle->Height - _rampRadius * 2;
				y = _rampRectangle->Top;
				if (_flipRamp)
				{
					x = safe_cast<int>(span * (1 - val));
				   // h = (int)(_rampRadius * 2 + vSpan * (1 - val));
				}
				else
				{
					x = safe_cast<int>(val * span);

				}
				h = safe_cast<int>(_rampRadius * 2 + vSpan * val);
				if (h < 10)
				{
					h = 10;
				}
				if (_invertRamp == false)
				{
					y = _rampRectangle->Bottom - h;
				}
			}
			else
			{
				h = 10;
				int span = Height - h - 1;
				x = _rampRectangle->Left;
				float hSpan = _rampRectangle->Width - _rampRadius * 2;
				if (_flipRamp)
				{
					y = safe_cast<int>(span * val);
					//w = (int)(_rampRadius * 2 + hSpan * (1 - val));
				}
				else
				{
					y = safe_cast<int>(span * (1 - val));

				}
				w = safe_cast<int>(_rampRadius * 2 + hSpan * val);
				if (w < 10)
				{
					w = 10;
				}
				if (_invertRamp == false)
				{
					x = _rampRectangle->Right - w;
				}
			}
			if (x > _rampRectangle->Width)
			{
				x = _rampRectangle->Width;
			}
			if (x < 0)
			{
				x = 0;
			}
			if (y > _rampRectangle->Height)
			{
				y = _rampRectangle->Height;
			}
			if (y < 0)
			{
				y = 0;
			}
			tl->X = x;
			tl->Y = y;
			br->X = x + w;
			br->Y = y + h;
			try
			{
				LinearGradientBrush ^lgb = gcnew LinearGradientBrush(tl, br, light, dark);
				Rectangle ^bounds = gcnew Rectangle(x, y, w, h);
				_sliderRectangle = bounds;
				GraphicsPath ^gp = gcnew GraphicsPath();
				gp->AddRoundedRectangle(bounds, safe_cast<int>(Math::Round(_sliderRadius)));
				g->FillPath(lgb, gp);
				g->DrawPath(Pens::Gray, gp);
				delete gp;
				GraphicsPath ^bottomRight = gcnew GraphicsPath();
				bottomRight->AddRoundedRectangleBottomRight(bounds, safe_cast<int>(Math::Round(_sliderRadius)));
				g->DrawPath(Pens::DarkGray, bottomRight);
				delete bottomRight;
				delete lgb;
			}
			catch (Exception ^ex)
			{
				System::Diagnostics::Debug::WriteLine(ex->ToString());
			}
		}

		void RampSlider::OnDrawText(Graphics ^g, Rectangle ^clipRectangle)
		{
			_textRectangle = TextBounds(g);
			SizeF ^labelSize = LabelSize(g);
			SizeF ^minSize = g->MeasureString(Minimum.ToString(), Font);
			SizeF ^maxSize = g->MeasureString(Maximum.ToString(), Font);
			Brush ^fontBrush = gcnew SolidBrush(ForeColor);
			PointF ^centerTL = gcnew PointF((Width - labelSize->Width) / 2, (Height - labelSize->Height) / 2);
			if (_orientation == Orientation->Vertical)
			{
				//if (Height < labelSize.Height) return;
				if (_showValue)
				{
					g->DrawString(Value.ToString(_numberFormat), Font, fontBrush, gcnew PointF(_textRectangle->X, centerTL->Y));
				}
				//if (Height < labelSize.Height * 3) return;
				if (_flipRamp)
				{
					if (_showMinimum)
					{
						g->DrawString(Minimum.ToString(_numberFormat), Font, fontBrush, gcnew PointF(_textRectangle->X, _textRectangle->Top));
					}
					if (_showMaximum)
					{
						g->DrawString(Maximum.ToString(_numberFormat), Font, fontBrush, gcnew PointF(_textRectangle->X, _textRectangle->Bottom - labelSize->Height));
					}
				}
				else
				{
					if (_showMaximum)
					{
						g->DrawString(Maximum.ToString(_numberFormat), Font, fontBrush, gcnew PointF(_textRectangle->X, _textRectangle->Top));
					}
					if (_showMinimum)
					{
						g->DrawString(Minimum.ToString(_numberFormat), Font, fontBrush, gcnew PointF(_textRectangle->X, _textRectangle->Bottom - labelSize->Height));
					}
				}
			}
			else
			{
				//if (Width < labelSize.Width) return;
				if (_showValue)
				{
					g->DrawString(Value.ToString(_numberFormat), Font, fontBrush, gcnew PointF(centerTL->X, _textRectangle->Top));
				}
				//if (Width < labelSize.Width * 3) return;
				if (_flipRamp)
				{
					if (_showMaximum)
					{
						g->DrawString(Maximum.ToString(_numberFormat), Font, fontBrush, gcnew PointF(_textRectangle->X, _textRectangle->Top));
					}
					if (_showMinimum)
					{
						g->DrawString(Minimum.ToString(_numberFormat), Font, fontBrush, gcnew PointF(_textRectangle->Width - minSize->Width, _textRectangle->Top));
					}

				}
				else
				{
					if (_showMinimum)
					{
						g->DrawString(Minimum.ToString(_numberFormat), Font, fontBrush, gcnew PointF(_textRectangle->X, _textRectangle->Top));
					}
					if (_showMaximum)
					{
						g->DrawString(Maximum.ToString(_numberFormat), Font, fontBrush, gcnew PointF(_textRectangle->Width - maxSize->Width, _textRectangle->Top));
					}
				}
			}
		}

		void RampSlider::OnMouseDown(MouseEventArgs ^e)
		{
			if (e->Button == MouseButtons->Left)
			{
				if (_sliderRectangle->Contains(e->Location))
				{
					_isDragging = true;
					_dragOffset->X = e->X - _sliderRectangle->X;
					_dragOffset->Y = e->Y - _sliderRectangle->Y;
				}
			}
			Control::OnMouseDown(e);
		}

		void RampSlider::OnMouseUp(MouseEventArgs ^e)
		{
			if (e->Button == MouseButtons->Left)
			{
				_isDragging = false;
				OnValueChanged();
			}
			Control::OnMouseUp(e);
		}

		void RampSlider::OnValueChanged()
		{
			if (_colorButton != nullptr)
			{
				_colorButton->Color = _colorButton->Color->ToOpaque().ToTransparent(safe_cast<float>(Value));
			}
			ValueChanged(this, gcnew EventArgs());
		}

		void RampSlider::OnMouseMove(MouseEventArgs ^e)
		{
			if (_isDragging)
			{
				if (_orientation == Orientation->Horizontal)
				{
					int x = e->X - _dragOffset->X;
					if (x > _rampRectangle->Width - _sliderRectangle->Width)
					{
						x = _rampRectangle->Width - _sliderRectangle->Width;
					}
					if (x < 0)
					{
						x = 0;
					}

					Value = Minimum + (x / safe_cast<double>(_rampRectangle->Width - _sliderRectangle->Width)) * (Maximum - Minimum);

				}
				else
				{
					int y = e->Y - _dragOffset->Y;
					if (y > _rampRectangle->Height - _sliderRectangle->Height)
					{
						y = _rampRectangle->Height - _sliderRectangle->Height;
					}
					if (y < 0)
					{
						y = 0;
					}
					Value = Minimum + (y / safe_cast<double>(_rampRectangle->Width - _sliderRectangle->Width)) * (Maximum - Minimum);
				}
				Invalidate();
			}
			Control::OnMouseMove(e);
		}

		void RampSlider::OnPaintBackground(PaintEventArgs ^pevent)
		{
			//base.OnPaintBackground(pevent);
		}

		void RampSlider::OnPaint(PaintEventArgs ^e)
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

		void RampSlider::OnResize(EventArgs ^e)
		{
			Invalidate();
			Control::OnResize(e);
		}

		void RampSlider::DrawRampHorizontal(Graphics ^g, Rectangle ^clipRectangle, RectangleF ^bounds)
		{

			PointF ^ptMin = gcnew PointF();
			PointF ^ptMax = gcnew PointF();
			PointF ^peak = gcnew PointF();
			GraphicsPath ^gp = gcnew GraphicsPath();
			float radius = _rampRadius;
			if (radius > bounds->Height / 2)
			{
				radius = bounds->Height / 2.0F;
			}
			if (radius > bounds->Width / 2)
			{
				radius = bounds->Width / 2.0F;
			}
			float w = radius * 2;
			Matrix ^old = g->Transform;
			if (_flipRamp)
			{
				Matrix ^flip = g->Transform;
				flip->Translate(2 * bounds->X + bounds->Width, 0);
				flip->Scale(-1, 1);
				g->Transform = flip;
			}
			if (_invertRamp)
			{
				Matrix ^invert = g->Transform;
				invert->Translate(0, 2 * bounds->Y + bounds->Height);
				invert->Scale(1, -1);
				g->Transform = invert;
			}

			ptMin->X = bounds->Left;
			ptMin->Y = bounds->Bottom - 1;

			ptMax->X = bounds->Right;
			ptMax->Y = bounds->Bottom - 1;

			peak->X = bounds->Right - 1;
			peak->Y = bounds->Top;

			double a = Math::Atan((Height - w) / (Width - w));
			if (_orientation == Orientation->Vertical)
			{
				a = Math::Atan((Width - w) / (Height - w));
			}
			float ax = safe_cast<float>(Math::Sin(a)) * radius;
			float ay = safe_cast<float>(Math::Cos(a)) * radius;
			float af = safe_cast<float>(a * 180 / Math::PI);

			gp->AddLine(gcnew PointF(ptMin->X + radius, ptMin->Y), gcnew PointF(ptMax->X - radius, ptMax->Y));
			RectangleF ^lr = gcnew RectangleF(ptMax->X - w, ptMax->Y - w, w, w);
			gp->AddArc(lr, 90, -90.0F);

			gp->AddLine(gcnew PointF(ptMax->X, ptMax->Y - radius), gcnew PointF(peak->X, peak->Y + radius));
			RectangleF ^tr = gcnew RectangleF(peak->X - w, peak->Y, w, w);
			gp->AddArc(tr, 0.0F, -(90 + af));

			gp->AddLine(gcnew PointF(peak->X - (radius + ax), peak->Y + radius - ay), gcnew PointF(ptMin->X + radius - ax, ptMin->Y - radius - ay));
			RectangleF ^bl = gcnew RectangleF(ptMin->X, ptMin->Y - w, w, w);
			gp->AddArc(bl, 270.0F - af, -(180.0F - af));

			gp->CloseFigure();



			LinearGradientBrush ^br = gcnew LinearGradientBrush(ptMin, ptMax, _minColor, _maxColor);
			g->FillPath(br, gp);
			g->DrawPath(Pens::Gray, gp);
			g->Transform = old;
		}

		void RampSlider::DrawRampVertical(Graphics ^g, Rectangle ^clipRectangle)
		{
			Matrix ^old = g->Transform;
			Matrix ^rot = g->Transform;
			rot->RotateAt(-90.0F, gcnew PointF(_rampRectangle->X, _rampRectangle->Y));
			rot->Translate(-_rampRectangle->Height, 0);
			g->Transform = rot;
			RectangleF ^bounds = gcnew RectangleF(_rampRectangle->X, _rampRectangle->Y, _rampRectangle->Height, _rampRectangle->Width);
			DrawRampHorizontal(g, clipRectangle, bounds);
			g->Transform = old;

		}

		void RampSlider::DrawRampTextHorizontal(Graphics ^g, Rectangle ^clipRectangle, RectangleF ^bounds)
		{

			Brush ^b = gcnew SolidBrush(_rampTextColor);
			SizeF ^labelSize = g->MeasureString(_rampText, _rampTextFont);

			PointF ^position = gcnew PointF(_rampRectangle->X, _rampRectangle->Y);

			switch (_rampTextPosition)
			{
				case ContentAlignment::BottomCenter:
					position->X = bounds->Left + bounds->Width / 2 - labelSize->Width / 2;
					position->Y = bounds->Bottom - labelSize->Height;
					break;
				case ContentAlignment::BottomLeft:
					position->X = bounds->Left;
					position->Y = bounds->Bottom - labelSize->Height;
					break;
				case ContentAlignment::BottomRight:
					position->X = bounds->Right - labelSize->Width;
					position->Y = bounds->Height - labelSize->Height;
					break;
				case ContentAlignment::MiddleCenter:
					position->X = bounds->Left + bounds->Width / 2 - labelSize->Width / 2;
					position->Y = bounds->Left + bounds->Height / 2 - labelSize->Height / 2;
					break;
				case ContentAlignment::MiddleLeft:
					position->X = bounds->Left;
					position->Y = bounds->Left + bounds->Height / 2 - labelSize->Height / 2;
					break;
				case ContentAlignment::MiddleRight:
					position->X = bounds->Right - labelSize->Width;
					position->Y = bounds->Left + bounds->Height / 2 - labelSize->Height / 2;
					break;
				case ContentAlignment::TopCenter:
					position->X = bounds->Left + bounds->Width / 2 - labelSize->Width / 2;
					position->Y = bounds->Top;
					break;
				case ContentAlignment::TopLeft:
					position->X = bounds->Left;
					position->Y = bounds->Top;
					break;
				case ContentAlignment::TopRight:
					position->X = bounds->Right - labelSize->Width;
					position->Y = bounds->Top;
					break;
			}
			Matrix ^old = g->Transform;
			g->DrawString(_rampText, _rampTextFont, b, position);
			g->Transform = old;
		}

		void RampSlider::DrawRampTextVertical(Graphics ^g, Rectangle ^clipRectangle)
		{
			Matrix ^old = g->Transform;
			Matrix ^rot = g->Transform;
			if (_invertRamp)
			{
				rot->RotateAt(90.0F, gcnew PointF(_rampRectangle->X, _rampRectangle->Y));
				rot->Translate(0,-_rampRectangle->Width);
			}
			else
			{
				rot->RotateAt(-90.0F, gcnew PointF(_rampRectangle->X, _rampRectangle->Y));
				rot->Translate(-_rampRectangle->Height, 0);
			}
			g->Transform = rot;
			RectangleF ^bounds = gcnew RectangleF(_rampRectangle->X, _rampRectangle->Y, _rampRectangle->Height, _rampRectangle->Width);
			DrawRampTextHorizontal(g, clipRectangle, bounds);
			g->Transform = old;

		}

		Rectangle ^RampSlider::RampBounds(Graphics ^g)
		{
			Rectangle ^result = gcnew Rectangle();
			if (_showMaximum || _showMinimum || _showValue)
			{
				SizeF ^labelSize = LabelSize(g);
				if (_orientation == Orientation->Horizontal)
				{
					result->Width = Width;
					result->Height = Height - safe_cast<int>(Math::Ceiling(labelSize->Height));
					result->X = 0;

					if (_flipText)
					{
						// Text on top
						result->Y = Height - result->Height;
					}
					else
					{
						// Text on bottom
						result->Y = 0;
					}
				}
				else
				{
					result->Height = Height;
					result->Width = Width - safe_cast<int>(Math::Ceiling(labelSize->Width));
					result->Y = 0;
					if (_flipText)
					{
						result->X = Width - result->Width;

					}
					else
					{
						result->X = 0;
					}
				}
			}
			else
			{
				result = gcnew Rectangle(0, 0, Width, Height);
			}
			result->Width -= 1;
			result->Height -= 1;
			return result;
		}

		SizeF ^RampSlider::LabelSize()
		{
			Graphics ^g = CreateGraphics();
			SizeF ^result = LabelSize(g);
			delete g;
			return result;
		}

		SizeF ^RampSlider::LabelSize(Graphics ^g)
		{
			SizeF ^v = g->MeasureString(Value.ToString(_numberFormat), Font);
			SizeF ^max = g->MeasureString(Maximum.ToString(_numberFormat), Font);
			SizeF ^min = g->MeasureString(Maximum.ToString(_numberFormat), Font);
			SizeF ^result = v;
			result->Height = Math::Max(Math::Max(v->Height, max->Height), min->Height);
			result->Width = Math::Max(Math::Max(v->Width, max->Width), min->Width);
			return result;
		}

		Rectangle ^RampSlider::TextBounds(Graphics ^g)
		{
			SizeF ^labelSize = LabelSize(g);
			Rectangle ^result = gcnew Rectangle();
			if (_orientation == Orientation->Horizontal)
			{
				result->Y = 0;
				result->Width = Width;
				result->Height = safe_cast<int>(Math::Ceiling(labelSize->Height));
				if (_flipText)
				{
					result->Y = 0;
				}
				else
				{
					result->Y = Height - result->Height;
				}
			}
			else
			{
				result->Y = 0;
				result->Width = safe_cast<int>(Math::Ceiling(labelSize->Width));
				result->Height = Height;
				if (_flipText)
				{
					result->X = 0;
				}
				else
				{
					result->X = Width - result->Width;
				}
			}
			result->Width -= 1;
			result->Height -= 1;
			return result;
		}
	}
}
