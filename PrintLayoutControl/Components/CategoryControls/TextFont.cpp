#include "TextFont.h"

using namespace System;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		TextFont::TextFont()
		{
			Configure();
		}

		TextFont::TextFont(float size)
		{
			Configure();
			_size = size;

		}

		TextFont::TextFont(Font ^font, Color ^color)
		{
			Configure();
			_familyName = font->FontFamily->Name;
			_size = font->Size;
			_style = font->Style;
			_color = color;
		}

		TextFont::TextFont(FontFamily ^family, float size, FontStyle ^style, Color ^color)
		{
			Configure();
			_familyName = family->Name;
			_size = size;
			_style = style;
			_color = color;
		}

		void TextFont::Configure()
		{
			// brush
			_color = Color->Black;

			// font
			_familyName = FontFamily::GenericSansSerif->Name;
			_size = 8;
			_style = FontStyle::Regular;

			// format
			StringFormat ^temp = gcnew StringFormat();
			_alignment = temp->Alignment;
			_flags = temp->FormatFlags;
			_lineAlignment = temp->LineAlignment;
			_trimming = temp->Trimming;
			delete temp;
		}

		void TextFont::SetFormat(StringFormat ^format)
		{
			_alignment = format->Alignment;
			_flags = format->FormatFlags;
			_lineAlignment = format->LineAlignment;
			_trimming = format->Trimming;
		}

		void TextFont::SetFont(Font ^font)
		{
			_familyName = font->Name;
			_size = font->Size;
			_style = font->Style;
			_font = font;
			_fontValid = true;
		}

		Font ^TextFont::GetFont()
		{
			Setup(); // in case the font is not yet valid
			return _font;
		}

		void TextFont::Draw(Graphics ^g, String ^text, float x, float y)
		{
			Setup();
			OnDraw(g, text, x, y);

		}

		void TextFont::Draw(Graphics ^g, String ^text, PointF ^location)
		{
			Setup();
			OnDraw(g, text, location->X, location->Y);
		}

		void TextFont::OnDraw(Graphics ^g, String ^text, float x, float y)
		{
			g->DrawString(text, _font, _brush, x, y, _format);
		}

		void TextFont::OnDraw(Graphics ^g, String ^text, RectangleF ^box)
		{
			g->DrawString(text, _font, _brush, box, _format);
		}

		void TextFont::Setup()
		{
			if (!_brushValid || _brush == nullptr)
			{
				if (_brush != nullptr)
				{
					delete _brush;
				}
				_brush = gcnew SolidBrush(_color);
			}
			if (!_fontValid || _font == nullptr)
			{
				if (_font != nullptr)
				{
					delete _font;
				}
				_font = gcnew Font(_familyName, _size, _style);
			}
			if (!_formatValid || _format == nullptr)
			{
				if (_format != nullptr)
				{
					delete _format;
				}
				_format = gcnew StringFormat();
				_format->Alignment = _alignment;
				_format->FormatFlags = _flags;
				_format->LineAlignment = _lineAlignment;
				_format->Trimming = _trimming;
			}
		}

		void TextFont::Draw(Graphics ^g, String ^text, RectangleF ^box)
		{
			Setup();
		}

		StringAlignment ^TextFont::Alignment::get()
		{
			return _alignment;
		}

		void TextFont::Alignment::set(StringAlignment ^value)
		{
			_alignment = value;
			_formatValid = false;
		}

		Color ^TextFont::Color::get()
		{
			return _color;
		}

		void TextFont::Color::set(Color ^value)
		{
			_color = value;
			_brushValid = false;
		}

		String ^TextFont::FamilyName::get()
		{
			return _familyName;
		}

		void TextFont::FamilyName::set(String ^value)
		{
			_familyName = value;
			_fontValid = false;
		}

		StringFormatFlags ^TextFont::FormatFlags::get()
		{
			return _flags;
		}

		void TextFont::FormatFlags::set(StringFormatFlags ^value)
		{
			_flags = value;
			_formatValid = false;
		}

		StringAlignment ^TextFont::LineAlignment::get()
		{
			return _lineAlignment;
		}

		void TextFont::LineAlignment::set(StringAlignment ^value)
		{
			_lineAlignment = value;
			_formatValid = false;
		}

		float TextFont::Size::get()
		{
			return _size;
		}

		void TextFont::Size::set(float value)
		{
			_size = value;
			_fontValid = false;
		}

		FontStyle ^TextFont::Style::get()
		{
			return _style;
		}

		void TextFont::Style::set(FontStyle ^value)
		{
			_style = value;
			_fontValid = false;
		}

		StringTrimming ^TextFont::Trimming::get()
		{
			return _trimming;
		}

		void TextFont::Trimming::set(StringTrimming ^value)
		{
			_trimming = value;
			_formatValid = false;
		}

		TextFont::~TextFont()
		{
			if (_font != nullptr)
			{
				delete _font;
			}
			if (_brush != nullptr)
			{
				delete _brush;
			}
			if (_format != nullptr)
			{
				delete _format;
			}
		}
	}
}
