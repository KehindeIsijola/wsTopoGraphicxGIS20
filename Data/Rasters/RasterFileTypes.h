#pragma once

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/23/2008 8:22:45 AM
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
	namespace Data
	{


		/// <summary>
		/// RasterFileTypes
		/// </summary>
		public enum class RasterFileTypes
		{
			/// <summary>
			/// Ascii
			/// </summary>
			ASCII,
			/// <summary>
			/// Binary interlaced Layers
			/// </summary>
			BIL,
			/// <summary>
			/// BGD (Original TopoGraphicxGIS format)
			/// </summary>
			BINARY,
			/// <summary>
			/// DTED
			/// </summary>
			DTED,
			/// <summary>
			/// Wavelet format
			/// </summary>
			ECW,
			/// <summary>
			/// ArcGIS format
			/// </summary>
			ESRI,
			/// <summary>
			/// FLT
			/// </summary>
			FLT,
			/// <summary>
			/// GeoTiff
			/// </summary>
			GeoTiff,
			/// <summary>
			/// SID
			/// </summary>
			MrSID,
			/// <summary>
			/// AUX
			/// </summary>
			PAUX,
			/// <summary>
			/// PCIDsk
			/// </summary>
			PCIDsk,
			/// <summary>
			/// SDTS
			/// </summary>
			SDTS,
			/// <summary>
			/// Custom - specified as string
			/// </summary>
			CUSTOM

		};
	}
}
