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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/2/2009 9:24:33 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Main;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// ColorEM
		/// </summary>
		public ref class ColorEM sealed abstract
		{

			/// <summary>
			/// Creates a color with the same hue and saturation but that is slightly brighter than this color.
			/// </summary>
			/// <param name="self">The starting color</param>
			/// <param name="brightness">The floating point value of brightness to add to this color.
			/// If the combined result is greater than 1, the result will equal one.</param>
			/// <returns>A color lighter than this color</returns>
		public:
			static Color ^Lighter(Color ^self, float brightness);


			/// <summary>
			/// Creates a color with the same hue and saturation but that is slightly darker than this color.
			/// </summary>
			/// <param name="self">The starting color</param>
			/// <param name="brightness">The floating point value of brightness to add to this color.</param>
			/// if the combined result is less than 0, the result will equal 0.
			/// <returns>A color darker than this color.</returns>
			static Color ^Darker(Color ^self, float brightness);

			/// <summary>
			/// Calculates the opacity as a function of the Alpha channel.
			/// </summary>
			/// <param name="self">The color to determine the opacity for</param>
			/// <returns></returns>
			static float GetOpacity(Color ^self);

			/// <summary>
			/// Given a floating point opacity, where 0 is fully transparent and 1 is fully opaque,
			/// this will generate a new color that is the transparent version.
			/// </summary>
			/// <param name="self"></param>
			/// <param name="opacity"></param>
			/// <returns></returns>
			static Color ^ToTransparent(Color ^self, float opacity);

			/// <summary>
			/// Returns an equivalent version of this color that is fully opaque (having an alpha value of 255)
			/// </summary>
			/// <param name="self">The transparent color</param>
			/// <returns>The new Color</returns>
			static Color ^ToOpaque(Color ^self);

			/// <summary>
			/// uses a linear ramp to extrapolate the midpoint between the specified color and the new color
			/// as defined by ARGB values independantly
			/// </summary>
			/// <param name="self">This color</param>
			/// <param name="other">The color to blend with this color</param>
			/// <returns>A color that is midway between this color and the specified color</returns>
			static Color ^BlendWith(Color ^self, Color ^other);

		};
	}
}
