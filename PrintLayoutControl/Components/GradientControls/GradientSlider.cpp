#include "GradientSlider.h"
#include "RoundedHandle.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace System::ComponentModel;
using namespace System::Windows::Forms;
using namespace System::Drawing::Drawing2D;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		GradientSlider::GradientSlider()
		{
			_min = 0.0F;
			_max = 1.0F;
			_leftHandle = gcnew RoundedHandle(this);
			_leftHandle->Position = .2F;
			_rightHandle = gcnew RoundedHandle(this);
			_rightHandle->Position = .8F;
			_minColor = Color::Transparent;
			_maxColor = Color::Blue;

		}

		RoundedHandle ^GradientSlider::LeftHandle::get()
		{
			return _leftHandle;
		}

		void GradientSlider::LeftHandle::set(RoundedHandle ^value)
		{
			_leftHandle = value;
		}

		RoundedHandle ^GradientSlider::RightHandle::get()
		{
			return _rightHandle;
		}

		void GradientSlider::RightHandle::set(RoundedHandle ^value)
		{
			_rightHandle = value;

		}

		float GradientSlider::Minimum::get()
		{
			return _min;
		}

		void GradientSlider::Minimum::set(float value)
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

		Color ^GradientSlider::MinimumColor::get()
		{
			return _minColor;
		}

		void GradientSlider::MinimumColor::set(Color ^value)
		{
			_minColor = value;
			Invalidate();
		}

		float GradientSlider::Maximum::get()
		{
			return _max;
		}

		void GradientSlider::Maximum::set(float value)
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

		Color ^GradientSlider::MaximumColor::get()
		{
			return _maxColor;
		}

		void GradientSlider::MaximumColor::set(Color ^value)
		{
			_maxColor = value;
			Invalidate();
		}

		void GradientSlider::OnPaintBackground(PaintEventArgs ^pevent)
		{
			//base.OnPaintBackground(pevent);
		}

		void GradientSlider::OnPaint(PaintEventArgs ^e)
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

		void GradientSlider::OnDraw(Graphics ^g, Rectangle ^clipRectangle)
		{
			if (Width == 0 || Height == 0)
			{
				return;
			}
			LinearGradientBrush ^lgb = gcnew LinearGradientBrush(ClientRectangle, BackColor::Lighter(.2F), BackColor::Darker(.2F), LinearGradientMode::Vertical);
			g->FillRectangle(lgb, ClientRectangle);
			delete lgb;

			int l = Convert::ToInt32((Width * (_leftHandle->Position - _min)) / (_max - _min));
			int r = Convert::ToInt32((Width * (_rightHandle->Position - _min)) / (_max - _min));

			Rectangle ^a = gcnew Rectangle(0, 5, l, Height - 10);
			Rectangle ^b = gcnew Rectangle(l, 5, r - l, Height - 10);
			Rectangle ^c = gcnew Rectangle(r, 5, Right - r, Height - 10);

			if (a->Width > 0)
			{

				SolidBrush ^sb = gcnew SolidBrush(_minColor);
				g->FillRectangle(sb, a);
				delete sb;
			}
			if (b->Width > 0)
			{
				LinearGradientBrush ^center = gcnew LinearGradientBrush(gcnew Point(b->X, 0), gcnew Point(b->Right, 0), _minColor, _maxColor);
				g->FillRectangle(center, b);
				delete center;
			}
			if (c->Width > 0)
			{
				SolidBrush ^sb = gcnew SolidBrush(_maxColor);
				g->FillRectangle(sb, c);
				delete sb;
			}
			if (Enabled)
			{
				_leftHandle->Draw(g);
				_rightHandle->Draw(g);
			}
		}

		void GradientSlider::OnMouseDown(MouseEventArgs ^e)
		{
			if (e->Button == MouseButtons->Left && Enabled)
			{
				Rectangle ^l = _leftHandle->GetBounds();
				if (l->Contains(e->Location) && _leftHandle->Visible)
				{
					_leftHandle->IsDragging = true;
				}
				Rectangle ^r = _rightHandle->GetBounds();
				if (r->Contains(e->Location) && _rightHandle->Visible)
				{
					_rightHandle->IsDragging = true;
				}
			}
			Control::OnMouseDown(e);
		}

		void GradientSlider::OnMouseMove(MouseEventArgs ^e)
		{
			if (_rightHandle->IsDragging)
			{
				float x = e->X;
				int min = 0;
				if (_leftHandle->Visible)
				{
					min = _leftHandle->Width;
				}
				if (x > Width)
				{
					x = Width;
				}
				if (x < min)
				{
					x = min;
				}
				_rightHandle->Position = _min + (x / safe_cast<float>(Width)) * (_max - _min);
				if (_leftHandle->Visible)
				{
					float lw = safe_cast<float>(_leftHandle->Width) / safe_cast<float>(Width) * (_max - _min);
					if (_leftHandle->Position > _rightHandle->Position - lw)
					{
						_leftHandle->Position = _rightHandle->Position - lw;
					}
				}
				OnPositionChanging();
			}
			if (_leftHandle->IsDragging)
			{
				float x = e->X;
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
				_leftHandle->Position = _min + (x / safe_cast<float>(Width)) * (_max - _min);
				if (_rightHandle->Visible)
				{
					float rw = safe_cast<float>(_rightHandle->Width) / safe_cast<float>(Width) * (_max - _min);
					if (_rightHandle->Position < _leftHandle->Position + rw)
					{
						_rightHandle->Position = _leftHandle->Position + rw;
					}
				}
				OnPositionChanging();
			}
			Invalidate();
			Control::OnMouseMove(e);
		}

		void GradientSlider::OnMouseUp(MouseEventArgs ^e)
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

		void GradientSlider::OnPositionChanging()
		{
			PositionChanging(this, gcnew EventArgs());
		}

		void GradientSlider::OnPositionChanged()
		{
			PositionChanged(this, gcnew EventArgs());
		}
	}
}
