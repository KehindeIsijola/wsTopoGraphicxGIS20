#pragma once

#include "IDataProvider.h"

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The core libraries for the TopoGraphicxGIS 6.0 project.
//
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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/23/2008 6:44:01 PM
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
	namespace PluginInterfaces
	{


		/// <summary>
		/// IImageProvider
		/// </summary>
		public interface class IImageDataProvider : IDataProvider
		{

			/// <summary>
			/// Creates a new instance of an Image.
			/// </summary>
			/// <param name="filename">The string filename to use</param>
			/// <param name="width">The integer width in pixels</param>
			/// <param name="height">The integer height in pixels</param>
			/// <param name="inRam">Boolean, true if the entire contents should be stored in memory</param>
			/// <param name="progHandler">A Progress handler to use</param>
			/// <returns>A New IImageData object allowing access to the content of the image</returns>
			IImageData ^Create(String ^filename, int width, int height, bool inRam, IProgressHandler ^progHandler);

			/// <summary>
			/// Opens a new Image with the specified filename
			/// </summary>
			/// <param name="filename">The string file to open</param>
			/// <returns>An IImageData object</returns>
			IImageData ^Open(String ^filename); new



		};
	}
}
