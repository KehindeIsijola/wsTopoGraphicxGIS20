#pragma once

#include "LayoutElement.h"
#include "C:/TopoGraphicxGIS20/PrintLayoutControl/Layouts/LayoutEnums.h"
#include "/TopoGraphicxGIS20/PrintLayoutControl/Forms/Editors/LayoutMapEditor.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Layout { namespace Elements { ref class LayoutMap; } } }
namespace TopoGraphicxGIS { namespace Layout { ref class LayoutControl; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.Layout.Elements.LayoutScaleBar
// Description:  The scale bar element for use in the TopoGraphicxGIS Layout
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
using namespace System::Drawing::Text;
using namespace System::ComponentModel;
using namespace TopoGraphicxGIS::Forms;

namespace TopoGraphicxGIS
{
	namespace Layout
	{
		namespace Elements
		{
			/// <summary>
			/// A scale bar control that can be linked to a map and provide a dynamic scale bar for the print layout
			/// </summary>
			public ref class LayoutScaleBar : LayoutElement
			{
			private:
				LayoutMap ^_layoutMap;
				Color _color;
				Font ^_font;
				TextRenderingHint _textHint;
				ScaleBarUnits _unit = safe_cast<ScaleBarUnits>(0);
				String ^_unitText;
				int _numBreaks = 0;
				bool _breakBeforeZero = false;
				TopoGraphicxGIS::Layout::LayoutControl ^_layoutControl;

				#pragma region ------------------ Public Properties

				/// <summary>
				/// Gets or sets the Map control that the scale bar uses for measurement decisions
				/// </summary>
			public:
				[Browsable(true), Category("Symbol"), Editor(LayoutMapEditor::typeid, UITypeEditor::typeid)]
				property LayoutMap ^Map
				{
					virtual LayoutMap ^get();
					virtual void set(LayoutMap ^value);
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

				/// <summary>
				/// Gets or sets the number of breaks the scale bar should have
				/// </summary>
				[Browsable(true), Category("Symbol")]
				property int NumberOfBreaks
				{
					int get();
					void set(int value);
				}

				/// <summary>
				/// Gets or sets the unit to use for the scale bar
				/// </summary>
				[Browsable(true), Category("Symbol")]
				property ScaleBarUnits Unit
				{
					ScaleBarUnits get();
					void set(ScaleBarUnits value);
				}

				/// <summary>
				/// Gets or sets a property indicating is break should be present before the 0
				/// </summary>
				[Browsable(true), Category("Symbol")]
				property bool BreakBeforeZero
				{
					bool get();
					void set(bool value);
				}

				/// <summary>
				/// Gets or sets the unit text to display after the scale bar
				/// </summary>
				[Browsable(true), Category("Symbol")]
				property String ^UnitText
				{
					String ^get();
					void set(String ^value);
				}

				/// <summary>
				/// Gets or sets a layout control
				/// </summary>
				[Browsable(false)]
				property TopoGraphicxGIS::Layout::LayoutControl ^LayoutControl
				{
					TopoGraphicxGIS::Layout::LayoutControl ^get();
					void set(TopoGraphicxGIS::Layout::LayoutControl ^value);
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
				LayoutScaleBar();

				/// <summary>
				/// This gets called to instruct the element to draw itself in the appropriate spot of the graphics object
				/// </summary>
				/// <param name="g">The graphics object to draw to</param>
				/// <param name="printing">Boolean, true if printing to an actual print document</param>
				virtual void Draw(Graphics ^g, bool printing) override;

				/// <summary>
				/// Returns the conversion factor between the map units and inches
				/// </summary>
				/// <param name="mapWinUnits">A string represing the MapUnits</param>
				/// <returns>A double representing the conversion factor between MapUnits and inches. If something goes wrong we return 0</returns>
			private:
				static double GetConversionFactor(String ^mapWinUnits);

				#pragma endregion
			};
		}
	}
}
