#pragma once

#include "Shapefile.h"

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
// The Original Code is TopoGraphicxGIS
//
// The Initial Developer of this Original Code is Ted Dunsford. Created in January, 2008.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Collections::Generic;
using namespace System::IO;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Main;

namespace TopoGraphicxGIS
{
	namespace Data
	{
		/// <summary>
		/// A shapefile class that handles the special case where the datatype is point
		/// </summary>
		public ref class PointShapefile : Shapefile
		{
		private:
			initonly GeometryFactory ^_geometryFactory;

			/// <summary>
			/// Creates a new instance of a PointShapefile for in-ram handling only.
			/// </summary>
		public:
			PointShapefile();

			/// <summary>
			/// Creates a new instance of a PointShapefile that is loaded from the supplied filename.
			/// </summary>
			/// <param name="filename">The string filename of the polygon shapefile to load</param>
			PointShapefile(String ^filename);

			/// <summary>
			/// Opens a shapefile
			/// </summary>
			/// <param name="filename">The string filename of the point shapefile to load</param>
			/// <param name="progressHandler">Any valid implementation of the TopoGraphicxGIS.Main.IProgressHandler</param>
			void Open(String ^filename, IProgressHandler ^progressHandler);



			/// <summary>
			/// Obtains a typed list of ShapefilePoint structures with double values associated with the various coordinates.
			/// </summary>
			/// <param name="filename">A string filename</param>
			/// <param name="progressHandler">A progress indicator</param>
		private:
			void FillPoints(String ^filename, IProgressHandler ^progressHandler);



			/// <summary>
			/// Saves the shapefile to a different filename, but still as a shapefile.  This method does not support saving to 
			/// any other file format.
			/// </summary>
			/// <param name="filename">The string filename to save as</param>
			/// <param name="overwrite">A boolean that is true if the file should be overwritten</param>
		public:
			virtual void SaveAs(String ^filename, bool overwrite) override;





		};
	}
}
