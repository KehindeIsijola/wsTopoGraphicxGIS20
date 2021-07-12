#pragma once

#include "../../FloatRaster.h"
#include "../../RasterFileTypes.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/19/2008 10:34:52 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::IO;
using namespace System::Text;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Projections;

namespace TopoGraphicxGIS
{
	namespace Data
	{
		/// <summary>
		/// BinaryFloatRaster
		/// </summary>
		private ref class BinaryFloatRaster : FloatRaster
		{
			#pragma region Private Variables

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a completely empty raster that can be custom configured
			/// </summary>
		public:
			BinaryFloatRaster();


			/// <summary>
			/// Creates a new BinaryIntRaster with the specified rows and columns.
			/// If if the raster is less than 64 Million cells, it will be created only in memory,
			/// and a Save method should be called when ready to save it to a file.  Otherwise, it creates a blank file with
			/// NoData values...which start out as 0.
			/// </summary>
			/// <param name="filename">The filename to write to</param>
			/// <param name="numRows">Integer number of rows</param>
			/// <param name="numColumns">Integer number of columns</param>
			BinaryFloatRaster(String ^filename, int numRows, int numColumns);

			/// <summary>
			/// Creates a new BinaryIntRaster with the specified rows and columns.
			/// If inRam is true and the raster is less than 64 Million cells, it will be created only in memory,
			/// and a Save method should be called when ready to save it to a file.  Otherwise, it creates a blank file with
			/// NoData values.
			/// </summary>
			/// <param name="filename">The filename to write to</param>
			/// <param name="numRows">Integer number of rows</param>
			/// <param name="numColumns">Integer number of columns</param>
			/// <param name="inRam">If this is true and the raster is small enough, it will load this into memory and not save anything to the file.</param>
			BinaryFloatRaster(String ^filename, int numRows, int numColumns, bool inRam);

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Creates a duplicate version of this file.  If copyValues is set to false, then a raster of NoData values is created
			/// that has the same georeferencing information as the source file of this Raster, even if this raster is just a window.
			/// If the specified filename exists, rather than throwing an exception or taking an "overwrite" parameter, this
			/// will throw the FileExists event, and cancel the copy if the cancel argument is set to true.
			/// </summary>
			/// <param name="filename">The string filename specifying where to create the new file.</param>
			/// <param name="copyValues">If this is false, the same size and georeferencing values are used, but they are all set to NoData.</param>
			virtual void Copy(String ^filename, bool copyValues) override;

			/// <summary>
			/// This creates a completely new raster from the windowed domain on the original raster.  This new raster
			/// will have a separate source file, and values like NumRowsInFile will correspond to the newly created file.
			/// All the values will be copied to the new source file.  If inRam = true and the new raster is small enough,
			/// the raster values will be loaded into memory.
			/// </summary>
			/// <param name="filename"></param>
			/// <param name="startRow">The 0 based integer index of the top row to copy from this raster.  If this raster is itself a window, 0 represents the startRow from the file.</param>
			/// <param name="endRow">The integer index of the bottom row to copy from this raster.  The largest allowed value is NumRows - 1.</param>
			/// <param name="startColumn">The 0 based integer index of the leftmost column to copy from this raster.  If this raster is a window, 0 represents the startColumn from the file.</param>
			/// <param name="endColumn">The 0 based integer index of the rightmost column to copy from this raster.  The largest allowed value is NumColumns - 1</param>
			/// <param name="copyValues">If this is true, the valeus are saved to the file.  If this is false and the data can be loaded into Ram, no file handling is done.  Otherwise, a file of NoData values is created.</param>
			/// <param name="inRam">Boolean.  If this is true and the window is small enough, a copy of the values will be loaded into memory.</param>
			/// <returns>An implementation of IRaster</returns>
			IRaster ^CopyWindow(String ^filename, int startRow, int endRow, int startColumn, int endColumn, bool copyValues, bool inRam) new;

			/// <summary>
			/// Gets the statistics for the entire file, not just the window portion specified for this raster.
			/// </summary>
			virtual void GetStatistics() override;

			/// <summary>
			/// This creates a window from this raster.  The window will still save to the same
			/// source file, but only has access to a small window of data, so it can be loaded like a buffer.
			/// The georeferenced extents will be for the new window, not the original raster.  startRow and endRow
			/// will exist in the new raster, however, so that it knows how to copy values back to the original raster.
			/// </summary>
			/// <param name="startRow">The 0 based integer index of the top row to get from this raster.  If this raster is itself a window, 0 represents the startRow from the file.</param>
			/// <param name="endRow">The integer index of the bottom row to get from this raster.  The largest allowed value is NumRows - 1.</param>
			/// <param name="startColumn">The 0 based integer index of the leftmost column to get from this raster.  If this raster is a window, 0 represents the startColumn from the file.</param>
			/// <param name="endColumn">The 0 based integer index of the rightmost column to get from this raster.  The largest allowed value is NumColumns - 1</param>
			/// <param name="inRam">Boolean.  If this is true and the window is small enough, a copy of the values will be loaded into memory.</param>
			/// <returns>An implementation of IRaster</returns>
			IRaster ^GetWindow(int startRow, int endRow, int startColumn, int endColumn, bool inRam) new;


			/// <summary>
			/// Obtains only the statistics for the small window specified by startRow, endRow etc.
			/// </summary>
			void GetWindowStatistics() new;

			/// <summary>
			/// Opens the specified file into this raster.
			/// </summary>
			/// <param name="filename">The string filename to open</param>
			virtual void Open(String ^filename) override;

			/// <summary>
			/// Opens a new instance of the BinaryRaster
			/// </summary>
			/// <param name="filename">The string filename of the raster to open</param>
			/// <param name="inRam">Boolean, if true this will attempt to load all the values into memory</param>
			virtual void Open(String ^filename, bool inRam);

			/// <summary>
			/// This converts this object into a raster defined by the specified window dimensions.
			/// </summary>
			/// <param name="filename">The string filename to open</param>
			/// <param name="startRow">The integer row index to become the first row to load into this raster.</param>
			/// <param name="endRow">The 0 based integer row index to become the last row included in this raster.</param>
			/// <param name="startColumn">The 0 based integer column index for the first column of the raster.</param>
			/// <param name="endColumn">The 0 based integer column index for the last column to include in this raster.</param>
			/// <param name="inRam">Boolean.  If this is true and the window is small enough, this will load the window into ram.</param>
			virtual void OpenWindow(String ^filename, int startRow, int endRow, int startColumn, int endColumn, bool inRam);

			/// <summary>
			/// Copies the contents from the specified sourceRaster into this sourceRaster.  If both rasters are InRam, this does not affect the files.
			/// </summary>
			/// <param name="sourceRaster">The raster of values to paste into this raster.  If the CellWidth and CellHeight values do not match between the files,
			/// an exception will be thrown.  If the sourceRaster overlaps with the edge of this raster, only the intersecting region will be
			/// pasted.</param>
			/// <param name="startRow">Specifies the row in this raster where the top row of the sourceRaster will be pasted </param>
			/// <param name="startColumn">Specifies the column in this raster where the left column of the sourceRaster will be pasted.</param>
			void PasteRaster(IRaster ^sourceRaster, int startRow, int startColumn);

			/// <summary>
			/// Reads the the contents for the "window" specified by the start and end values
			/// for the rows and columns.
			/// </summary>
			void Read();

			/// <summary>
			/// Writes the header, regardless of which subtype of binary raster this is written for
			/// </summary>
			/// <param name="filename">The string filename specifying what file to load</param>
			void ReadHeader(String ^filename);

			/// <summary>
			/// Read optimization for "not" in ram files.  This only buffers a little bit, and will drastically improve performance, without loading
			/// the whole grid at a time.  For an average 3 x 3 filter, you have to read 9 times to write once.  It only makes sense to buffer
			/// values when reading because it takes about the same amount of time to read a whole row as it does to read one value.
			/// </summary>
			/// <param name="row">Specifies the row in the file to read.  This uses the file row index, not any windowed value.</param>
			virtual array<float> ^ReadRow(int row) override;

			/// <summary>
			/// Saves the current memory content to the file.
			/// </summary>
			virtual void Save() override;

			/// <summary>
			/// The string filename where this will begin to write data by clearing the existing file
			/// </summary>
			/// <param name="filename">a filename to write data to</param>
			void WriteHeader(String ^filename);

			/// <summary>
			/// This would be a horrible choice for any kind of serious process, but is provided as 
			/// a way to write values directly to the file.
			/// </summary>
			/// <param name="row">The 0 based integer row index for the file to write to.</param>
			/// <param name="column">The 0 based column index for the file to write to.</param>
			/// <param name="value">The actual value to write.</param>
			virtual void WriteValue(int row, int column, float value) override;

			/// <summary>
			/// If no file exists, this writes the header and no-data values.  If a file exists, it will assume
			/// that data already has been filled in the file and will attempt to insert the data values
			/// as a window into the file.  If you want to create a copy of the file and values, just use
			/// System.IO.File.Copy, it almost certainly would be much more optimized.
			/// </summary>
			/// <param name="filename">The string filename to write values to.</param>
			void Write(String ^filename);

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Returns the size of T in bytes.  This should be overridden, but
			/// exists as a "just-in-case" implementation that works for structs,
			/// but definitely won't work correctly for objects.
			/// </summary>
			property int ByteSize
			{
				virtual int get() override;
			}

			/// <summary>
			/// All the binary rasters use the Binary file type
			/// </summary>
			property RasterFileTypes FileType
			{
				virtual RasterFileTypes get() override;
			}

			/// <summary>
			/// This is always 1 band
			/// </summary>
			property int NumBands
			{
				virtual int get() override;
			}

			/// <summary>
			/// Gets the size of the header.  There is one no-data value in the header.
			/// </summary>
			property int HeaderSize
			{
				virtual int get();
			}

			#pragma endregion
		};
	}
}
