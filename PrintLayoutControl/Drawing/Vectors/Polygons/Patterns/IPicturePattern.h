#pragma once

#include "IPattern.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class Position2D; } }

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
		/// IPicturePattern
		/// </summary>
		public interface class IPicturePattern : IPattern, IDisposable
		{

			#pragma region Methods


			/// <summary>
			/// Opens the specified image or icon file to a local copy.  Icons are converted into bitmaps.
			/// </summary>
			/// <param name="filename">The string filename to open.</param>
			void Open(String ^filename);


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the angle for the texture in degrees.
			/// </summary>
			property double Angle{double get(); void set(double value);}

			/// <summary>
			/// Gets the string dialog filter that represents the supported picture file formats.
			/// </summary>
			property String ^DialogFilter{String ^get();}

			/// <summary>
			/// Gets or sets the image to use as a repeating texture
			/// </summary>
			property Image ^Picture{Image ^get(); void set(Image ^value);}

			/// <summary>
			/// Gets or sets the picture filename.  Setting this will load the picture.
			/// </summary>
			property String ^PictureFilename{String ^get(); void set(String ^value);}

			/// <summary>
			/// Gets or sets a multiplier that should be multiplied against the width and height of the
			/// picture before it is used as a texture in pixel coordinates.
			/// </summary>
			property Position2D ^Scale{Position2D ^get(); void set(Position2D ^value);}

			/// <summary>
			/// Gets or sets the wrap mode.
			/// </summary>
			property WrapMode ^WrapMode{WrapMode ^get(); void set(WrapMode ^value);}


			#pragma endregion



		};
	}
}
