#include "LabelAlignmentPicker.h"
#include "LabelAlignmentButton.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Windows::Forms;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		LabelAlignmentPicker::LabelAlignmentPicker()
		{
			_value = ContentAlignment::MiddleCenter;
			_padding = 5;
			_buttons = gcnew Dictionary<ContentAlignment^, LabelAlignmentButton^>();
			_exitTimer = gcnew Timer();
			_exitTimer->Interval = 100;
			_exitTimer->Tick += ExitTimerTick;
		}

		void LabelAlignmentPicker::ExitTimerTick(Object ^sender, EventArgs ^e)
		{
			// as long as the mouse is over this control, keep ticking.
			if (ClientRectangle->Contains(PointToClient(MousePosition)))
			{
				return;
			}
			LabelAlignmentButton ^button;
			if (_buttons->TryGetValue(_highlight, button))
			{
				button->Highlighted = false;
			}
			_highlight = _value;
			_exitTimer->Stop();
			_timerIsActive = false;
			Invalidate();
		}

		void LabelAlignmentPicker::OnPaintBackground(PaintEventArgs ^pevent)
		{
			//base.OnPaintBackground(pevent);
		}

		void LabelAlignmentPicker::OnPaint(PaintEventArgs ^e)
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

		void LabelAlignmentPicker::OnDraw(Graphics ^g, Rectangle ^clipRectangle)
		{
			for each (KeyValuePair<ContentAlignment^, LabelAlignmentButton^> ^pair in _buttons)
			{
				pair.Value->Draw(g);
			}
		}

		void LabelAlignmentPicker::OnMouseUp(MouseEventArgs ^e)
		{
			LabelAlignmentButton ^button;
			if (_buttons->TryGetValue(_value, button))
			{
				if (button->Bounds->Contains(e->Location))
				{
					return;
				}
			}
			for each (KeyValuePair<ContentAlignment^, LabelAlignmentButton^> ^pair in _buttons)
			{
				if (pair.Value->Bounds->Contains(e->Location))
				{
					_value = pair.Key;
					pair.Value->Selected = true;
					OnValueChanged(pair.Value);
				}
				else
				{
					pair.Value->Selected = false;
				}

			}
			Control::OnMouseUp(e);
			Invalidate();
		}

		void LabelAlignmentPicker::OnValueChanged(LabelAlignmentButton ^sender)
		{
			ValueChanged(sender, gcnew EventArgs());
		}

		void LabelAlignmentPicker::OnMouseMove(MouseEventArgs ^e)
		{
			if (!_timerIsActive)
			{
				_timerIsActive = true;
				_exitTimer->Start();
			}
			LabelAlignmentButton ^button;
			if (_buttons->TryGetValue(_highlight, button))
			{
				if (button->Bounds->Contains(e->Location))
				{
					return;
				}
			}

			for each (KeyValuePair<ContentAlignment^, LabelAlignmentButton^> ^pair in _buttons)
			{
				if (pair.Value->Bounds->Contains(e->Location))
				{
					pair.Value->Highlighted = true;
					_highlight = pair.Key;
				}
				else
				{
					pair.Value->Highlighted = false;
				}
			}
			Invalidate();
			Control::OnMouseMove(e);
		}

		void LabelAlignmentPicker::OnResize(EventArgs ^e)
		{
			ResizeButtons();
			Control::OnResize(e);
			Invalidate();
		}

		void LabelAlignmentPicker::ResizeButtons()
		{
			_buttons->Clear();
			int w = (Width > _padding * 2) ? (Width - _padding * 2) / 3 : Width / 3;
			int h = (Height > _padding * 2) ? (Height - _padding * 2) / 3 : Height / 3;
			int wp = w + _padding;
			int hp = h + _padding;

			_buttons->Add(ContentAlignment::TopLeft, gcnew LabelAlignmentButton(gcnew Rectangle(0, 0, w, h), BackColor));
			_buttons->Add(ContentAlignment::TopCenter, gcnew LabelAlignmentButton(gcnew Rectangle(wp, 0, w, h), BackColor));
			_buttons->Add(ContentAlignment::TopRight, gcnew LabelAlignmentButton(gcnew Rectangle(wp * 2, 0, w, h), BackColor));
			_buttons->Add(ContentAlignment::MiddleLeft, gcnew LabelAlignmentButton(gcnew Rectangle(0, hp, w, h), BackColor));
			_buttons->Add(ContentAlignment::MiddleCenter, gcnew LabelAlignmentButton(gcnew Rectangle(wp, hp, w, h), BackColor));
			_buttons->Add(ContentAlignment::MiddleRight, gcnew LabelAlignmentButton(gcnew Rectangle(wp * 2, hp, w, h), BackColor));
			_buttons->Add(ContentAlignment::BottomLeft, gcnew LabelAlignmentButton(gcnew Rectangle(0, hp * 2, w, h), BackColor));
			_buttons->Add(ContentAlignment::BottomCenter, gcnew LabelAlignmentButton(gcnew Rectangle(wp, hp * 2, w, h), BackColor));
			_buttons->Add(ContentAlignment::BottomRight, gcnew LabelAlignmentButton(gcnew Rectangle(wp * 2, hp * 2, w, h), BackColor));
			LabelAlignmentButton ^button;
			if (_buttons->TryGetValue(_value, button))
			{
				button->Selected = true;
			}
			if (_buttons->TryGetValue(_highlight, button))
			{
				button->Highlighted = true;
			}
		}

		ContentAlignment ^LabelAlignmentPicker::Value::get()
		{
			return _value;
		}

		void LabelAlignmentPicker::Value::set(ContentAlignment ^value)
		{
			_value = value;
		}

		int LabelAlignmentPicker::Padding::get()
		{
			return _padding;
		}

		void LabelAlignmentPicker::Padding::set(int value)
		{
			_padding = value;
		}
	}
}
