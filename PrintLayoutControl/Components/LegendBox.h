#pragma once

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 12/3/2008 1:28:26 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// A Legend Box encapsulates the basic drawing information for an item.
		/// This will not capture information about sub-items.
		/// </summary>
		public ref class LegendBox
		{
			#pragma region Private Variables

		private:
			Rectangle ^_bounds;
			ILegendItem ^_item;
			Rectangle ^_checkbox;
			Rectangle ^_expandBox;
			Rectangle ^_textBox;
			Rectangle ^_symbolBox;
			int _indent = 0;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of LegendBox
			/// </summary>
		public:
			LegendBox();

			#pragma endregion

			#pragma region Methods

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the bounds for this LegendBox
			/// </summary>
			property Rectangle ^Bounds
			{
				Rectangle ^get();
				void set(Rectangle ^value);
			}

			/// <summary>
			/// Gets or sets the actual item that this bounds is associated with
			/// </summary>
			property ILegendItem ^Item
			{
				ILegendItem ^get();
				void set(ILegendItem ^value);
			}

			/// <summary>
			/// If this item is in checkbox mode, then this is the physical location of the checkbox
			/// </summary>
			property Rectangle ^CheckBox
			{
				Rectangle ^get();
				void set(Rectangle ^value);
			}

			/// <summary>
			/// IF this item is a groupable item, this is the region for the expanding box for the item
			/// </summary>
			property Rectangle ^ExpandBox
			{
				Rectangle ^get();
				void set(Rectangle ^value);
			}

			/// <summary>
			/// Gets or sets the rectangle that corresponds with text.
			/// </summary>
			property Rectangle ^Textbox
			{
				Rectangle ^get();
				void set(Rectangle ^value);
			}

			/// <summary>
			/// gets or sets the symbol box
			/// </summary>
			property Rectangle ^SymbolBox
			{
				Rectangle ^get();
				void set(Rectangle ^value);
			}

			/// <summary>
			/// Gets or sets the integer number of indentations.  This should be used
			/// in coordination with whatever the indentation amount is for the specific legend.
			/// </summary>
			property int Indent
			{
				int get();
				void set(int value);
			}



			#pragma endregion



		};
	}
}
