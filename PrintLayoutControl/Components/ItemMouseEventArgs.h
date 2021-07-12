#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Components { ref class LegendBox; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 12/3/2008 1:56:51 PM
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
using namespace System::Windows::Forms;

namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// ItemMouseEventArgs
		/// </summary>
		public ref class ItemMouseEventArgs : MouseEventArgs
		{
			#pragma region Private Variables

		private:
			LegendBox ^_box;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of an ItemMouseEventArgs
			/// </summary>
			/// <param name="inButton">The Mouse Buttons</param>
			/// <param name="inClicks">The number of clicks</param>
			/// <param name="inX">The X coordinate</param>
			/// <param name="inY">The Y coordinate</param>
			/// <param name="inDelta">The delta of the mouse wheel</param>
			/// <param name="inItemBox">A LegendBox for comparision</param>
		public:
			ItemMouseEventArgs(MouseButtons ^inButton, int inClicks, int inX, int inY, int inDelta, LegendBox ^inItemBox);

			/// <summary>
			/// Creates a new instance of ItemMouseEventArgs from an existing MouseEventArgs.
			/// </summary>
			/// <param name="args">The existing arguments</param>
			/// <param name="inItemBox">A LegendBox for comparison</param>
			ItemMouseEventArgs(MouseEventArgs ^args, LegendBox ^inItemBox);

			#pragma endregion


			#pragma region Properties

			/// <summary>
			/// Gets the item that received the mouse down, plus the various rectangular extents encoded in the various boxes.
			/// </summary>
			property LegendBox ^ItemBox
			{
				LegendBox ^get();
			protected:
				void set(LegendBox ^value);
			}


			#pragma endregion



		};
	}
}
