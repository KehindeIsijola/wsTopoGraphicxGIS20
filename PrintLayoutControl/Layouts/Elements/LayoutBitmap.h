#pragma once

#include "LayoutElement.h"

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.Layout.Elements.LayoutBitmap
// Description:  The TopoGraphicxGIS LayoutBitmap element, holds bitmaps loaded from disk for the layout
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

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Design;
using namespace System::ComponentModel;

namespace TopoGraphicxGIS
{
	namespace Layout
	{
		namespace Elements
		{
			/// <summary>
			/// The layout bitmap provides the ability to add any custom image to the layout
			/// </summary>
			public ref class LayoutBitmap : LayoutElement
			{
			private:
				String ^_filename;
				Bitmap ^_bitmap;
				bool _draft = false;
				bool _preserveAspectRatio = false;

				#pragma region ------------------ Public Properties

				/// <summary>
				/// Preserves the aspect ratio if this boolean is true, otherwise it allows stretching of
				/// the bitmap to occur
				/// </summary>
			public:
				[Browsable(true), Category("Symbol")]
				property bool PreserveAspectRatio
				{
					bool get();
					void set(bool value);
				}

				/// <summary>
				/// Gets or sets the string filename of the bitmap to use
				/// </summary>


//				[Browsable(true), Editor("System.Windows.Forms.Design.FileNameEditor, System.Design", typeof(UITypeEditor)
//				UITypeEditor::typeid), Category("Symbol")]
				property String ^Filename
				{
					String ^get();
					void set(String ^value);
				}

				/// <summary>
				/// Allows for a faster but lower quality bitmap to be rendered to the screen
				/// and a higher quality bitmap to be printed during actual printing.
				/// </summary>
				[Browsable(true), Category("Behavior")]
				property bool Draft
				{
					bool get();
					void set(bool value);
				}

				#pragma endregion

				#pragma region ------------------- methods

				/// <summary>
				/// Constructor
				/// </summary>
				LayoutBitmap();

				/// <summary>
				/// This gets called to instruct the element to draw itself in the appropriate spot of the graphics object
				/// </summary>
				/// <param name="g">The graphics object to draw to</param>
				/// <param name="printing">Boolean, true if this is being drawn to a print document</param>
				virtual void Draw(Graphics ^g, bool printing) override;

				#pragma endregion
			};
		}
	}
}
