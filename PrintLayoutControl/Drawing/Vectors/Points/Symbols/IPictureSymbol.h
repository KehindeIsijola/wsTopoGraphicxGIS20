#pragma once

#include "IOutlinedSymbol.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/11/2009 4:28:17 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Drawing;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// IPictureSymbol
		/// </summary>
		public interface class IPictureSymbol : IOutlinedSymbol, IDisposable
		{


			#pragma region Methods



			#pragma endregion

			#pragma region Properties




			/// <summary>
			/// Gets or sets the image to use when the PictureMode is set to Image
			/// </summary>
			property Image ^Image{Image ^get(); void set(Image ^value);}

			/// <summary>
			/// Gets or sets the string filename, if any, associated with the image file.
			/// Setting this will automatically also load the Image.
			/// </summary>
			property String ^ImageFilename{String ^get(); void set(String ^value);}

			/// <summary>
			/// Gets or sets the opacity for this image.  Setting this will automatically change the image in memory.
			/// </summary>
			property float Opacity{float get(); void set(float value);}


			#pragma endregion



		};
	}
}
