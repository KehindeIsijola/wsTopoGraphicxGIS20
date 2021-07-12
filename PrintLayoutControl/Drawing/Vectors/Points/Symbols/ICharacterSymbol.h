#pragma once

using namespace System;

#include "IColorable.h"
#include "ISymbol.h"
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
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/2/2009 9:46:34 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Drawing::Design;
using namespace TopoGraphicxGIS::Forms;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// ICharacterSymbol
		/// </summary>
		public interface class ICharacterSymbol : ISymbol, IColorable
		{


			#pragma region Methods



			/// <summary>
			/// Gets the string equivalent of the specified character code.
			/// </summary>
			/// <returns>A string version of the character</returns>
			String ^ToString();

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets the unicode category for this character.
			/// </summary>
			[Description("Gets the unicode category for this character.")]
			property System::Globalization::UnicodeCategory Category{System::Globalization::UnicodeCategory get();}

			/// <summary>
			/// Gets or sets the character that this represents.
			/// </summary>
			[Description("Gets or sets the character for this symbol.")]
			property Char Character{Char get(); void set(Char value);}
			/// <summary>
			/// Unicode characters consist of 2 bytes.  This represents the first byte,
			/// which can be thought of as specifying a typeset.
			/// </summary>
			[Description("Gets or sets the upper unicode byte, or character set.")]
			property Byte CharacterSet{Byte get(); void set(Byte value);}

			/// <summary>
			/// Gets or sets the byte code for the lower 256 values.  This represents the
			/// specific character in a given "typeset" range.
			/// </summary>
			[Description("Gets or sets the lower unicode byte or character ASCII code"), Editor(CharacterCodeEditor::typeid, UITypeEditor::typeid)]
			property Byte Code{Byte get(); void set(Byte value);}



			/// <summary>
			/// Gets or sets the string font family name to use for this character set.
			/// </summary>
			[Description("Gets or sets the font family name to use when building the font."), Editor(FontFamilyNameEditor::typeid, UITypeEditor::typeid)]
			property String ^FontFamilyName{String ^get(); void set(String ^value);}

			/// <summary>
			/// Gets or sets the font style to use for this character layer.
			/// </summary>
			[Description("Gets or sets the font style to use for this character layer.")]
			property FontStyle ^Style{FontStyle ^get(); void set(FontStyle ^value);}




			#pragma endregion



		};
	}
}
