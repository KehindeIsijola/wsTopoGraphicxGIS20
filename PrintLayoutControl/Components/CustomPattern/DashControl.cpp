#include "DashControl.h"
#include "SquareButton.h"
#include "DashSliderHorizontal.h"
#include "DashSliderVertical.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Drawing;
using namespace System::Windows::Forms;
using namespace System::ComponentModel;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		DashControl::DashControl()
		{
			_blockSize->Width = 10.0F;
			_blockSize->Height = 10.0F;
			_horizontalSlider = gcnew DashSliderHorizontal();
			_horizontalSlider->Size = gcnew SizeF(_blockSize->Width, _blockSize->Height * 3 / 2);
			_verticalSlider = gcnew DashSliderVertical();
			_verticalSlider->Size = gcnew SizeF(_blockSize->Width * 3 / 2, _blockSize->Height);
			_buttonDownDarkColor = SystemColors::ControlDark;
			_buttonDownLitColor = SystemColors::ControlDark;
			_buttonUpDarkColor = SystemColors::Control;
			_butttonUpLitColor = SystemColors::Control;
			_highlightTimer = gcnew Timer();
			_highlightTimer->Interval = 100;
			_highlightTimer->Tick += HighlightTimerTick;
		}

		array<bool> ^DashControl::DashButtons::get()
		{
			array<bool> ^result = gcnew array<bool>(_horizontalButtons->Count);
			for (int i = 0; i < _horizontalButtons->Count; i++)
			{
				result[i] = _horizontalButtons[i]->IsDown;
			}
			return result;
		}

		void DashControl::DashButtons::set(array<bool> ^value)
		{
			SetHorizontalPattern(value);
		}

		array<bool> ^DashControl::CompoundButtons::get()
		{
			array<bool> ^result = gcnew array<bool>(_verticalButtons->Count);
			for (int i = 0; i < _verticalButtons->Count; i++)
			{
				result[i] = _verticalButtons[i]->IsDown;
			}
			return result;
		}

		void DashControl::CompoundButtons::set(array<bool> ^value)
		{
			SetVerticalPattern(value);
		}

		Color ^DashControl::ButtonDownDarkColor::get()
		{
			return _buttonDownDarkColor;
		}

		void DashControl::ButtonDownDarkColor::set(Color ^value)
		{
			_buttonDownDarkColor = value;
		}

		Color ^DashControl::ButtonDownLitColor::get()
		{
			return _buttonDownLitColor;
		}

		void DashControl::ButtonDownLitColor::set(Color ^value)
		{
			_buttonDownLitColor = value;
		}

		Color ^DashControl::ButtonUpDarkColor::get()
		{
			return _buttonUpDarkColor;
		}

		void DashControl::ButtonUpDarkColor::set(Color ^value)
		{
			_buttonUpDarkColor = value;
		}

		Color ^DashControl::ButtonUpLitColor::get()
		{
			return _butttonUpLitColor;
		}

		void DashControl::ButtonUpLitColor::set(Color ^value)
		{
			_butttonUpLitColor = value;
		}

		double DashControl::LineWidth::get()
		{
			return _lineWidth;
		}

		void DashControl::LineWidth::set(double value)
		{
			_lineWidth = value;
		}

		double DashControl::SquareWidth::get()
		{
			return _lineWidth * Width / _blockSize->Width;
		}

		double DashControl::SquareHeight::get()
		{
			return _lineWidth * Height / _blockSize->Height;
		}

		DashSliderHorizontal ^DashControl::HorizontalSlider::get()
		{
			return _horizontalSlider;
		}

		void DashControl::HorizontalSlider::set(DashSliderHorizontal ^value)
		{
			_horizontalSlider = value;
		}

		SizeF ^DashControl::BlockSize::get()
		{
			return _blockSize;
		}

		void DashControl::BlockSize::set(SizeF ^value)
		{
			_blockSize = value;
			if (HorizontalSlider != nullptr)
			{
				HorizontalSlider->Size = gcnew SizeF(_blockSize->Width, _blockSize->Height * 3 / 2);
			}
			if (VerticalSlider != nullptr)
			{
				VerticalSlider->Size = gcnew SizeF(_blockSize->Width * 3 / 2, _blockSize->Height);
			}
		}

		Color ^DashControl::LineColor::get()
		{
			return _lineColor;
		}

		void DashControl::LineColor::set(Color ^value)
		{
			_lineColor = value;
		}

		array<float> ^DashControl::GetDashPattern()
		{
			bool pressed = true;
			List<float> ^pattern = gcnew List<float>();
			float previousPosition = 0.0F;
			int i = 0;
			for each (SquareButton ^button in _horizontalButtons)
			{
				if (button->IsDown != pressed)
				{

					float position = (i / (safe_cast<float>(_verticalButtons->Count)));
					if (position == 0)
					{
						position = .0000001f;
					}
					pattern->Add(position - previousPosition);
					previousPosition = position;
					pressed = !pressed;
				}
				i++;
			}
			float final_Renamed = (i / safe_cast<float>(_verticalButtons->Count));
			if (final_Renamed == 0)
			{
				final_Renamed = 0.000001F;
			}
			pattern->Add(final_Renamed - previousPosition);
			if (pattern->Count % 2 == 1)
			{
				pattern->Add(.00001F);
			}

			if (pattern->Count == 0)
			{
				return nullptr;
			}
			return pattern->ToArray();
		}

		array<float> ^DashControl::GetCompoundArray()
		{
			bool pressed = false;
			List<float> ^pattern = gcnew List<float>();
			int i = 0;
			for each (SquareButton ^button in _verticalButtons)
			{
				if (button->IsDown != pressed)
				{
					float position = i / safe_cast<float>(_verticalButtons->Count);
					pattern->Add(position);
					pressed = !pressed;
				}
				i++;
			}
			if (pressed)
			{
				pattern->Add(1.0F);
			}
			if (pattern->Count == 0)
			{
				return nullptr;
			}
			return pattern->ToArray();
		}

		void DashControl::SetPattern(ICartographicStroke ^stroke)
		{
			_lineColor = stroke->Color;
			_lineWidth = stroke->Width;

			if (stroke->DashButtons == nullptr)
			{
				_horizontalButtons = nullptr;
				_horizontalSlider->Position = gcnew PointF(50.0F, 0.0F);
			}
			else
			{
				SetHorizontalPattern(stroke->DashButtons);
			}
			if (stroke->CompoundButtons == nullptr)
			{
				_verticalButtons = nullptr;
				_verticalSlider->Position = gcnew PointF(0.0F, 20.0F);
			}
			else
			{
				SetVerticalPattern(stroke->CompoundButtons);
			}

			CalculatePattern();
			Invalidate();
		}

		void DashControl::SetHorizontalPattern(array<bool> ^buttonPattern)
		{
			_horizontalSlider->Position = gcnew PointF((buttonPattern->Length + 1) * _blockSize->Width, 0);
			_horizontalButtons = gcnew List<SquareButton^>();
			for (int i = 0; i < buttonPattern->Length; i++)
			{
				SquareButton ^sq = gcnew SquareButton();
				sq->Bounds = gcnew RectangleF((i + 1) * _blockSize->Width, 0, _blockSize->Width, _blockSize->Height);
				sq->ColorDownDark = _buttonDownDarkColor;
				sq->ColorDownLit = _buttonDownLitColor;
				sq->ColorUpDark = _buttonUpDarkColor;
				sq->ColorUpLit = _butttonUpLitColor;
				sq->IsDown = buttonPattern[i];
				_horizontalButtons->Add(sq);
			}
		}

		void DashControl::SetVerticalPattern(array<bool> ^buttonPattern)
		{
			_verticalSlider->Position = gcnew PointF(0, (buttonPattern->Length + 1) * _blockSize->Width);
			_verticalButtons = gcnew List<SquareButton^>();
			for (int i = 0; i < buttonPattern->Length; i++)
			{
				SquareButton ^sq = gcnew SquareButton();
				sq->Bounds = gcnew RectangleF(0, (i + 1) * _blockSize->Width, _blockSize->Width, _blockSize->Height);
				sq->ColorDownDark = _buttonDownDarkColor;
				sq->ColorDownLit = _buttonDownLitColor;
				sq->ColorUpDark = _buttonUpDarkColor;
				sq->ColorUpLit = _butttonUpLitColor;
				sq->IsDown = buttonPattern[i];
				_verticalButtons->Add(sq);
			}
		}

		DashSliderVertical ^DashControl::VerticalSlider::get()
		{
			return _verticalSlider;
		}

		void DashControl::VerticalSlider::set(DashSliderVertical ^value)
		{
			_verticalSlider = value;
		}

		void DashControl::OnCreateControl()
		{
			Control::OnCreateControl();
			CalculatePattern();
		}

		void DashControl::OnPaintBackground(PaintEventArgs ^pevent)
		{
			//base.OnPaintBackground(pevent);
		}

		void DashControl::OnPaint(PaintEventArgs ^e)
		{
			Rectangle ^clip = gcnew Rectangle();
			if (clip->IsEmpty)
			{
				clip = ClientRectangle;
			}
			Bitmap ^bmp = gcnew Bitmap(clip->Width, clip->Height);
			Graphics ^g = Graphics::FromImage(bmp);
			g->TranslateTransform(clip->X, clip->Y);
			g->Clear(BackColor);
			OnDraw(g, e->ClipRectangle);
			delete g;
			e->Graphics.DrawImage(bmp, clip, clip, GraphicsUnit::Pixel);
		}

		void DashControl::OnDraw(Graphics ^g, Rectangle ^clipRectangle)
		{
			Brush ^b = gcnew SolidBrush(LineColor);
			for each (SquareButton ^vButton in _verticalButtons)
			{
				for each (SquareButton ^hButton in _horizontalButtons)
				{
					float x = hButton->Bounds->X;
					float y = vButton->Bounds->Y;
					if (hButton->IsDown && vButton->IsDown)
					{
						g->FillRectangle(b, x, y, _blockSize->Width, _blockSize->Height);
					}
					else
					{
						g->FillRectangle(Brushes::White, x, y, _blockSize->Width, _blockSize->Height);
					}
					g->DrawRectangle(Pens::Gray, x, y, _blockSize->Width, _blockSize->Height);

				}
			}
			for (int v = 0; v < Height / _blockSize->Height; v++)
			{
				float y = v * _blockSize->Height;
				if (y < clipRectangle->Y - _blockSize->Height)
				{
					continue;
				}
				if (y > clipRectangle->Bottom + _blockSize->Height)
				{
					continue;
				}
				for (int u = 0; u < Width / _blockSize->Width; u++)
				{
					float x = u * _blockSize->Width;
					if (x < clipRectangle->X - _blockSize->Width)
					{
						continue;
					}
					if (x > clipRectangle->Right + _blockSize->Width)
					{
						continue;
					}
					g->DrawRectangle(Pens::Gray, x, y, _blockSize->Width, _blockSize->Height);
				}
			}

			for each (SquareButton ^button in _horizontalButtons)
			{
				button->Draw(g, clipRectangle);
			}
			for each (SquareButton ^button in _verticalButtons)
			{
				button->Draw(g, clipRectangle);
			}
			_horizontalSlider->Draw(g, clipRectangle);
			_verticalSlider->Draw(g, clipRectangle);

		}

		void DashControl::OnMouseDown(MouseEventArgs ^e)
		{
			// Sliders have priority over buttons
			if (e->Button != MouseButtons->Left)
			{
				return;
			}
			if (VerticalSlider->Bounds->Contains(gcnew PointF(e->X, e->Y)))
			{
				VerticalSlider->IsDragging = true;
				return;
				// Vertical is drawn on top, so if they are both selected, select vertical
			}
			if (HorizontalSlider->Bounds->Contains(gcnew PointF(e->X, e->Y)))
			{
				HorizontalSlider->IsDragging = true;
				return;
			}



			Control::OnMouseDown(e);
		}

		void DashControl::OnMouseMove(MouseEventArgs ^e)
		{
			_highlightTimer->Stop();
			// Activate buttons only if the mouse is over them.  Inactivate them otherwise.
			bool invalid = UpdateHighlight(e->Location);



			// Sliders
			RectangleF ^area = gcnew RectangleF();
			if (HorizontalSlider->IsDragging)
			{
				area = HorizontalSlider->Bounds;
				PointF ^loc = HorizontalSlider->Position;
				loc->X = e->X;
				HorizontalSlider->Position = loc;

				area = RectangleF::Union(area, HorizontalSlider->Bounds);
			}
			area->Inflate(10.0F, 10.0F);
			if (invalid == false)
			{
				Invalidate(gcnew Region(area));
			}
			if (VerticalSlider->IsDragging)
			{
				area = VerticalSlider->Bounds;
				PointF ^loc = VerticalSlider->Position;
				loc->Y = e->Y;
				VerticalSlider->Position = loc;
				area = RectangleF::Union(area, VerticalSlider->Bounds);
			}
			area->Inflate(10.0F, 10.0F);
			if (invalid == false)
			{
				Invalidate(gcnew Region(area));
			}
			if (invalid)
			{
				Invalidate();
			}
			Control::OnMouseMove(e);
			_highlightTimer->Start();
		}

		void DashControl::OnMouseUp(MouseEventArgs ^e)
		{
			if (e->Button == MouseButtons::Right)
			{
				return;
			}
			bool invalid = false;
			bool handled = false;
			if (_horizontalSlider->IsDragging)
			{
				CalculatePattern();
				_horizontalSlider->IsDragging = false;
				invalid = true;
				handled = true;
			}
			if (_verticalSlider->IsDragging)
			{
				CalculatePattern();
				_verticalSlider->IsDragging = false;
				invalid = true;
				handled = true;
			}
			if (handled == false)
			{
				for each (SquareButton ^button in _horizontalButtons)
				{
					invalid = invalid || button->UpdatePressed(e->Location);
				}
				for each (SquareButton ^button in _verticalButtons)
				{
					invalid = invalid || button->UpdatePressed(e->Location);
				}
			}
			if (invalid)
			{
				Invalidate();
				OnPatternChanged();
			}
			Control::OnMouseUp(e);
		}

		void DashControl::OnPatternChanged()
		{
			PatternChanged(this, gcnew EventArgs());
		}

		void DashControl::OnResize(EventArgs ^e)
		{
			Control::OnResize(e);
			CalculatePattern();
		}

		void DashControl::HighlightTimerTick(Object ^sender, EventArgs ^e)
		{
			Point ^pt = PointToClient(MousePosition);
			// If the mouse is still in the control, then the mouse move is enough
			// to update the highlight.
			if (ClientRectangle->Contains(pt) == false)
			{
				_highlightTimer->Stop();
				UpdateHighlight(pt);
			}



		}

		bool DashControl::UpdateHighlight(Point ^location)
		{
			bool invalid = false;
			for each (SquareButton ^button in _horizontalButtons)
			{
				invalid = invalid || button->UpdateLight(location);
			}
			for each (SquareButton ^button in _verticalButtons)
			{
				invalid = invalid || button->UpdateLight(location);
			}
			return invalid;
		}

		void DashControl::CalculatePattern()
		{
			// Horizontal 
			PointF ^loc = HorizontalSlider->Position;
			if (loc->X > Width)
			{
				loc->X = Width;
			}
			int hCount = safe_cast<int>(Math::Ceiling(loc->X / _blockSize->Width));
			loc->X = hCount * _blockSize->Width;
			HorizontalSlider->Position = loc;
			List<SquareButton^> ^newButtonsH = gcnew List<SquareButton^>();
			int start = 1;
			if (_horizontalButtons != nullptr)
			{
				int minLen = Math::Min(_horizontalButtons->Count, hCount - 1);
				for (int i = 0; i < minLen; i++)
				{
					newButtonsH->Add(_horizontalButtons[i]);
				}
				start = minLen + 1;
			}
			for (int j = start; j < hCount; j++)
			{
				SquareButton ^sq = gcnew SquareButton();
				sq->Bounds = gcnew RectangleF(j * _blockSize->Width, 0, _blockSize->Width, _blockSize->Height);
				sq->ColorDownDark = _buttonDownDarkColor;
				sq->ColorDownLit = _buttonDownLitColor;
				sq->ColorUpDark = _buttonUpDarkColor;
				sq->ColorUpLit = _butttonUpLitColor;
				sq->IsDown = true;
				newButtonsH->Add(sq);
			}
			_horizontalButtons = newButtonsH;


			// Vertical 
			loc = VerticalSlider->Position;
			if (loc->Y > Height)
			{
				loc->Y = Height;
			}
			int vCount = safe_cast<int>(Math::Ceiling(loc->Y / _blockSize->Height));
			loc->Y = (vCount) * _blockSize->Height;
			VerticalSlider->Position = loc;
			List<SquareButton^> ^buttons = gcnew List<SquareButton^>();
			start = 1;
			if (_verticalButtons != nullptr)
			{
				int minLen = Math::Min(_verticalButtons->Count, vCount - 1);
				for (int i = 0; i < minLen; i++)
				{
					buttons->Add(_verticalButtons[i]);
				}
				start = minLen + 1;
			}
			for (int j = start; j < vCount; j++)
			{
				SquareButton ^sq = gcnew SquareButton();
				sq->Bounds = gcnew RectangleF(0, j * _blockSize->Height, _blockSize->Width, _blockSize->Height);
				sq->ColorDownDark = _buttonDownDarkColor;
				sq->ColorDownLit = _buttonDownLitColor;
				sq->ColorUpDark = _buttonUpDarkColor;
				sq->ColorUpLit = _butttonUpLitColor;
				sq->IsDown = true;
				buttons->Add(sq);
			}
			_verticalButtons = buttons;
		}
	}
}
