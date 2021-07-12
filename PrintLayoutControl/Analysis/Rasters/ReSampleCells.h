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
// The Initial Developer of this Original Code is Kandasamy Prasanna. Created 9/10/2009 2:59:32 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here).
// -----------------------|------------------------|--------------------------------------------
// Ted Dunsford           |  8/24/2009             |  Cleaned up some formatting issues using re-sharper  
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
		namespace Rasters
		{
			/// <summary>
			/// This class Resmple the given raster cells.
			/// </summary>
			private ref class ReSampleCells
			{
				/// <summary>
				/// This will resample the cells.
				/// If the cell size is zero, this will default to the shorter of the width or height
				/// divided by 256
				/// </summary>
				/// <param name="input1"></param>
				/// <param name="cellHeight">Cell Height</param>
				/// <param name="cellWidth">Cell Width</param>
				/// <param name="destFilename">The destintation file name</param>
				/// <returns>Resampled raster name</returns>
			public:
				static IRaster ^ReSample(IRaster ^input1, double cellHeight, double cellWidth, String ^destFilename);

				/// <summary>
				/// This will resample the cells.
				/// If the cell size is zero, this will default to the shorter of the width or height
				/// divided by 256.
				/// </summary>
				/// <param name="input1">Input Raster.</param>
				/// <param name="cellHeight">New Cell Height or Null.</param>
				/// <param name="cellWidth">New Cell Width or Null.</param>
				/// <param name="destFilename">Output Raster Name.</param>
				/// <param name="progressHandler">An interface for handling the progress messages.</param>
				/// <returns>Resampled raster.</returns>
				static IRaster ^ReSample(IRaster ^input1, double cellHeight, double cellWidth, String ^destFilename, IProgressHandler ^progressHandler);

			};
		}
	}
}
