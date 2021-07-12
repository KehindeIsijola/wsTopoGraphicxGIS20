#pragma once

using namespace System;

#include "ISimpleStroke.h"
#include "../../../Enums.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class ILineDecoration; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/9/2009 4:16:29 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Drawing::Drawing2D;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// ICartographicStroke
		/// </summary>
		public interface class ICartographicStroke : ISimpleStroke
		{

			#pragma region Methods


			#pragma endregion

			/// <summary>
			/// Gets or sets the OGC line characteristic that controls how connected segments
			/// are drawn where they come together.
			/// </summary>
			property LineJoinTypes JoinType{LineJoinTypes get(); void set(LineJoinTypes value);}

			/// <summary>
			/// Gets or sets an array of floating point values ranging from 0 to 1 that
			/// indicate the start and end point for where the line should draw.
			/// </summary>
			property array<float> ^CompoundArray{array<float> ^get(); void set(array<float> ^value);}

			/// <summary>
			/// gets or sets the DashCap for both the start and end caps of the dashes
			/// </summary>
			property DashCap ^DashCap{DashCap ^get(); void set(DashCap ^value);}

			/// <summary>
			/// Gets or sets the DashPattern as an array of floating point values from 0 to 1
			/// </summary>
			property array<float> ^DashPattern{array<float> ^get(); void set(array<float> ^value);}



			/// <summary>
			/// Gets or sets the line decoration that describes symbols that should
			/// be drawn along the line as decoration.
			/// </summary>
			property ICopyList<ILineDecoration^> ^Decorations{ICopyList<ILineDecoration^> ^get(); void set(ICopyList<ILineDecoration^> ^value);}

			/// <summary>
			/// Gets or sets the line cap for both the start and end of the line
			/// </summary>
			property LineCap ^EndCap{LineCap ^get(); void set(LineCap ^value);}

			/// <summary>
			/// Gets or sets the line cap for both the start and end of the line
			/// </summary>
			property LineCap ^StartCap{LineCap ^get(); void set(LineCap ^value);}

			/// <summary>
			/// This is a cached version of the horizontal pattern that should appear in the custom dash control.
			/// This is only used if DashStyle is set to custom, and only controls the pattern control,
			/// and does not directly affect the drawing pen.
			/// </summary>
			property array<bool> ^DashButtons{array<bool> ^get(); void set(array<bool> ^value);}

			/// <summary>
			/// This is a cached version of the vertical pattern that should appear in the custom dash control.
			/// This is only used if DashStyle is set to custom, and only controls the pattern control,
			/// and does not directly affect the drawing pen.
			/// </summary>
			property array<bool> ^CompoundButtons{array<bool> ^get(); void set(array<bool> ^value);}

			/// <summary>
			/// Gets or sets the floating poing offset (in pixels) for the line to be drawn to the left of
			/// the original line.  (Internally, this will modify the width and compound array for the 
			/// actual pen being used, as Pens do not support an offset property).
			/// </summary>
			property float Offset{float get(); void set(float value);}


		};
	}
}
