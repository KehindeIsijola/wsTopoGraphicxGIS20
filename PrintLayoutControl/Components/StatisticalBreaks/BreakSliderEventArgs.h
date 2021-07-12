#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Components { ref class BreakSlider; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 9/27/2009 8:41:43 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;


namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// BreakSliderEventArgs
		/// </summary>
		public ref class BreakSliderEventArgs : EventArgs
		{
			#pragma region Private Variables

		private:
			BreakSlider ^_slider;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of BreakSliderEventArgs
			/// </summary>
		public:
			BreakSliderEventArgs(BreakSlider ^slider);

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the protected break slider
			/// </summary>
			property BreakSlider ^Slider
			{
				BreakSlider ^get();
			protected:
				void set(BreakSlider ^value);
			}

			#pragma endregion



		};
	}
}
