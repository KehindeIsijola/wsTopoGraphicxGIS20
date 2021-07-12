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
// The Initial Developer of this Original Code is Ted Dunsford. Created 9/22/2009 9:03:50 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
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
		/// LabelAlignmentButton
		/// </summary>
		public ref class LabelAlignmentButton
		{
			#pragma region Private Variables

		private:
			bool _selected = false;
			bool _highlighted = false;
			Rectangle ^_bounds;
			Color ^_backColor;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of LabelAlignmentButton
			/// </summary>
		public:
			LabelAlignmentButton();

			/// <summary>
			/// Creates a new instance of the button with the specified rectangle as the bounds.
			/// </summary>
			/// <param name="bounds">The bounds relative to the parent client</param>
			/// <param name="backColor">The background color</param>
			LabelAlignmentButton(Rectangle ^bounds, Color ^backColor);

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Instructs this button to draw itself.
			/// </summary>
			/// <param name="g">The graphics surface to draw to.</param>
			void Draw(Graphics ^g);


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the bounds for this button.
			/// </summary>
			property Rectangle ^Bounds
			{
				Rectangle ^get();
				void set(Rectangle ^value);
			}

			/// <summary>
			/// Gets or sets the color used as the background color.
			/// </summary>
			property Color ^BackColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Boolean, true if this button is currently highlighted (mouse over)
			/// </summary>
			property bool Highlighted
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Boolean, true if this button is currently selected
			/// </summary>
			property bool Selected
			{
				bool get();
				void set(bool value);
			}

			#pragma endregion



		};
	}
}
