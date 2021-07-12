#pragma once

using namespace System;

#include "LayoutElement.h"

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.Layout.LayoutRectangle
// Description:  The TopoGraphicxGIS LayoutRectangle element, holds draws text for the layout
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
// ------------------|------------|---------------------------------------------------------------
// Ted Dunsford      | 8/28/2009  | Cleaned up some code formatting using resharper
//********************************************************************************************************

using namespace System::Drawing;
using namespace System::ComponentModel;

namespace TopoGraphicxGIS
{
	namespace Layout
	{
		namespace Elements
		{
			/// <summary>
			/// A control that draws a standard colored rectangle to the print layout
			/// </summary>
			public ref class LayoutRectangle : LayoutElement
			{
			private:
				Color _color;
				Color _backColor;
				float _outlineWidth = 0;

				#pragma region ------------------ Public Properties

				/// <summary>
				/// Gets or sets the font used to draw this text
				/// </summary>
			public:
				[Browsable(true), Category("Symbol")]
				property Color BackColor
				{
					Color get();
					void set(System::Drawing::Color value);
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
				/// Gets or sets the line thickness
				/// </summary>
				[Browsable(true), Category("Symbol")]
				property float OutlineWidth
				{
					float get();
					void set(float value);
				}

				#pragma endregion

				#pragma region ------------------- methods

				/// <summary>
				/// Constructor
				/// </summary>
				LayoutRectangle();

				/// <summary>
				/// This gets called to instruct the element to draw itself in the appropriate spot of the graphics object
				/// </summary>
				/// <param name="g">The graphics object to draw to</param>
				/// <param name="printing">Boolean, true if the drawing is occuring to an actual print document</param>
				virtual void Draw(Graphics ^g, bool printing) override;

				#pragma endregion
			};
		}
	}
}
