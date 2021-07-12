#pragma once

using namespace System;

#include "IStroke.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/9/2009 3:24:54 PM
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
		/// ISimpleStroke
		/// </summary>
		public interface class ISimpleStroke : IStroke
		{

			#pragma region Properties

			/// <summary>
			/// Gets or sets the color for this drawing layer
			/// </summary>
			property Color ^Color{Color ^get(); void set(Color ^value);}

			/// <summary>
			/// Gets or sets the DashStyle for this stroke.  (Custom is just solid for simple strokes)
			/// </summary>
			property DashStyle ^DashStyle{DashStyle ^get(); void set(DashStyle ^value);}

			/// <summary>
			/// gets or sets the opacity of the color.  1 is fully opaque while 0 is fully transparent.
			/// </summary>
			property float Opacity{float get(); void set(float value);}

			/// <summary>
			/// Gets or sets the width of this line.  In geographic ScaleMode,
			/// this width is the actual geographic width of the line.  In Symbolic scale mode
			/// this is the width of the line in pixels.
			/// </summary>
			property double Width{double get(); void set(double value);}

			#pragma endregion



		};
	}
}
