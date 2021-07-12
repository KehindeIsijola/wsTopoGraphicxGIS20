#pragma once

using namespace System;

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/19/2009 3:08:53 PM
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
		/// IOutlined
		/// </summary>
		public interface class IOutlined
		{
			/// <summary>
			/// Gets or sets the outline color that surrounds this specific symbol.
			/// (this will have the same shape as the symbol, but be larger.
			/// </summary>
			property Color ^OutlineColor{Color ^get(); void set(Color ^value);}

			/// <summary>
			/// This redefines the Alpha channel of the color to a floating point opacity
			/// that ranges from 0 to 1.
			/// </summary>
			property float OutlineOpacity{float get(); void set(float value);}

			/// <summary>
			/// Gets or sets the size of the outline beyond the size of this symbol.
			/// </summary>
			property double OutlineWidth{double get(); void set(double value);}

			/// <summary>
			/// Gets or sets the boolean outline
			/// </summary>
			property bool UseOutline{bool get(); void set(bool value);}



		};
	}
}
