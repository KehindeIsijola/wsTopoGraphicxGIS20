#pragma once

#include "IPattern.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/21/2009 9:29:15 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// IHatchPattern
		/// </summary>
		public interface class IHatchPattern : IPattern
		{

			#pragma region Properties

			/// <summary>
			/// Gets or sets the hatch style
			/// </summary>
			property HatchStyle ^HatchStyle{HatchStyle ^get(); void set(HatchStyle ^value);}

			/// <summary>
			/// Gets or sets the fore color of the hatch pattern
			/// </summary>
			property Color ^ForeColor{Color ^get(); void set(Color ^value);}

			/// <summary>
			/// Sets the opacity of this simple pattern by modifying the alpha channel of the fill color.
			/// </summary>
			property float ForeColorOpacity{float get(); void set(float value);}

			/// <summary>
			/// Gets or sets the background color of the hatch pattern
			/// </summary>
			property Color ^BackColor{Color ^get(); void set(Color ^value);}

			/// <summary>
			/// Sets the opacity of this simple pattern by modifying the alpha channel of the fill color.
			/// </summary>
			property float BackColorOpacity{float get(); void set(float value);}

			#pragma endregion

		};
	}
}
