#pragma once

using namespace System;

#include "../ICategory.h"
#include "../GradientModels.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 10/11/2009 12:57:07 PM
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
		/// IColorCategory
		/// </summary>
		public interface class IColorCategory : ICategory
		{


			#pragma region Methods


			/// <summary>
			/// This is primarilly used in the BiValue situation where a color needs to be generated
			/// somewhere between the startvalue and the endvalue.
			/// </summary>
			/// <param name="value">The integer value to be converted into a color from the range on this colorbreak</param>
			/// <returns>A color that is selected from the range values.</returns>
			Color ^CalculateColor(double value);



			#pragma endregion

			#pragma region Properties


			/// <summary>
			/// Gets or sets how the color changes are distributed across the
			/// BiValued range.  If IsBiValue is false, this does nothing.
			/// </summary>
			property GradientModels GradientModel{GradientModels get(); void set(GradientModels value);}

			/// <summary>
			/// Gets or sets the second of two colors to be used.
			/// This is only used for BiValued breaks.  
			/// </summary>
			property Color ^HighColor{Color ^get(); void set(Color ^value);}




			/// <summary>
			/// This not only indicates that there are two values,
			/// but that the values are also different from one another.
			/// </summary>
			property bool IsBiValue{bool get();}

			/// <summary>
			/// Gets or sets the color to be used for this break.  For
			/// BiValued breaks, this only sets one of the colors.  If
			/// this is higher than the high value, both are set to this.
			/// If this equals the high value, IsBiValue will be false.
			/// </summary>
			property Color ^LowColor{Color ^get(); void set(Color ^value);}

			#pragma endregion



		};
	}
}
