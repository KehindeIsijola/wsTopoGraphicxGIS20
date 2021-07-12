#include "ThreeColumnHeaderPanel.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace System::Windows::Forms;
using namespace System::ComponentModel;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		ThreeColumnHeaderPanel::ThreeColumnHeaderPanel()
		{

		}

		void ThreeColumnHeaderPanel::DisposeObject(bool disposing)
		{
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
			if (_foreBrush != nullptr)
			{
				delete _foreBrush;
			}
			if (_paddingBrush != nullptr)
			{
				delete _paddingBrush;
			}
			if (_backBrush != nullptr)
			{
				delete _backBrush;
			}
		}

		void ThreeColumnHeaderPanel::AdjustSize()
		{
			if (_autoSizeHeight == false && _autoSizeLeftColumn == false)
			{
				return;
			}
			SizeF ^txtSize = gcnew SizeF(50,20);
			if (_autoSizeHeight == true)
			{
				if (_leftColumnText != nullptr)
				{
					txtSize = this->CreateGraphics().MeasureString(_leftColumnText, Font);
				}
				else if (_middleColumnText != nullptr)
				{
					txtSize = this->CreateGraphics().MeasureString(_middleColumnText, Font);
				}
				else if (_rightColumnText != nullptr)
				{
					txtSize = this->CreateGraphics().MeasureString(_middleColumnText, Font);
				}
				//if (BorderStyle == BorderStyle.Fixed3D)
				//{
				//    txtSize.Height += 4;
				//}
				//else if (BorderStyle == BorderStyle.FixedSingle)
				//{
				//    txtSize.Height += 2;
				//}
				txtSize->Height += _padding * 2 + 4;
				this->Height = Convert::ToInt32(txtSize->Height);
			}

			//if (_autoSizeLeftColumn == true)
			//{
			//    if (_leftColumnText != null)
			//    {
			//        txtSize = this.CreateGraphics().MeasureString(_leftColumnText, Font);
			//        txtSize.Width += _padding * 2 + 4; // use an extra two padding here.
			//        _leftColumnWidth = Convert.ToInt32(txtSize.Width);
			//        AdjustColumnSize();
			//    }

			//}

		}

		void ThreeColumnHeaderPanel::OnPaintBackground(PaintEventArgs ^e)
		{
			// Prevent flickering
		}

		void ThreeColumnHeaderPanel::OnPaint(PaintEventArgs ^e)
		{
			if (_isSuspended == true)
			{
				return;
			}
			Bitmap ^bmp = gcnew Bitmap(ClientRectangle->Width + 1, ClientRectangle->Height + 1);
			Graphics ^backBuffer = Graphics::FromImage(bmp);

			if (_backBrush == nullptr)
			{
				_backBrush = gcnew SolidBrush(this->BackColor);
			}
			if (_backBrush->Color != this->BackColor)
			{
				_backBrush = gcnew SolidBrush(this->BackColor);
			}

			if (_foreBrush == nullptr)
			{
				_foreBrush = gcnew SolidBrush(this->ForeColor);
			}
			if (_foreBrush->Color != this->ForeColor)
			{
				_foreBrush = gcnew SolidBrush(this->ForeColor);
			}

			if (_paddingColor == Color::Transparent)
			{
				_paddingColor = Parent->BackColor;
			}
			if (_paddingBrush == nullptr)
			{
				_paddingBrush = gcnew SolidBrush(_paddingColor);
			}
			if (_paddingColor != _paddingBrush->Color)
			{
				_paddingBrush = gcnew SolidBrush(_paddingColor);
			}

			// Paint the whole rectangle to do the padding
			backBuffer->FillRectangle(_paddingBrush, ClientRectangle);

			int height = ClientRectangle->Height - 1;
			int delta = 1;
			if (BorderStyle == BorderStyle::FixedSingle)
			{
				delta = 2;
			}
			if (BorderStyle == BorderStyle::Fixed3D)
			{
				delta = 4;
			}
			if (height <= 0)
			{
				return;
			}

			RectangleF ^leftBox = gcnew Rectangle(_padding, _padding, _leftColumnWidth - _padding * 2, height - _padding * 2);
			RectangleF ^middleBox = gcnew Rectangle(_leftColumnWidth + _padding, _padding, _middleColumnWidth - _padding * 2 - delta, height - _padding * 2);
			RectangleF ^rightBox = gcnew Rectangle(_leftColumnWidth + _middleColumnWidth + _padding - delta / 2, _padding, _rightColumnWidth - _padding * 2 - delta, height - _padding * 2);

			if (_padding == 0)
			{
				middleBox->X = leftBox->Right;
				middleBox->Width = rightBox->Left - middleBox->X;
			}

			// Painting over individual boxes accomplishes the non-padding background.
			backBuffer->FillRectangle(_backBrush, leftBox);
			backBuffer->FillRectangle(_backBrush, middleBox);
			backBuffer->FillRectangle(_backBrush, rightBox);



			// Draw Text
			if (_textAlignment == HorizontalAlignment->Left)
			{
				backBuffer->DrawString(_leftColumnText, Font, _foreBrush, leftBox);
				backBuffer->DrawString(_middleColumnText, Font, _foreBrush, middleBox);
				backBuffer->DrawString(_rightColumnText, Font, _foreBrush, rightBox);
			}
			else if (_textAlignment == HorizontalAlignment::Center)
			{
				DrawCentered(backBuffer, _leftColumnText, leftBox);
				backBuffer->ResetClip();
				DrawCentered(backBuffer, _middleColumnText, middleBox);
				backBuffer->ResetClip();
				DrawCentered(backBuffer, _rightColumnText, rightBox);
				backBuffer->ResetClip();
			}
			else
			{
				DrawRight(backBuffer, _leftColumnText, leftBox);
				backBuffer->ResetClip();
				DrawRight(backBuffer, _middleColumnText, middleBox);
				backBuffer->ResetClip();
				DrawRight(backBuffer, _rightColumnText, rightBox);
				backBuffer->ResetClip();
			}

			if (_borderVisible == true)
			{
				backBuffer->DrawRectangle(Pens::Black, leftBox->X, leftBox->Y, leftBox->Width, leftBox->Height);
				backBuffer->DrawRectangle(Pens::Black, middleBox->X, middleBox->Y, middleBox->Width, middleBox->Height);
				backBuffer->DrawRectangle(Pens::Black, rightBox->X, rightBox->Y, rightBox->Width, rightBox->Height);
			}

			e->Graphics.DrawImage(bmp, 0.0F, 0.0F);
			delete backBuffer;

		}

		void ThreeColumnHeaderPanel::DrawCentered(Graphics ^g, String ^text, RectangleF ^box)
		{
			g->SetClip(box);
			SizeF ^txt = g->MeasureString(text, Font);
			float x = box->X + box->Width / 2 - txt->Width / 2;
			g->DrawString(text, Font, _foreBrush, gcnew PointF(x, box->Y));
		}

		void ThreeColumnHeaderPanel::DrawRight(Graphics ^g, String ^text, RectangleF ^box)
		{
			g->SetClip(box);
			SizeF ^txt = g->MeasureString(text, Font);
			float x = box->X + box->Width - txt->Width;
			g->DrawString(text, Font, _foreBrush, gcnew PointF(x, box->Y));
		}

		void ThreeColumnHeaderPanel::OnResize(EventArgs ^eventargs)
		{
			  Panel::OnResize(eventargs);
			 AdjustColumnSize();
		}

		void ThreeColumnHeaderPanel::AdjustColumnSize()
		{
			if (_autoSizeLeftColumn == true)
			{
				_middleColumnWidth = (this->Width - _leftColumnWidth) / 2;
				_rightColumnWidth = _middleColumnWidth;
			}
		}

		void ThreeColumnHeaderPanel::ResumeLayout()
		{
			_isSuspended = false;
		}

		void ThreeColumnHeaderPanel::SuspendLayout()
		{
			_isSuspended = true;

		}

		bool ThreeColumnHeaderPanel::BorderVisible::get()
		{
			return _borderVisible;
		}

		void ThreeColumnHeaderPanel::BorderVisible::set(bool value)
		{
			_borderVisible = value;
			Refresh();
		}

		String ^ThreeColumnHeaderPanel::LeftColumnText::get()
		{
			return _leftColumnText;
		}

		void ThreeColumnHeaderPanel::LeftColumnText::set(String ^value)
		{
			_leftColumnText = value;
			AdjustSize();
			Refresh();
		}

		int ThreeColumnHeaderPanel::LeftColumnWidth::get()
		{
			return _leftColumnWidth;
		}

		void ThreeColumnHeaderPanel::LeftColumnWidth::set(int value)
		{
			_leftColumnWidth = value;
			AdjustColumnSize();
			Refresh();
		}

		bool ThreeColumnHeaderPanel::AutoSizeLeftColumn::get()
		{
			return _autoSizeLeftColumn;
		}

		void ThreeColumnHeaderPanel::AutoSizeLeftColumn::set(bool value)
		{
			_autoSizeLeftColumn = value;
			AdjustSize();
			Refresh();
		}

		bool ThreeColumnHeaderPanel::AutoSizeHeight::get()
		{
			return _autoSizeHeight;
		}

		void ThreeColumnHeaderPanel::AutoSizeHeight::set(bool value)
		{
			_autoSizeHeight = value;
			AdjustSize();
			Refresh();
		}

		Font ^ThreeColumnHeaderPanel::Font::get()
		{
			return Panel::Font;
		}

		void ThreeColumnHeaderPanel::Font::set(Font ^value)
		{
			Panel::Font = value;
			AdjustSize();
			Refresh();
		}

		String ^ThreeColumnHeaderPanel::MiddleColumnText::get()
		{
			return _middleColumnText;
		}

		void ThreeColumnHeaderPanel::MiddleColumnText::set(String ^value)
		{
			_middleColumnText = value;
			AdjustSize();
			Refresh();
		}

		int ThreeColumnHeaderPanel::MiddleColumnWidth::get()
		{
			return _middleColumnWidth;
		}

		void ThreeColumnHeaderPanel::MiddleColumnWidth::set(int value)
		{
			_middleColumnWidth = value;
			Refresh();
		}

		int ThreeColumnHeaderPanel::CellPadding::get()
		{
			return _padding;
		}

		void ThreeColumnHeaderPanel::CellPadding::set(int value)
		{
			_padding = value;
			AdjustSize();
			Refresh();
		}

		Color ^ThreeColumnHeaderPanel::PaddingColor::get()
		{
			return _paddingColor;
		}

		void ThreeColumnHeaderPanel::PaddingColor::set(Color ^value)
		{
			_paddingColor = value;
			_paddingBrush = gcnew SolidBrush(_paddingColor);
			Refresh();
		}

		String ^ThreeColumnHeaderPanel::RightColumnText::get()
		{
			return _rightColumnText;
		}

		void ThreeColumnHeaderPanel::RightColumnText::set(String ^value)
		{
			_rightColumnText = value;
			AdjustSize();
			Refresh();
		}

		int ThreeColumnHeaderPanel::RightColumnWidth::get()
		{
			return _rightColumnWidth;
		}

		void ThreeColumnHeaderPanel::RightColumnWidth::set(int value)
		{
			_rightColumnWidth = value;
			Refresh();
		}

		HorizontalAlignment ^ThreeColumnHeaderPanel::TextAlignment::get()
		{
			return _textAlignment;
		}

		void ThreeColumnHeaderPanel::TextAlignment::set(HorizontalAlignment ^value)
		{
			_textAlignment = value;
			Refresh();
		}

		bool ThreeColumnHeaderPanel::AutoScroll::get()
		{
			return Panel::AutoScroll;
		}

		void ThreeColumnHeaderPanel::AutoScroll::set(bool value)
		{
			Panel::AutoScroll = value;
		}

		System::Drawing::Point ^ThreeColumnHeaderPanel::AutoScrollOffset::get()
		{
			return Panel::AutoScrollOffset;
		}

		void ThreeColumnHeaderPanel::AutoScrollOffset::set(System::Drawing::Point ^value)
		{
			Panel::AutoScrollOffset = value;
		}

		bool ThreeColumnHeaderPanel::AllowDrop::get()
		{
			return Panel::AllowDrop;
		}

		void ThreeColumnHeaderPanel::AllowDrop::set(bool value)
		{
			Panel::AllowDrop = value;
		}

		bool ThreeColumnHeaderPanel::AutoSize::get()
		{
			return Panel::AutoSize;
		}

		void ThreeColumnHeaderPanel::AutoSize::set(bool value)
		{
			Panel::AutoSize = value;
		}

		AutoSizeMode ^ThreeColumnHeaderPanel::AutoSizeMode::get()
		{
			return Panel::AutoSizeMode;
		}

		void ThreeColumnHeaderPanel::AutoSizeMode::set(AutoSizeMode ^value)
		{
			Panel::AutoSizeMode = value;
		}

		Image ^ThreeColumnHeaderPanel::BackgroundImage::get()
		{
			return Panel::BackgroundImage;
		}

		void ThreeColumnHeaderPanel::BackgroundImage::set(Image ^value)
		{
			Panel::BackgroundImage = value;
		}

		ImageLayout ^ThreeColumnHeaderPanel::BackgroundImageLayout::get()
		{
			return Panel::BackgroundImageLayout;
		}

		void ThreeColumnHeaderPanel::BackgroundImageLayout::set(ImageLayout ^value)
		{
			Panel::BackgroundImageLayout = value;
		}

		BindingContext ^ThreeColumnHeaderPanel::BindingContext::get()
		{
			return Panel::BindingContext;
		}

		void ThreeColumnHeaderPanel::BindingContext::set(BindingContext ^value)
		{
			Panel::BindingContext = value;
		}

		System::Windows::Forms::Layout::LayoutEngine ^ThreeColumnHeaderPanel::LayoutEngine::get()
		{
			return Panel::LayoutEngine;
		}

		Size ^ThreeColumnHeaderPanel::MaximumSize::get()
		{
			return Panel::MaximumSize;
		}

		void ThreeColumnHeaderPanel::MaximumSize::set(Size ^value)
		{
			Panel::MaximumSize = value;
		}

		Size ^ThreeColumnHeaderPanel::MinimumSize::get()
		{
			return Panel::MinimumSize;
		}

		void ThreeColumnHeaderPanel::MinimumSize::set(Size ^value)
		{
			Panel::MinimumSize = value;
		}

		RightToLeft ^ThreeColumnHeaderPanel::RightToLeft::get()
		{
			return Panel::RightToLeft;
		}

		void ThreeColumnHeaderPanel::RightToLeft::set(RightToLeft ^value)
		{
			Panel::RightToLeft = value;
		}

		String ^ThreeColumnHeaderPanel::Text::get()
		{
			return Panel::Text;
		}

		void ThreeColumnHeaderPanel::Text::set(String ^value)
		{
			Panel::Text = value;
		}
	}
}
