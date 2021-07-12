#pragma once

#include "IRaster.h"
#include "Raster.h"
#include "Internal/Generic/Raster.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Data { ref class IntRasterList; } }
namespace TopoGraphicxGIS { namespace Data { ref class IRaster; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/23/2008 10:44:12 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Diagnostics;
using namespace System::Drawing;
using namespace System::Drawing::Imaging;
using namespace System::Runtime::InteropServices;
using namespace TopoGraphicxGIS::Components;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Main;

namespace TopoGraphicxGIS
{
	namespace Data
	{
		/// <summary>
		/// IntRaster
		/// </summary>
		public ref class IntRaster : Raster, IRaster
		{
			#pragma region Private Variables

		private:
			int _intNoDataValue = 0;

			IntRasterList ^_bands;

			#pragma endregion

			#pragma region Fields

			/// <summary>
			/// Direct access to the type specific data member is provided through here.
			/// </summary>
		public:
			array<array<int>^> ^Data;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Constructs a blank instance of the raster.  this should only be used by sub classes.
			/// </summary>
		protected:
			IntRaster();

			/// <summary>
			/// Since no file handling is specified, this will only work for the in-ram raster case.
			/// </summary>
			/// <param name="numRows">The integer number of rows to create</param>
			/// <param name="numColumns">The integer number of columns to create</param>
		public:
			IntRaster(int numRows, int numColumns);

			/// <summary>
			/// Calls the basic setup for the raster
			/// </summary>
		protected:
			void Initialize();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Creates a deep copy of this raster object so that the data values can be manipulated without
			/// interfering with the original raster.
			/// </summary>
			/// <returns></returns>
		public:
			IntRaster ^Copy() new;

			virtual IRaster ^IRaster_Copy() sealed = IRaster::Copy;


			// ------------------------------------------FROM AND TO IN RAM ONLY -----------------
			/// <summary>
			/// This creates a completely new raster from the windowed domain on the original raster.  This new raster
			/// will not have a source file, and values like NumRowsInFile will correspond to the in memory version.
			/// All the values will be copied to the new source file.  InRam must be true at this level.
			/// </summary>
			/// <param name="filename"></param>
			/// <param name="startRow">The 0 based integer index of the top row to copy from this raster.  If this raster is itself a window, 0 represents the startRow from the file.</param>
			/// <param name="endRow">The integer index of the bottom row to copy from this raster.  The largest allowed value is NumRows - 1.</param>
			/// <param name="startColumn">The 0 based integer index of the leftmost column to copy from this raster.  If this raster is a window, 0 represents the startColumn from the file.</param>
			/// <param name="endColumn">The 0 based integer index of the rightmost column to copy from this raster.  The largest allowed value is NumColumns - 1</param>
			/// <param name="copyValues">If this is true, the valeus are saved to the file.  If this is false and the data can be loaded into Ram, no file handling is done.  Otherwise, a file of NoData values is created.</param>
			/// <param name="inRam">Boolean.  If this is true and the window is small enough, a copy of the values will be loaded into memory.</param>
			/// <returns>An implementation of IRaster</returns>
			IRaster ^CopyWindow(String ^filename, int startRow, int endRow, int startColumn, int endColumn, bool copyValues, bool inRam);


			/// <summary>
			/// Create Hillshade of values ranging from 0 to 1, or -1 for no-data regions.  
			/// This should be a little faster since we are accessing the Data field directly instead of working 
			/// through a value parameter.
			/// </summary>
			virtual array<array<float>^> ^CreateHillShade(IShadedRelief ^shadedRelief, IProgressHandler ^progressHandler);


			/// <summary>
			/// Creates a bitmap based on the specified RasterSymbolizer
			/// </summary>
			/// <returns></returns>
			/// <exception cref="TopoGraphicxGIS.Main.NullLogException">rasterSymbolizer cannot be null</exception>
			virtual void DrawToBitmap(IRasterSymbolizer ^rasterSymbolizer, Bitmap ^bitmap, IProgressHandler ^progressHandler);


			/// <summary>
			/// Creates a bitmap using only the colorscheme, even if a hillshade was specified
			/// </summary>
			/// <param name="bitmap">The bitmap to edit.  Ensure that this has been created and saved at least once</param>
			/// <param name="progressHandler">An IProgressHandler</param>
			/// <param name="rasterSymbolizer">The raster symbolizer to use</param>
			/// <exception cref="TopoGraphicxGIS.Main.NullLogException">rasterSymbolizer cannot be null</exception>
			virtual void PaintColorSchemeToBitmap(IRasterSymbolizer ^rasterSymbolizer, Bitmap ^bitmap, IProgressHandler ^progressHandler);


			// ------------------------------------ IN RAM ONLY ------------------------------------------------------------
			/// <summary>
			/// Gets the statistics all the values, but only if this raster is InRam and fully windowed.  Statistics from a file based
			/// raster will require casting to the appropriate file type.
			/// </summary>
			virtual void GetStatistics() override;


			// ----------------------------------- FROM AND TO IN RAM ONLY ---------------------------------
			/// <summary>
			/// This creates an IN MEMORY ONLY window from the in-memory window of this raster.  If, however, the requested range
			/// is outside of what is contained in the in-memory portions of this raster, an appropriate cast
			/// is required to ensure that you have the correct File handling, like a BinaryRaster etc.
			/// </summary>
			/// <param name="startRow">The 0 based integer index of the top row to get from this raster.  If this raster is itself a window, 0 represents the startRow from the file.</param>
			/// <param name="endRow">The integer index of the bottom row to get from this raster.  The largest allowed value is NumRows - 1.</param>
			/// <param name="startColumn">The 0 based integer index of the leftmost column to get from this raster.  If this raster is a window, 0 represents the startColumn from the file.</param>
			/// <param name="endColumn">The 0 based integer index of the rightmost column to get from this raster.  The largest allowed value is NumColumns - 1</param>
			/// <param name="inRam">Boolean.  If this is true and the window is small enough, a copy of the values will be loaded into memory.</param>
			/// <returns>An implementation of IRaster</returns>
			IRaster ^GetWindow(int startRow, int endRow, int startColumn, int endColumn, bool inRam);


			/// <summary>
			/// Obtains only the statistics for the small window specified by startRow, endRow etc.
			/// this only works if the window is also InRam.
			/// </summary>
			void GetWindowStatistics();

			/// <summary>
			/// Retrieves the data from the cell that is closest to the specified coordinates.  This will
			/// return a No-Data value if the specified coordinates are outside of the grid.
			/// </summary>
			/// <param name="x">The longitude or horizontal coordinate</param>
			/// <param name="y">The latitude or vertical coordinate</param>
			/// <returns>The value of type int of the cell that has a center closest to the specified coordinates</returns>
			int GetNearestIntValue(double x, double y);

			/// <summary>
			/// Retrieves the data from the cell that is closest to the specified coordinates.  This will
			/// return a No-Data value if the specified coordintes are outside of the grid.
			/// </summary>
			/// <param name="location">inthe ICoordinate specifying the location to get a value from</param>
			/// <returns>The value of type int of the cell that has a center closest to the specified coordinates</returns>
			int GetNearestIntValue(Coordinate ^location);

			/// <summary>
			/// Read optimization for "not" in ram files.  This only buffers a little bit, and will drastically improve performance, without loading
			/// the whole grid at a time.
			/// </summary>
			/// <param name="row">Specifies the row in the file to read.  This uses the file row index, not any windowed value.</param>
			virtual array<int> ^ReadRow(int row);


			/// <summary>
			/// Retrieves the location from the cell that is closest to the specified coordinates.  This will
			/// do nothing if the specified coordinates are outside of the raster.
			/// </summary>
			/// <param name="x">The longitude or horizontal coordinate</param>
			/// <param name="y">The latitude or vertical coordinate</param>
			/// <param name="value">The value of type int to assign to the nearest cell to the specified coordinates</param>
			void SetNearestIntValue(double x, double y, int value);

			/// <summary>
			/// Retrieves the location from the cell that is closest to the specified coordinates.  This will
			/// do nothing if the specified coordinates are outside of the raster.
			/// </summary>
			/// <param name="location">An ICoordinate specifying the location to get a data value from</param>
			/// <param name="value">The value of type int to assign to the nearest cell to the specified coordinates</param>
			void SetNearestIntValue(Coordinate ^location, int value);

			/// <summary>
			/// This assumes a file has been created already to house the value.
			/// </summary>
			/// <param name="row">The 0 based integer row index for the file to write to.</param>
			/// <param name="column">The 0 based column index for the file to write to.</param>
			/// <param name="value">The actual value to write.</param>
			virtual void WriteValue(int row, int column, int value);

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// This Gets or sets the list of bands in their generic format.
			/// </summary>
			property IList<IRaster^> ^Bands
			{
				virtual IList<IRaster^> ^get() override;
				virtual void set(IList<IRaster^> ^value) override;
			}

			/// <summary>
			/// This gets or sets the type specific version of the bands in this raster.
			/// </summary>
			property IList<IntRaster^> ^IntBands
			{
				IList<IntRaster^> ^get();
				void set(IList<IntRaster^> ^value);
			}

			/// <summary>
			/// Gets or sets the type specific version of the NoDataValue. 
			/// </summary>
			property int IntNoDataValue
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets the NoDataValue.  This is technically an accessor to the NoDataDataValue, which is only visible
			/// once the raster has been cast into the raster of a specific data type.
			/// </summary>
			property double NoDataValue
			{
				virtual double get() override;
				virtual void set(double value) override;
			}

			#pragma endregion
		};
	}
}
