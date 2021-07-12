#pragma once

using namespace System;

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/14/2009 11:49:37 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// This represents a single box inside of a symbol size chooser.
		/// </summary>
		public ref class SizeBox
		{
			#pragma region Private Variables

		private:
			Rectangle ^_bounds;
			Size2D ^_size;
			bool _isSelected = false;
			Color ^_backColor;
			Color ^_selectionColor;
			int _roundingRadius = 0;

			#pragma endregion

			#pragma region Constructors



			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// The graphics device and clip rectangle are in the parent coordinates.
			/// </summary>
			/// <param name="g"></param>
			/// <param name="clipRectangle"></param>
			/// <param name="symbol">The symbol to use for drawing.</param>
		public:
			void Draw(Graphics ^g, Rectangle ^clipRectangle, ISymbol ^symbol);

			/// <summary>
			/// This draws the specified symbol using the "Size" property from this box rather than the real size.
			/// The transform has been zeroed on the center of this box.
			/// </summary>
			/// <param name="g"></param>
			/// <param name="symbol"></param>
		protected:
			virtual void OnDrawSymbol(Graphics ^g, ISymbol ^symbol);



			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the base color for the normal background color for this box.
			/// </summary>
		public:
			property Color ^BackColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the rectangular bounds for this size box.
			/// </summary>
			property Rectangle ^Bounds
			{
				Rectangle ^get();
				void set(Rectangle ^value);
			}

			/// <summary>
			/// Gets or sets the size
			/// </summary>
			property Size2D ^Size
			{
				Size2D ^get();
				void set(Size2D ^value);
			}

			/// <summary>
			/// Gets or sets whether or not this item should draw itself as though it has been selected.
			/// </summary>
			property bool IsSelected
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Gets or sets the selection color for this selection.
			/// </summary>
			property Color ^SelectionColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the rouding radius for this box.
			/// </summary>
			property int RoundingRadius
			{
				int get();
				void set(int value);
			}

			#pragma endregion



		};
	}
}
