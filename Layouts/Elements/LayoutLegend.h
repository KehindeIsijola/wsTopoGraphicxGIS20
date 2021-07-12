#pragma once

#include "LayoutElement.h"
#include "LayoutMap.h"
#include "../Components/LayoutControl.h"
#include "../LayoutEnums.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Layout { namespace Elements { ref class LayoutMap; } } }
namespace TopoGraphicxGIS { namespace Layout { ref class LayoutControl; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.Layout.Elements.LayoutLegend
// Description:  The Legend element for use in the TopoGraphicxGIS Layout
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
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
//using namespace System::Linq;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Drawing::Design;
using namespace System::Drawing::Text;
using namespace System::ComponentModel;
using namespace TopoGraphicxGIS::Forms;
using namespace TopoGraphicxGIS::Map;
using namespace TopoGraphicxGIS::Drawing;

namespace TopoGraphicxGIS
{
	namespace Layout
	{
		namespace Elements
		{
			/// <summary>
			/// Draws a legend for the layout
			/// </summary>
			public ref class LayoutLegend : LayoutElement
			{
			private:
				LayoutMap ^_layoutMap;
				Color _color;
				Font ^_font;
				TextRenderingHint ^_textHint;
				TopoGraphicxGIS::Layout::LayoutControl ^_layoutControl;
				int _numCol = 0;
				List<IMapLayer^> ^_layers;

				#pragma region ------------------ Public Properties

				/// <summary>
				/// Gets or sets the layoutmap to use to base the legend on
				/// </summary>
			public:
				[Browsable(true), Category("Symbol"), Editor(LayoutMapEditor::typeid, UITypeEditor::typeid)]
				property LayoutMap ^Map
				{
					virtual LayoutMap ^get();
					virtual void set(LayoutMap ^value);
				}

				/// <summary>
				/// Gets or sets the layers to include in the legend
				/// </summary>
				[Browsable(true), Category("Symbol"), Editor(LayoutLayerEditor::typeid, UITypeEditor::typeid)]
				property List<int> ^Layers
				{
					virtual List<int> ^get();
					virtual void set(List<int> ^value);
				}

				/// <summary>
				/// Gets or sets the font used to draw this text
				/// </summary>
				[Browsable(true), Category("Symbol")]
				property Font Font
				{
					virtual System::Drawing::Font get();
					virtual void set(System::Drawing::Font value);
				}

				/// <summary>
				/// Gets or sets the color of the text
				/// </summary>
				[Browsable(true), Category("Symbol")]
				property Color Color
				{
					virtual System::Drawing::Color get();
					virtual void set(System::Drawing::Color value);
				}

				/// <summary>
				/// Gets or sets the number of columns to use when rendering the legend
				/// </summary>
				[Browsable(true), Category("Symbol")]
				property int NumColumns
				{
					virtual int get();
					virtual void set(int value);
				}

				/// <summary>
				/// Gets or sets the hinting used to draw the text
				/// </summary>
				[Browsable(true), Category("Symbol")]
				property TextRenderingHint ^TextHint
				{
					virtual TextRenderingHint ^get();
					virtual void set(TextRenderingHint ^value);
				}

				 /// <summary>
				/// Gets or sets a layout control
				/// </summary>
				[Browsable(false)]
				property TopoGraphicxGIS::Layout::LayoutControl ^LayoutControl
				{
					virtual TopoGraphicxGIS::Layout::LayoutControl ^get();
					virtual void set(TopoGraphicxGIS::Layout::LayoutControl ^value);
				}

				#pragma endregion

				#pragma region ------------------- event handlers

				/// <summary>
				/// Updates the scale bar if the map is deleted
				/// </summary>
			private:
				void LayoutControlElementsChanged(Object ^sender, EventArgs ^e);

				#pragma endregion

			public:
				#pragma region ------------------- methods

				/// <summary>
				/// Constructor
				/// </summary>
				LayoutLegend();

				/// <summary>
				/// This gets called to instruct the element to draw itself in the appropriate spot of the graphics object
				/// </summary>
				/// <param name="g">The graphics object to draw to</param>
				/// <param name="printing">A boolean value indicating if the Draw code is being called to print</param>
				virtual void Draw(Graphics ^g, bool printing) override;

			private:
				void DrawLegendList(Graphics ^g, System::Collections::Generic::IEnumerable<ILegendItem^> ^items, SizeF ^itemSize, int %col, int %row, int %maxCol, int %maxRow);


				void DrawLegendItem(Graphics ^g, ILegendItem ^item, SizeF ^itemSize, int %col, int %row, int %maxCol, int %maxRow);

				#pragma endregion
			};
		}
	}
}
