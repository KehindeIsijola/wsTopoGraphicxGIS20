#include "TwoColorSlider.h"
#include "TwoColorHandle.h"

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

		TwoColorSlider::TwoColorSlider()
		{
			_min = 0;
			_max = 360;
			_leftHandle = gcnew TwoColorHandle(this);
			_leftHandle->Position = .2F;
			_leftHandle->IsLeft = true;
			_rightHandle = gcnew TwoColorHandle(this);
			_rightHandle->Position = .8F;
		}

		void TwoColorSlider::SetSaturation(Color ^startColor, Color ^endColor)
		{
			float sStart = startColor->GetSaturation();
			float sEnd = endColor->GetSaturation();
			_inverted = sEnd < sStart;
			LeftValue = sStart;
			RightValue = sEnd;
		}

		void TwoColorSlider::SetLightness(Color ^startColor, Color ^endColor)
		{
			float lStart = startColor->GetBrightness();
			float lEnd = endColor->GetBrightness();
			_inverted = lEnd < lStart;
			LeftValue = lStart;
			RightValue = lEnd;
		}

		bool TwoColorSlider::Inverted::get()
		{
			return _inverted;
		}

		void TwoColorSlider::Inverted::set(bool value)
		{
			_inverted = value;
			Invalidate();
		}

		TwoColorHandle ^TwoColorSlider::LeftHandle::get()
		{
			return _leftHandle;
		}

		void TwoColorSlider::LeftHandle::set(TwoColorHandle ^value)
		{

			_leftHandle = value;
		}

		float TwoColorSlider::LeftValue::get()
		{
			if (_inverted)
			{
				return _max - _leftHandle->Position;
			}
			return _leftHandle->Position;
		}

		void TwoColorSlider::LeftValue::set(float value)
		{
			if (_inverted)
			{
				_leftHandle->Position = _max - value;
				return;
			}
			_leftHandle->Position = value;
		}

		float TwoColorSlider::RightValue::get()
		{
			if (_inverted)
			{
				return _max - (_rightHandle->Position);
			}
			return _rightHandle->Position;
		}

		void TwoColorSlider::RightValue::set(float value)
		{
			if (_inverted)
			{
				_rightHandle->Position = _max - value;
				return;
			}
			_rightHandle->Position = value;
		}

		TwoColorHandle ^TwoColorSlider::RightHandle::get()
		{
			return _rightHandle;
		}

		void TwoColorSlider::RightHandle::set(TwoColorHandle ^value)
		{
			_rightHandle = value;

		}

		Color ^TwoColorSlider::MaximumColor::get()
		{
			return _inverted ? _minColor : _maxColor;
		}

		void TwoColorSlider::MaximumColor::set(Color ^value)
		{
			if (_inverted)
			{
				_minColor = value;
			}
			else
			{
				_maxColor = value;
			}

			Invalidate();
		}

		float TwoColorSlider::Maximum::get()
		{
			return _max;
		}

		void TwoColorSlider::Maximum::set(float value)
		{
			_max = value;
			if (_max < _rightHandle->Position)
			{
				_rightHandle->Position = _max;
			}
			if (_max < _leftHandle->Position)
			{
				_leftHandle->Position = _max;
			}
		}

		float TwoColorSlider::Minimum::get()
		{
			return _min;
		}

		void TwoColorSlider::Minimum::set(float value)
		{
			_min = value;
			if (_leftHandle->Position < _min)
			{
				_leftHandle->Position = _min;
			}
			if (_rightHandle->Position < _min)
			{
				_rightHandle->Position = _min;
			}
		}

		Color ^TwoColorSlider::MinimumColor::get()
		{
			if (_inverted)
			{
				return _maxColor;
			}
			return _minColor;
		}

		void TwoColorSlider::MinimumColor::set(Color ^value)
		{
			if (_inverted)
			{
				_maxColor = value;
			}
			else
			{
				_minColor = value;
			}

			Invalidate();
		}

		void TwoColorSlider::OnPaintBackground(PaintEventArgs ^pevent)
		{
			//base.OnPaintBackground(pevent);
		}

		void TwoColorSlider::OnPaint(PaintEventArgs ^e)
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

		void TwoColorSlider::OnDraw(Graphics ^g, Rectangle ^clipRectangle)
		{
			GraphicsPath ^gp = gcnew GraphicsPath();
			Rectangle ^innerRect = gcnew Rectangle(_leftHandle->Width, 3, Width - 1 - _rightHandle->Width - _leftHandle->Width, Height - 1 - 6);
			gp->AddRoundedRectangle(innerRect, 2);


			if (Width == 0 || Height == 0)
			{
				return;
			}
			// Create a rounded gradient effect as the backdrop that other colors will be drawn to
			LinearGradientBrush ^silver = gcnew LinearGradientBrush(ClientRectangle, BackColor::Lighter(.2F), BackColor::Darker(.6F), LinearGradientMode::Vertical);
			g->FillPath(silver, gp);
			delete silver;

			LinearGradientBrush ^lgb = gcnew LinearGradientBrush(innerRect, MinimumColor, MaximumColor, LinearGradientMode::Horizontal);
			g->FillPath(lgb, gp);
			delete lgb;

			g->DrawPath(Pens::Gray, gp);
			delete gp;

			if (Enabled)
			{
				_leftHandle->Draw(g);
				_rightHandle->Draw(g);
			}
		}

		void TwoColorSlider::OnMouseDown(MouseEventArgs ^e)
		{
			if (e->Button == MouseButtons->Left && Enabled)
			{
				Rectangle ^l = _leftHandle->GetBounds();
				if (l->Contains(e->Location) && _leftHandle->Visible)
				{
					_dx = _leftHandle->GetBounds()->Right - e->X;
					_leftHandle->IsDragging = true;
				}
				Rectangle ^r = _rightHandle->GetBounds();
				if (r->Contains(e->Location) && _rightHandle->Visible)
				{
					_dx = e->X - _rightHandle->GetBounds()->Left;
					_rightHandle->IsDragging = true;
				}
			}
			Control::OnMouseDown(e);
		}

		void TwoColorSlider::OnMouseMove(MouseEventArgs ^e)
		{
			float w = Width - _leftHandle->Width;
			if (_rightHandle->IsDragging)
			{
				float x = e->X - _dx;

				int min = 0;
				if (_leftHandle->Visible)
				{
					min = _leftHandle->Width;
				}
				if (x > w)
				{
					x = w;
				}
				if (x < min)
				{
					x = min;
				}
				_rightHandle->Position = _min + (x / w) * (_max - _min);
				if (_leftHandle->Visible)
				{
					if (_leftHandle->Position > _rightHandle->Position)
					{
						_leftHandle->Position = _rightHandle->Position;
					}
				}
				OnPositionChanging();
			}
			if (_leftHandle->IsDragging)
			{
				float x = e->X + _dx;
				int max = Width;
				if (_rightHandle->Visible)
				{
					max = Width - _rightHandle->Width;
				}
				if (x > max)
				{
					x = max;
				}
				if (x < 0)
				{
					x = 0;
				}
				_leftHandle->Position = _min + (x / w) * (_max - _min);
				if (_rightHandle->Visible)
				{
					if (_rightHandle->Position < _leftHandle->Position)
					{
						_rightHandle->Position = _leftHandle->Position;
					}
				}
				OnPositionChanging();
			}
			Invalidate();
			Control::OnMouseMove(e);
		}

		void TwoColorSlider::OnMouseUp(MouseEventArgs ^e)
		{
			if (e->Button == MouseButtons->Left)
			{
				if (_rightHandle->IsDragging)
				{
					_rightHandle->IsDragging = false;
				}
				if (_leftHandle->IsDragging)
				{
					_leftHandle->IsDragging = false;
				}
				OnPositionChanged();
			}
			Control::OnMouseUp(e);
		}

		void TwoColorSlider::OnPositionChanging()
		{
			PositionChanging(this, gcnew EventArgs());
		}

		void TwoColorSlider::OnPositionChanged()
		{
			PositionChanged(this, gcnew EventArgs());
		}
	}
}
