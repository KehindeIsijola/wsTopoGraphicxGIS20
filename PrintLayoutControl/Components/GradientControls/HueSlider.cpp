#include "HueSlider.h"
#include "HueHandle.h"

using namespace System;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Drawing;
using namespace System::ComponentModel;
using namespace System::Windows::Forms;
using namespace System::Drawing::Drawing2D;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		HueSlider::HueSlider()
		{
			_min = 0;
			_max = 360;
			_leftHandle = gcnew HueHandle(this);
			_leftHandle->Position = 72;
			_leftHandle->Left = true;
			_rightHandle = gcnew HueHandle(this);
			_rightHandle->Position = 288;
		}

		void HueSlider::SetRange(Color ^startColor, Color ^endColor)
		{
			int hStart = safe_cast<int>(startColor->GetHue());
			int hEnd = safe_cast<int>(endColor->GetHue());
			_inverted = (hStart > hEnd);
			LeftValue = hStart;
			RightValue = hEnd;
		}

		bool HueSlider::Inverted::get()
		{
			return _inverted;
		}

		void HueSlider::Inverted::set(bool value)
		{
			_inverted = value;
			Invalidate();
		}

		int HueSlider::HueShift::get()
		{
			return _hueShift;
		}

		void HueSlider::HueShift::set(int value)
		{
			_hueShift = value;
			Invalidate();
		}

		HueHandle ^HueSlider::LeftHandle::get()
		{
			return _leftHandle;
		}

		void HueSlider::LeftHandle::set(HueHandle ^value)
		{
			_leftHandle = value;
		}

		HueHandle ^HueSlider::RightHandle::get()
		{
			return _rightHandle;
		}

		void HueSlider::RightHandle::set(HueHandle ^value)
		{
			_rightHandle = value;

		}

		int HueSlider::Maximum::get()
		{
			return _max;
		}

		void HueSlider::Maximum::set(int value)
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

		int HueSlider::Minimum::get()
		{
			return _min;
		}

		void HueSlider::Minimum::set(int value)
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

		float HueSlider::LeftValue::get()
		{
			if (_inverted)
			{
				return _max - _leftHandle->Position;
			}
			return _leftHandle->Position;
		}

		void HueSlider::LeftValue::set(float value)
		{
			if (_inverted)
			{
				_leftHandle->Position = _max - value;
				return;
			}
			_leftHandle->Position = value;
		}

		float HueSlider::RightValue::get()
		{
			if (_inverted)
			{
				return _max - (_rightHandle->Position);
			}
			return _rightHandle->Position;
		}

		void HueSlider::RightValue::set(float value)
		{
			if (_inverted)
			{
				_rightHandle->Position = _max - value;
				return;
			}
			_rightHandle->Position = value;
		}

		void HueSlider::OnPaintBackground(PaintEventArgs ^pevent)
		{
			//base.OnPaintBackground(pevent);
		}

		void HueSlider::OnPaint(PaintEventArgs ^e)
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

		void HueSlider::OnDraw(Graphics ^g, Rectangle ^clipRectangle)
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


			LinearGradientBrush ^lgb = gcnew LinearGradientBrush(innerRect, Color::White, Color::White, LinearGradientMode::Horizontal);
			array<Color^> ^colors = gcnew array<Color^>(37);
			array<float> ^positions = gcnew array<float>(37);


			for (int i = 0; i <= 36; i++)
			{
				int j = _inverted ? 36 - i : i;
				colors[j] = Global::ColorFromHSL((i * 10 + _hueShift) % 360, 1, .7).ToTransparent(.7f);
				positions[i] = i / 36.0f;
			}


			ColorBlend ^cb = gcnew ColorBlend();
			cb->Colors = colors;
			cb->Positions = positions;
			lgb->InterpolationColors = cb;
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

		void HueSlider::OnMouseDown(MouseEventArgs ^e)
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

		void HueSlider::OnMouseMove(MouseEventArgs ^e)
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

		void HueSlider::OnMouseUp(MouseEventArgs ^e)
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

		void HueSlider::OnPositionChanging()
		{
			PositionChanging(this, gcnew EventArgs());
		}

		void HueSlider::OnPositionChanged()
		{
			PositionChanged(this, gcnew EventArgs());
		}
	}
}
