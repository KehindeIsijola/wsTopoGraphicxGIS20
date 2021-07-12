#include "LayoutText.h"
#include "../LayoutEnums.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Text;
using namespace System::ComponentModel;
namespace TopoGraphicxGIS
{
	namespace Layout
	{
		namespace Elements
		{

			String ^LayoutText::Text::get()
			{
				return _text;
			}

			void LayoutText::Text::set(String ^value)
			{
				_text = value;
				LayoutElement::UpdateThumbnail();
				LayoutElement::OnInvalidate();
			}

			ContentAlignment LayoutText::ContentAlignment::get()
			{
				return _contentAlignment;
			}

			void LayoutText::ContentAlignment::set(System::Drawing::ContentAlignment value)
			{
				_contentAlignment = value;
				LayoutElement::UpdateThumbnail();
				LayoutElement::OnInvalidate();
			}

			Font ^LayoutText::Font::get()
			{
				return _font;
			}

			void LayoutText::Font::set(System::Drawing::Font ^value)
			{
				_font = value;
				LayoutElement::UpdateThumbnail();
				LayoutElement::OnInvalidate();
			}

			Color LayoutText::Color::get()
			{
				return _color;
			}

			void LayoutText::Color::set(System::Drawing::Color value)
			{
				_color = value;
				LayoutElement::UpdateThumbnail();
				LayoutElement::OnInvalidate();
			}

			TextRenderingHint ^LayoutText::TextHint::get()
			{
				return _textHint;
			}

			void LayoutText::TextHint::set(TextRenderingHint ^value)
			{
				_textHint = value;
				LayoutElement::UpdateThumbnail();
				LayoutElement::OnInvalidate();
			}

			LayoutText::LayoutText()
			{
				Name = "Text Box";
				_font = gcnew System::Drawing::Font("Arial", 10);
				_color = System::Drawing::Color::Black;
				_text = "Text Box";
				_textHint = TextRenderingHint::AntiAliasGridFit;
				ResizeStyle = Layout::ResizeStyle::HandledInternally;
				_contentAlignment = System::Drawing::ContentAlignment::TopLeft;
			}

			void LayoutText::Draw(Graphics ^g, bool printing)
			{
				g->TextRenderingHint = _textHint;
				Brush ^colorBrush = gcnew SolidBrush(_color);
				StringFormat ^sf = StringFormat::GenericDefault;
				sf->Alignment = StringAlignment::Center;
				sf->LineAlignment = StringAlignment::Center;

				switch (_contentAlignment)
				{
				case System::Drawing::ContentAlignment::TopLeft:
						sf->Alignment = StringAlignment::Near;
						sf->LineAlignment = StringAlignment::Near;
						break;
				case System::Drawing::ContentAlignment::TopCenter:
						sf->Alignment = StringAlignment::Center;
						sf->LineAlignment = StringAlignment::Near;
						break;
					case System::Drawing::ContentAlignment::TopRight:
						sf->Alignment = StringAlignment::Far;
						sf->LineAlignment = StringAlignment::Near;
						break;
					case System::Drawing::ContentAlignment::MiddleLeft:
						sf->Alignment = StringAlignment::Near;
						sf->LineAlignment = StringAlignment::Center;
						break;
					case System::Drawing::ContentAlignment::MiddleCenter:
						sf->Alignment = StringAlignment::Center;
						sf->LineAlignment = StringAlignment::Center;
						break;
					case System::Drawing::ContentAlignment::MiddleRight:
						sf->Alignment = StringAlignment::Far;
						sf->LineAlignment = StringAlignment::Center;
						break;
					case System::Drawing::ContentAlignment::BottomLeft:
						sf->Alignment = StringAlignment::Near;
						sf->LineAlignment = StringAlignment::Far;
						break;
					case System::Drawing::ContentAlignment::BottomCenter:
						sf->Alignment = StringAlignment::Center;
						sf->LineAlignment = StringAlignment::Far;
						break;
					case System::Drawing::ContentAlignment::BottomRight:
						sf->Alignment = StringAlignment::Far;
						sf->LineAlignment = StringAlignment::Far;
						break;
				}
				g->DrawString(_text, _font, colorBrush, Rectangle, sf);

				delete sf;
				delete colorBrush;
			}
		}
	}
}
