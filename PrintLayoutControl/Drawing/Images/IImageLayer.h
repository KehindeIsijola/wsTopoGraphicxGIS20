#pragma once

#include "../ILayer.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class IImageSymbolizer; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/14/2009 4:29:13 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// IImageLayer
		/// </summary>
		public interface class IImageLayer : ILayer
		{

			/// <summary>
			/// Gets or sets a class that has some basic parameters that control how the image layer
			/// is drawn.
			/// </summary>
			property IImageSymbolizer ^Symbolizer{IImageSymbolizer ^get(); void set(IImageSymbolizer ^value);}

			/// <summary>
			/// Gets or sets the dataset specifically as an IImageData object
			/// </summary>
			property IImageData ^DataSet{IImageData ^get(); void set(IImageData ^value);}

			/// <summary>
			/// Gets or sets the image being drawn by this layer
			/// </summary>
			property IImageData ^Image{IImageData ^get(); void set(IImageData ^value);}

		};
	}
}
