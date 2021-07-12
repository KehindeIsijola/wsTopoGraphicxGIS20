#include "CharacterSymbol.h"
#include "SymbolTypes.h"
#include "../../../Size2D.h"
#include "../../../RandomEM.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing::Design;
using namespace TopoGraphicxGIS::Forms;
using namespace TopoGraphicxGIS::Data;
using namespace System::Xml::Serialization;
using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		CharacterSymbol::CharacterSymbol()
		{
			_character = 'A';
			_fontFamilyName = "TopoGraphicxGISSymbols";
			_color = Color->Green;
			_style = FontStyle::Regular;
			Symbol::SymbolType = SymbolTypes::Character;
		}

		CharacterSymbol::CharacterSymbol(Char character)
		{
			_character = character;
			_fontFamilyName = "TopoGraphicxGISSymbols";
			_color = Color->Green;
			_style = FontStyle::Regular;
			Symbol::SymbolType = SymbolTypes::Character;
		}

		CharacterSymbol::CharacterSymbol(Char character, String ^fontFamily)
		{
			_character = character;
			_fontFamilyName = fontFamily;
			_color = Color->Green;
			_style = FontStyle::Regular;
			Symbol::SymbolType = SymbolTypes::Character;
		}

		CharacterSymbol::CharacterSymbol(Char character, String ^fontFamily, Color ^color)
		{
			_character = character;
			_fontFamilyName = fontFamily;
			_color = color;
			_style = FontStyle::Regular;
			Symbol::SymbolType = SymbolTypes::Character;
		}

		CharacterSymbol::CharacterSymbol(Char character, String ^fontFamily, Color ^color, double size)
		{
			_character = character;
			_fontFamilyName = fontFamily;
			_color = color;
			_style = FontStyle::Regular;
			Size = gcnew Size2D(size, size);
			Symbol::SymbolType = SymbolTypes::Character;
		}

		Color ^CharacterSymbol::GetColor()
		{
			return _color;
		}

		void CharacterSymbol::SetColor(Color ^color)
		{
			_color = color;
		}

		IList<CharacterSubsets> ^CharacterSymbol::GetSupportedSubsets()
		{
			List<CharacterSubsets> ^result = gcnew List<CharacterSubsets>();

			PointF ^topLeft = gcnew PointF(0.0F, 0.0F);
			Font ^arialFont = gcnew Font("Arial", 10.0F, FontStyle::Regular, GraphicsUnit::Pixel);
			Font ^testFont = gcnew Font(_fontFamilyName, 10.0F, FontStyle::Regular, GraphicsUnit::Pixel); // ensure it will fit on bitmap

			Bitmap ^empty = gcnew Bitmap(20, 20);
			Graphics ^g = Graphics::FromImage(empty);
			g->DrawString((safe_cast<Char>(1024)).ToString(), arialFont, Brushes::Black, topLeft);
			delete g;
			BitmapGrid ^emptyGrid = gcnew BitmapGrid(empty);


			Array ^subsets = Enum::GetValues(CharacterSubsets::typeid);

			for each (CharacterSubsets code in subsets)
			{
				Char c = safe_cast<Char>(code); // first character of each subset
				Bitmap ^firstChar = gcnew Bitmap(20, 20);
				Graphics ^tg = Graphics::FromImage(firstChar);
				tg->DrawString(c.ToString(), testFont, Brushes::Black, topLeft);
				delete tg;

				// Bitmap grids allow a byte by byte comparison between values
				BitmapGrid ^firstCharGrid = gcnew BitmapGrid(firstChar);
				if (emptyGrid->Matches(firstCharGrid) == false)
				{
					// Since this symbol is different from the default unsuported symbol
					result->Add(code);
				}
				delete firstCharGrid;
			}

			return result;
		}

		void CharacterSymbol::Select()
		{
			_color = Color->Cyan;
		}

		String ^CharacterSymbol::ToString()
		{
			return _character.ToString();
		}

		System::Globalization::UnicodeCategory CharacterSymbol::Category::get()
		{
			return Char::GetUnicodeCategory(_character);
		}

		Char CharacterSymbol::Character::get()
		{
			return _character;
		}

		void CharacterSymbol::Character::set(Char value)
		{
			_character = value;
		}

		Byte CharacterSymbol::CharacterSet::get()
		{
			return safe_cast<Byte>(_character / 256);
		}

		void CharacterSymbol::CharacterSet::set(Byte value)
		{
			int remainder = _character % 256;
			_character = safe_cast<Char>(remainder + value * 256);

		}

		Byte CharacterSymbol::Code::get()
		{
			return safe_cast<Byte>(_character % 256);
		}

		void CharacterSymbol::Code::set(Byte value)
		{
			int set = _character / 256;
			_character = safe_cast<Char>(set * 256 + value);
		}

		Color ^CharacterSymbol::Color::get()
		{
			return _color;
		}

		void CharacterSymbol::Color::set(Color ^value)
		{
			_color = value;
		}

		String ^CharacterSymbol::XmlColor::get()
		{
			return ColorTranslator::ToHtml(_color);
		}

		void CharacterSymbol::XmlColor::set(String ^value)
		{
			_color = ColorTranslator::FromHtml(value);
		}

		String ^CharacterSymbol::FontFamilyName::get()
		{
			return _fontFamilyName;
		}

		void CharacterSymbol::FontFamilyName::set(String ^value)
		{
			_fontFamilyName = value;
		}

		float CharacterSymbol::Opacity::get()
		{
			return _color->A / 255.0F;
		}

		void CharacterSymbol::Opacity::set(float value)
		{
			int alpha = safe_cast<int>(value * 255);
			if (alpha > 255)
			{
				alpha = 255;
			}
			if (alpha < 0)
			{
				alpha = 0;
			}
			if (alpha != _color->A)
			{
				_color = Color->FromArgb(alpha, _color);
			}

		}

		FontStyle ^CharacterSymbol::Style::get()
		{
			return _style;
		}

		void CharacterSymbol::Style::set(FontStyle ^value)
		{
			_style = value;
		}

		void CharacterSymbol::OnDraw(Graphics ^g, double scaleSize)
		{
			//base.OnDraw(g, scaleSize); // handle rotation etc.
			Brush ^b = gcnew SolidBrush(_color);
			String ^txt = gcnew String(gcnew array<Char> {_character});
			float fontPointSize = safe_cast<float>(Size->Height * scaleSize * 72 / g->DpiY); // convert pixels to points
			Font ^fnt = gcnew Font(_fontFamilyName, fontPointSize, _style);
			SizeF ^fSize = g->MeasureString(txt, fnt);
			float x = -fSize->Width / 2;
			float y = -fSize->Height / 2;
			if (fSize->Height > fSize->Width * 5)
			{
				// Defective fonts sometimes are created with a bad height.
				// Use the width instead
				y = -fSize->Width / 2;
			}
			//float x = (float)(-scaleSize * Size.Width / 2);
			//float y = (float)(-scaleSize * Size.Height / 2);
			g->DrawString(txt, fnt, b, gcnew PointF(x,y));
			delete b;

		}

		void CharacterSymbol::OnRandomize(Random ^generator)
		{
			_color = TopoGraphicxGIS::Drawing::RandomEM::NextColor(generator);
			Opacity = TopoGraphicxGIS::Drawing::RandomEM::NextFloat(generator);
			_character = safe_cast<Char>(generator->Next(0, 255));
			_fontFamilyName = FontFamily::Families[generator->Next(0, FontFamily::Families->Length - 1)]->Name;
			_style = TopoGraphicxGIS::Drawing::RandomEM::NextEnum<FontStyle^>(generator);
			Symbol::OnRandomize(generator);
		}
	}
}
