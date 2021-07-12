#pragma once

using namespace System;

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/19/2009 1:16:23 PM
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
		/// ISimplePattern
		/// </summary>
		public interface class ISimplePattern : IPattern
		{


			#pragma region Methods


			#pragma endregion

			#pragma region Properties


			/// <summary>
			/// Gets or sets solid Color used for filling this pattern.
			/// </summary>
			property Color ^FillColor{Color ^get(); void set(Color ^value);}

			/// <summary>
			/// Sets the opacity of this simple pattern by modifying the alpha channel of the fill color.
			/// </summary>
			property float Opacity{float get(); void set(float value);}

			#pragma endregion



		};
	}
}
