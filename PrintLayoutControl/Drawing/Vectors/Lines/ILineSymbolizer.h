#pragma once

using namespace System;

#include "../IFeatureSymbolizer.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class IStroke; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/28/2009 2:20:51 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// ILineSymbolizer
		/// </summary>
		[TypeConverter(ExpandableObjectConverter::typeid)]
		public interface class ILineSymbolizer : IFeatureSymbolizer
		{

			#pragma region Methods



			/// <summary>
			/// Sequentially draws all of the strokes using the specified graphics path.
			/// </summary>
			/// <param name="g">The graphics device to draw to</param>
			/// <param name="gp">The graphics path that describes the pathway to draw</param>
			/// <param name="scaleWidth">The double scale width that when multiplied by the width gives a measure in pixels</param>
			void DrawPath(Graphics ^g, GraphicsPath ^gp, double scaleWidth);

			/// <summary>
			/// Gets the color of the top-most stroke.
			/// </summary>
			Color ^GetFillColor();

			/// <summary>
			/// Sets the fill color fo the top-most stroke, and forces the top-most stroke
			/// to be a type of stroke that can accept a fill color if necessary.
			/// </summary>
			/// <param name="fillColor"></param>
			void SetFillColor(Color ^fillColor);


			/// <summary>
			/// This gets the largest width of all the strokes.
			/// Setting this will change the width of all the strokes to the specified width, and is not recommended
			/// if you are using thin lines drawn over thicker lines.
			/// </summary>
			double GetWidth();

			/// <summary>
			/// This forces the width to exist across all the strokes in this symbolizer.
			/// </summary>
			void SetWidth(double width);

			#pragma endregion

			#pragma region Properties





			/// <summary>
			/// Gets or sets the list of strokes that will be combined to make up a single drawing pass for this line.
			/// </summary>
			property IList<IStroke^> ^Strokes{IList<IStroke^> ^get(); void set(IList<IStroke^> ^value);}




			#pragma endregion



		};
	}
}
