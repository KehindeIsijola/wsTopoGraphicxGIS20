#pragma once
using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Text;
using namespace System::ComponentModel;

#include "LayoutElement.h"

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.Layout
// Description:  The TopoGraphicxGIS LayoutText element, holds draws text for the layout
//
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is TopoGraphicxGIS.dll Version 6.0
//
// The Initial Developer of this Original Code is Brian Marchionni. Created in Jul, 2009.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 

//********************************************************************************************************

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
			/// <summary>
			/// Controls a rectangle 
			/// </summary>
			public ref class LayoutText : LayoutElement
			{
			private:
				String ^_text;
				Font ^_font;
				Color _color;
				TextRenderingHint ^_textHint = TextRenderingHint::SystemDefault;
				ContentAlignment _contentAlignment;

				#pragma region ------------------ Public Properties

				/// <summary>
				/// Gets or sets the text thats drawn in the graphics object
				/// </summary>
			public:
				[Browsable(true), Editor(System::ComponentModel::MultilineStringConverter::typeid, System::Drawing::Design::UITypeEditor::typeid), Category("Symbol")]
				property String ^Text
				{
					String ^get();
					void set(String ^value);
				}

				/// <summary>
				/// Gets or sets the content alignment
				/// </summary>
				[Browsable(true), Category("Symbol")]
				property ContentAlignment ContentAlignment
				{
					System::Drawing::ContentAlignment get();
					void set(System::Drawing::ContentAlignment value);
				}

				/// <summary>
				/// Gets or sets the font used to draw this text
				/// </summary>
				[Browsable(true), Category("Symbol")]
				property Font ^Font
				{
					System::Drawing::Font ^get();
					void set(System::Drawing::Font ^value);
				}

				/// <summary>
				/// Gets or sets the color of the text
				/// </summary>
				[Browsable(true), Category("Symbol")]
				property Color Color
				{
					System::Drawing::Color get();
					void set(System::Drawing::Color value);
				}

				/// <summary>
				/// Gets or sets the hinting used to draw the text
				/// </summary>
				[Browsable(true), Category("Symbol")]
				property TextRenderingHint ^TextHint
				{
					TextRenderingHint ^get();
					void set(TextRenderingHint ^value);
				}

				#pragma endregion

				#pragma region ------------------- methods

				/// <summary>
				/// Constructor
				/// </summary>
				LayoutText();

				/// <summary>
				/// This gets called to instruct the element to draw itself in the appropriate spot of the graphics object
				/// </summary>
				/// <param name="g">The graphics object to draw to</param>
				/// <param name="printing">Boolean, true if printing to the file</param>
				virtual void Draw(Graphics ^g, bool printing) override;

				#pragma endregion
			};
		}
	}
}
