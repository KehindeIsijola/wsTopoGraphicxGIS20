#pragma once

//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The basic module for MapWindow version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from MapWindow.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/20/2009 2:59:32 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Drawing::Text;
using namespace MapWindow::Main;
using namespace MapWindow::Data;
using namespace MapWindow::Drawing;
using namespace MapWindow::Geometries;
using namespace MapWindow::Map;

namespace MapWindow
{
	namespace Analysis
	{


		/// <summary>
		/// VectorToRaster uses the help of GDI+ to create a bitmap, draws the features to
		/// the bitmap, and then converts the color coded cells to a raster format.
		/// This is limited to bitmaps that are within the 8,000 x 8,0000 size limits
		/// </summary>
		public ref class VectorToRaster
		{


			/// <summary>
			/// Creates a new raster with the specified cell size.  If the cell size
			/// is zero, this will default to the shorter of the width or height
			/// divided by 256.  If the cell size produces a raster that is greater
			/// than 8,000 pixels in either dimension, it will be re-sized to
			/// create an 8,000 length or width raster.
			/// </summary>
			/// <param name="fs">The featureset to convert to a raster</param>
			/// <param name="cellSize">The double extent of the cell.</param>
			/// <param name="fieldName">The integer field index of the file.</param>
			/// <param name="destFilename">The filename of the raster to create</param>
			/// <returns>IRaster</returns>
		public:
			static IRaster ^ToRaster(IFeatureSet ^fs, double %cellSize, String ^fieldName, String ^destFilename);


			/// <summary>
			/// Creates a new raster with the specified cell size.  If the cell size
			/// is zero, this will default to the shorter of the width or height
			/// divided by 256.  If the cell size produces a raster that is greater
			/// than 8,000 pixels in either dimension, it will be re-sized to
			/// create an 8,000 length or width raster.
			/// </summary>
			/// <param name="fs">The featureset to convert to a raster</param>
			/// <param name="cellSize">The double extent of the cell.</param>
			/// <param name="fieldName">The integer field index of the file.</param>
			/// <param name="destFilename">The filename of the raster to create</param>
			/// <param name="driverCode">The optional GDAL driver code to use if using GDAL 
			/// for a format that is not discernable from the file extension.  An empty string
			///  is usually perfectly acceptable here.</param>
			/// <param name="options">For GDAL rasters, they can be created with optional parameters
			///  passed in as a string array.  In most cases an empty string is perfectly acceptable.</param>
			/// <param name="progressHandler">An interface for handling the progress messages.</param>
			/// <returns>Generates a raster from the vectors.</returns>
			static IRaster ^ToRaster(IFeatureSet ^fs, double %cellSize, String ^fieldName, String ^destFilename, String ^driverCode, array<String^> ^options, IProgressHandler ^progressHandler);

		private:
			static double GetDouble(Object ^val, List<String^> ^failureList);

			static Object ^GetCellValue(int w, int h, int row, int col, MWImageData ^image, Color ^c, Hashtable ^colorTable, List<RcIndex^> ^locations);
		};
	}
}
