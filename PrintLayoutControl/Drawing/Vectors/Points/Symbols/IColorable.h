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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/14/2009 9:24:40 AM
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
		/// IColorSymbol
		/// </summary>
		public interface class IColorable
		{

			#pragma region Properties

			/// <summary>
			/// Gets or sets the Color
			/// </summary>
			property Color ^Color{Color ^get(); void set(Color ^value);}

			/// <summary>
			/// Gets or sets the opacity
			/// </summary>
			property float Opacity{float get(); void set(float value);}


			#pragma endregion



		};
	}
}
