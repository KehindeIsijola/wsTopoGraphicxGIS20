#pragma once

#include "ICharacterSymbol.h"
#include "Symbol.h"
#include "CharacterSubsets.h"
#include "../../../Category.h"

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The basic module for TopoGraphicxGIS version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from TopoGraphicxGIS.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/2/2009 9:42:03 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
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


		/// <summary>
		/// CharacterSymbol
		/// </summary>
		[Serializable]
		public ref class CharacterSymbol : Symbol, ICharacterSymbol
		{
			#pragma region Private Variables

		private:
			Color ^_color;
			Char _character;
			String ^_fontFamilyName;
			FontStyle ^_style;
			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of CharacterSymbol
			/// </summary>
		public:
			CharacterSymbol();

			/// <summary>
			/// Creates a new instance of CharacterSymbol
			/// </summary>
			/// <param name="character">The character to use for the symbol</param>
			CharacterSymbol(Char character);

			/// <summary>
			/// Creates a new instance of CharacterSymbol
			/// </summary>
			/// <param name="character">The character to use for the symbol</param>
			/// <param name="fontFamily">The font family for the character</param>
			CharacterSymbol(Char character, String ^fontFamily);

			/// <summary>
			/// Creates a new instance of CharacterSymbol
			/// </summary>
			/// <param name="character">The character to use for the symbol</param>
			/// <param name="fontFamily">The font family for the character</param>
			/// <param name="color">The color for the character</param>
			CharacterSymbol(Char character, String ^fontFamily, Color ^color);

			/// <summary>
			/// Creates a new instance of CharacterSymbol
			/// </summary>
			/// <param name="character">The character to use for the symbol</param>
			/// <param name="fontFamily">The font family for the character</param>
			/// <param name="color">The color for the character</param>
			/// <param name="size">The size for the symbol</param>
			CharacterSymbol(Char character, String ^fontFamily, Color ^color, double size);

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Gets the font color of this symbol to represent the color of this symbol
			/// </summary>
			/// <returns>The color of this symbol as a font</returns>
			virtual Color ^GetColor() override;
			/// <summary>
			/// Sets the fill color of this symbol to the specified color
			/// </summary>
			/// <param name="color">The System.Drawing.Color</param>
			virtual void SetColor(Color ^color) override;


			/// <summary>
			/// Because there is no easy range calculation supported in dot net
			/// (as compared to GDI32) that I can find, I assume that the
			/// unsupported values will come back as an open box, or at least
			/// identical in glyph form to a known unsupported like Arial 1024.
			/// (Not to be confused with Arial Unicode MS, which has basically
			/// everything.
			/// </summary>
			/// <returns></returns>
			IList<CharacterSubsets> ^GetSupportedSubsets();


			/// <summary>
			/// Modifies this symbol in a way that is appropriate for indicating a selected symbol.  
			/// This could mean drawing a cyan outline, or changing the color to cyan.
			/// </summary>
			virtual void Select() override;

			/// <summary>
			/// Gets the string equivalent of the specified character code.
			/// </summary>
			/// <returns>A string version of the character</returns>
			virtual String ^ToString() override;


			#pragma endregion

			#pragma region Properties



			/// <summary>
			/// Gets the unicode category for this character.
			/// </summary>
			[XmlIgnore, DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden), Description("Gets the unicode category for this character.")]
			property System::Globalization::UnicodeCategory Category
			{
				virtual System::Globalization::UnicodeCategory get() sealed;
			}

			/// <summary>
			/// Gets or sets the character that this represents.
			/// </summary>
			[Description("Gets or sets the character for this symbol.")]
			[Serialize("Character")]
			property Char Character
			{
				virtual Char get() sealed;
				virtual void set(Char value) sealed;
			}

			/// <summary>
			/// Unicode characters consist of 2 bytes.  This represents the first byte,
			/// which can be thought of as specifying a typeset.
			/// </summary>
			[XmlIgnore, DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden), Description("Gets or sets the upper unicode byte, or character set.")]
			property Byte CharacterSet
			{
				virtual Byte get() sealed;
				virtual void set(Byte value) sealed;
			}

			/// <summary>
			/// Gets or sets the byte code for the lower 256 values.  This represents the
			/// specific character in a given "typeset" range.
			/// </summary>
			[XmlIgnore, DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden), Description("Gets or sets the lower unicode byte or character ASCII code"), Editor(CharacterCodeEditor::typeid, UITypeEditor::typeid)]
			property Byte Code
			{
				virtual Byte get() sealed;
				virtual void set(Byte value) sealed;
			}

			/// <summary>
			/// Gets or sets the color
			/// </summary>
			[XmlIgnore, Description("Gets or sets the color")]
			property Color ^Color
			{
				virtual Color ^get() sealed;
				virtual void set(Color ^value) sealed;
			}
			/// <summary>
			/// Supports serialization even though Colors can't be serialized
			/// </summary>
			[XmlElement("Color"), Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			[Serialize("XmlColor")]
			property String ^XmlColor
			{
				String ^get();
				void set(String ^value);
			}


			/// <summary>
			/// Gets or sets the string font family name to use for this character set.
			/// </summary>
			[Description("Gets or sets the font family name to use when building the font."), Editor(FontFamilyNameEditor::typeid, UITypeEditor::typeid)]
			[Serialize("FontFamilyName")]
			property String ^FontFamilyName
			{
				virtual String ^get() sealed;
				virtual void set(String ^value) sealed;
			}

			/// <summary>
			/// Gets or sets the opacity as a floating point value ranging from 0 to 1, where
			/// 0 is fully transparent and 1 is fully opaque.  This actually adjusts the alpha of the color value.
			/// </summary>
			[Description("Gets or sets the opacity as a floating point value ranging from 0 (transparent) to 1 (opaque)")]
			[Serialize("Opacity")]
			property float Opacity
			{
				virtual float get() sealed;
				virtual void set(float value) sealed;
			}

			/// <summary>
			/// Gets or sets the font style to use for this character layer.
			/// </summary>
			[Description("Gets or sets the font style to use for this character layer.")]
			[Serialize("FontStyle")]
			property FontStyle ^Style
			{
				virtual FontStyle ^get() sealed;
				virtual void set(FontStyle ^value) sealed;
			}




			#pragma endregion

			#pragma region Protected Methods

			/// <summary>
			/// Overrides the default behavior and attempts to draw the specified symbol
			/// </summary>
			/// <param name="g"></param>
			/// <param name="scaleSize"></param>
		protected:
			virtual void OnDraw(Graphics ^g, double scaleSize) override;

			/// <summary>
			/// Extends the randomize code to include the character aspects, creating a random character.
			/// However, since most fonts don't support full unicode values, a character from 0 to 255 is
			/// chosen.
			/// </summary>
			/// <param name="generator">The random class generator</param>
			virtual void OnRandomize(Random ^generator) override;

			#pragma endregion



		};
	}
}
