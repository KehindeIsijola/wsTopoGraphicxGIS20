#pragma once

using namespace System;

#include "IPattern.h"
#include "GradientTypes.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/21/2009 2:25:05 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Drawing;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// IGradientPath
		/// </summary>
		public interface class IGradientPattern : IPattern
		{

			#pragma region Methods



			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the angle for the gradient pattern.
			/// </summary>
			property double Angle{double get(); void set(double value);}

			/// <summary>
			/// Gets or sets an array of colors that match the corresponding positions.  The length of
			/// colors and positions should be the same length.
			/// </summary>
			property array<Color^> ^Colors{array<Color^> ^get(); void set(array<Color^> ^value);}

			/// <summary>
			/// The positions as floating point values from 0 to 1 that represent the corresponding location
			/// in the gradient brush pattern.
			/// </summary>
			property array<float> ^Positions{array<float> ^get(); void set(array<float> ^value);}


			/// <summary>
			/// Gets or sets the gradient type
			/// </summary>
			property GradientTypes GradientType{GradientTypes get(); void set(GradientTypes value);}





			#pragma endregion



		};
	}
}
