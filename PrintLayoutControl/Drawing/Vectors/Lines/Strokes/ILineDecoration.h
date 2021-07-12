#pragma once

using namespace System;

#include "../../../IDescriptor.h"
#include "../../Points/Symbols/Symbol.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class IPointSymbolizer; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/9/2009 4:53:01 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// LineDecoration
		/// </summary>
		public interface class ILineDecoration : IDescriptor
		{

			#pragma region Methods



			/// <summary>
			/// Given the points on this line decoration, this will cycle through and handle
			/// the drawing as dictated by this decoration.
			/// </summary>
			/// <param name="g"></param>
			/// <param name="path"></param>
			/// <param name="scaleWidth">The double scale width for controling markers</param>
			void Draw(Graphics ^g, GraphicsPath ^path, double scaleWidth);



			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the decorative symbol
			/// </summary>
			property IPointSymbolizer ^Symbol{IPointSymbolizer ^get(); void set(IPointSymbolizer ^value);}

			/// <summary>
			/// Gets or sets a boolean that, if true, flips the first symbol in relation
			/// to the direction of the line.
			/// </summary>
			property bool FlipFirst{bool get(); void set(bool value);}

			/// <summary>
			/// Gets or sets a boolean that, if true, reverses all of the symbols
			/// </summary>
			property bool FlipAll{bool get(); void set(bool value);}

			/// <summary>
			/// Gets or sets a boolean that, if true, will cause the symbol to
			/// be rotated according to the direction of the line.  Arrows
			/// at the ends, for instance, will point along the direction of
			/// the line, regardless of the direction of the line.
			/// </summary>
			property bool RotateWithLine{bool get(); void set(bool value);}

			/// <summary>
			/// Gets or sets the number of symbols that should be drawn on each
			/// line.  (not each segment).
			/// </summary>
			property int NumSymbols{int get(); void set(int value);}

			/// <summary>
			/// Gets or sets the offset distance measured to the left of the line in pixels.
			/// </summary>
			property double Offset{double get(); void set(double value);}


			#pragma endregion



		};
	}
}
