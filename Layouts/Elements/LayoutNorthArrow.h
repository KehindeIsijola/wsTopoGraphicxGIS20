#pragma once

using namespace System;

#include "LayoutElement.h"

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.Layout.Elements.LayoutNorthArrow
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
// ------------------|------------|---------------------------------------------------------------
// Ted Dunsford      | 8/28/2009  | Cleaned up some code formatting using resharper
//********************************************************************************************************

using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::ComponentModel;

namespace TopoGraphicxGIS
{
	namespace Layout
	{
		namespace Elements
		{
			/// <summary>
			/// North Arrow control for the Layout
			/// </summary>
			public ref class LayoutNorthArrow : LayoutElement
			{
			private:
				System::Drawing::Color _color;
				TopoGraphicxGIS::Layout::Elements::NorthArrowStyle _northArrowStyle = safe_cast<TopoGraphicxGIS::Layout::Elements::NorthArrowStyle>(0);
				float _rotation = 0;

				#pragma region ------------------ Public Properties

				/// <summary>
				/// Gets or sets the color of the text
				/// </summary>
			public:
				[Browsable(true), Category("Symbol")]
				property Color ^Color
				{
					System::Drawing::Color ^get();
					void set(System::Drawing::Color ^value);
				}

				/// <summary>
				/// Gets or sets the style of the north arrow to draw
				/// </summary>
				[Browsable(true), Category("Symbol")]
				property TopoGraphicxGIS::Layout::Elements::NorthArrowStyle NorthArrowStyle
				{
					TopoGraphicxGIS::Layout::Elements::NorthArrowStyle get();
					void set(TopoGraphicxGIS::Layout::Elements::NorthArrowStyle value);
				}


				/// <summary>
				/// Gets or sets the rotations of the north arrow
				/// </summary>
				[Browsable(true), Category("Symbol")]
				property float Rotation
				{
					float get();
					void set(float value);

				}

				#pragma endregion

				#pragma region ------------------- methods

				/// <summary>
				/// Constructor
				/// </summary>
				[Browsable(true), Category("Symbol")]
				LayoutNorthArrow();

				/// <summary>
				/// This gets called to instruct the element to draw itself in the appropriate spot of the graphics object
				/// </summary>
				/// <param name="g">The graphics object to draw to</param>
				/// <param name="printing">boolean, true if printing to the actual paper/document, false if drawing as a control</param>
				virtual void Draw(Graphics ^g, bool printing) override;

				#pragma endregion
			};

			/// <summary>
			/// An enumeration listing the different built in styles for the north arrow
			/// </summary>
			public enum class NorthArrowStyle
			{
				/// <summary>
				/// A four point triangle with a circle in the middle and the letter N
				/// </summary>
				Default,
				/// <summary>
				/// A black arrow pointing north
				/// </summary>
				BlackArrow,
				/// <summary>
				/// Compas Rose style north arrow
				/// </summary>
				CenterStar,
				/// <summary>
				/// A triangle around the letter N
				/// </summary>
				TriangleN,
				/// <summary>
				/// A triangle with a hat-like adornment
				/// </summary>
				TriangleHat,
				/// <summary>
				/// An arrow with the letter N
				/// </summary>
				ArrowN,
			};
		}
	}
}
