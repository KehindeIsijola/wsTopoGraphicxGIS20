#pragma once

using namespace System;

#include "../ILegendItem.h"
#include "../ScaleModes.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/11/2009 12:30:41 PM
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
		/// IFeatureSymbolizer
		/// </summary>
		public interface class IFeatureSymbolizer : ILegendItem
		{

			#pragma region Methods



			/// <summary>
			/// Draws a simple rectangle in the specified location.
			/// </summary>
			/// <param name="g"></param>
			/// <param name="target"></param>
			void Draw(Graphics ^g, Rectangle ^target);


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets a boolean indicating whether or not this specific feature should be drawn.
			/// </summary>
			property bool IsVisible{bool get(); void set(bool value);}

			/// <summary>
			/// Gets or Sets a ScaleModes enumeration that determines whether non-coordinate drawing
			/// properties like width or size use pixels or world coordinates.  If pixels are
			/// specified, a back transform is used to approximate pixel sizes. 
			/// </summary>
			property ScaleModes ScaleMode{ScaleModes get(); void set(ScaleModes value);}

			/// <summary>
			/// Sets the outline, assuming that the symbolizer either supports outlines, or
			/// else by using a second symbol layer.
			/// </summary>
			/// <param name="outlineColor">The color of the outline</param>
			/// <param name="width">The width of the outline in pixels</param>
			void SetOutline(Color ^outlineColor, double width);


			/// <summary>
			/// Gets or sets the smoothing mode to use that controls advanced features like
			/// anti-aliasing.  By default this is set to antialias.
			/// </summary>
			property bool Smoothing{bool get(); void set(bool value);}

			/// <summary>
			/// Gets or sets the graphics unit to work with.
			/// </summary>
			property GraphicsUnit ^Units{GraphicsUnit ^get(); void set(GraphicsUnit ^value);}

			#pragma endregion

		};
	}
}
