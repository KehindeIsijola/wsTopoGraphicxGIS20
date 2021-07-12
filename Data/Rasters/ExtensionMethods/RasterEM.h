#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Data { ref class IRaster; } }
namespace TopoGraphicxGIS { namespace Data { ref class RcIndex; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/12/2009 5:30:52 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Main;

namespace TopoGraphicxGIS
{
	namespace Data
	{


		/// <summary>
		/// A new model, now that we support 3.5 framework and extension methods that are essentially
		/// derived characteristics away from the IRaster interface, essentially reducing it
		/// to the simplest interface possible for future implementers, while extending the most
		/// easy-to-find functionality to the users.
		/// </summary>
		public ref class RasterEM sealed abstract
		{

			#pragma region Methods



			#pragma region GeoReference

			/// <summary>
			/// This doesn't change the data, but instead performs a translation where the upper left coordinate
			/// is specified in world coordinates.
			/// </summary>
			/// <param name="raster">Moves this raster so that the upper left coordinate will match the specified position.  The skew and cellsize will remain unaltered</param>
			/// <param name="position">The location to move the upper left corner of the raster to in world coordinates.</param>
		public:
			static void MoveTo(IRaster ^raster, Coordinate ^position);


			/// <summary>
			/// Rotates the geospatial reference points for this image by rotating the affine coordinates.
			/// The center for this rotation will be the center of the image.
			/// </summary>
			/// <param name="raster">The raster to rotate</param>
			/// <param name="degrees">The angle in degrees to rotate the image counter clockwise.</param>
			static void Rotate(IRaster ^raster, float degrees);
			/// <summary>
			/// Rotates the geospatial reference points for this image by rotating the affine coordinates.
			/// The center for this rotation will be the center of the image.
			/// </summary>
			/// <param name="raster">The raster to rotate about the specified coordinate</param>
			/// <param name="degrees">The angle in degrees to rotate the image counterclockwise.</param>
			/// <param name="center">The point that marks the center of the desired rotation in geographic coordiantes.</param>
			static void RotateAt(IRaster ^raster, float degrees, Coordinate ^center);


			/// <summary>
			/// This method uses a matrix transform to adjust the scale.  The precision of using
			/// a System.Drawing.Drawing2D transform is float precision, so some accuracy may be lost.
			/// </summary>
			/// <param name="raster">The raster to apply the scale transform to</param>
			/// <param name="scaleX">The multiplier to adjust the geographic extents of the raster in the X direction</param>
			/// <param name="scaleY">The multiplier to adjust the geographic extents of the raster in the Y direction</param>
			static void Scale(IRaster ^raster, float scaleX, float scaleY);


			/// <summary>
			/// This method uses a matrix transform to adjust the shear.  The precision of using
			/// a System.Drawing.Drawing2D transform is float precision, so some accuracy may be lost.
			/// </summary>
			/// <param name="raster">The raster to apply the transform to</param>
			/// <param name="shearX">The floating point horizontal shear factor</param>
			/// <param name="shearY">The floating ponit vertical shear factor</param>
			static void Shear(IRaster ^raster, float shearX, float shearY);

			/// <summary>
			/// Applies a translation transform to the georeferenced coordinates on this raster.
			/// </summary>
			/// <param name="raster">The raster to apply the translation to</param>
			/// <param name="shift">An ICoordinate with shear values</param>
			static void Translate(IRaster ^raster, Coordinate ^shift);

			#pragma endregion


			#pragma region Nearest Values

			/// <summary>
			/// Retrieves the data from the cell that is closest to the specified coordinates.  This will
			/// return a No-Data value if the specified coordintes are outside of the grid.
			/// </summary>
			/// <param name="raster">The raster to get the value from</param>
			/// <param name="location">A valid implementation of Icoordinate specifying the geographic location.</param>
			/// <returns>The value of type T of the cell that has a center closest to the specified coordinates</returns>
			static double GetNearestValue(IRaster ^raster, Coordinate ^location);

			/// <summary>
			/// Retrieves the data from the cell that is closest to the specified coordinates.  This will
			/// return a No-Data value if the specified coordintes are outside of the grid.
			/// </summary>
			/// <param name="raster">The raster to get the value from</param>
			/// <param name="x">The longitude or horizontal coordinate</param>
			/// <param name="y">The latitude or vertical coordinate</param>
			/// <returns>The double value of the cell that has a center closest to the specified coordinates</returns>
			static double GetNearestValue(IRaster ^raster, double x, double y);

			/// <summary>
			/// Retrieves the location from the cell that is closest to the specified coordinates.  This will
			/// do nothing if the specified coordinates are outside of the raster.
			/// </summary>
			/// <param name="raster">The IRaster to set the value for</param>
			/// <param name="x">The longitude or horizontal coordinate</param>
			/// <param name="y">The latitude or vertical coordinate</param>
			/// <param name="value">The value to assign to the nearest cell to the specified location</param>
			static void SetNearestValue(IRaster ^raster, double x, double y, double value);

			/// <summary>
			/// Retrieves the location from the cell that is closest to the specified coordinates.  This will
			/// do nothing if the specified coordinates are outside of the raster.
			/// </summary>
			/// <param name="raster">The IRaster to set the value for</param>
			/// <param name="location">An Icoordinate specifying the location</param>
			/// <param name="value">The value to assign to the nearest cell to the specified location</param>
			static void SetNearestValue(IRaster ^raster, Coordinate ^location, double value);

			#pragma endregion

			#pragma region Projection


			/// <summary>
			/// Extends the IRaster interface to return the coordinate of the center of a row column position.
			/// </summary>
			/// <param name="raster">The raster interface to extend</param>
			/// <param name="position">The zero based integer index of the row and column of the cell to locate</param>
			/// <returns>The geographic location of the center of the specified cell</returns>
			static Coordinate ^CellToProj(IRaster ^raster, RcIndex position);

			/// <summary>
			/// Extends the IRaster interface to return the coordinate of the center of a row column position.
			/// </summary>
			/// <param name="raster">The raster interface to extend</param>
			/// <param name="col">The zero based integer index of the column of the cell to locate</param>
			/// <param name="row">The zero based integer index of the row of the cell to locate</param>
			/// <returns>The geographic location of the center of the specified cell</returns>
			static Coordinate ^CellToProj(IRaster ^raster, int row, int col);

			/// <summary>
			/// Extends the IRaster interface to return the zero based integer row and column indices
			/// </summary>
			/// <param name="raster">The raster interface to extend</param>
			/// <param name="location">The geographic coordinate describing the latitude and longitude</param>
			/// <returns>The RcIndex that describes the zero based integer row and column indices</returns>
			static RcIndex ProjToCell(IRaster ^raster, Coordinate ^location);

			/// <summary>
			/// Extends the IRaster interface to return the zero based integer row and column indices
			/// </summary>
			/// <param name="raster">The raster interface to extend</param>
			/// <param name="x">A double precision floating point describing the longitude</param>
			/// <param name="y">A double precision floating point describing the latitude</param>
			/// <returns>The RcIndex that describes the zero based integer row and column indices</returns>
			static RcIndex ProjToCell(IRaster ^raster, double x, double y);


			#pragma endregion

			#pragma region Statistics



			#pragma endregion

			#pragma region Symbology

			/// <summary>
			/// Create Hillshade of values ranging from 0 to 1, or -1 for no-data regions.
			/// This uses the progress handler defined on this raster.
			/// </summary>
			/// <param name="raster">The raster to create hillshade information for</param>
			/// <param name="shadedRelief">An implementation of IShadedRelief describing how the hillshade should be created.</param>
			static array<array<float>^> ^CreateHillShade(IRaster ^raster, IShadedRelief ^shadedRelief);

			/// <summary>
			/// Create Hillshade of values ranging from 0 to 1, or -1 for no-data regions.  
			/// This should be a little faster since we are accessing the Data field directly instead of working 
			/// through a value parameter.
			/// </summary>
			/// <param name="raster">The raster to create the hillshade from.</param>
			/// <param name="shadedRelief">An implementation of IShadedRelief describing how the hillshade should be created.</param>
			/// <param name="progressHandler">An implementation of IProgressHandler for progress messages</param>
			static array<array<float>^> ^CreateHillShade(IRaster ^raster, IShadedRelief ^shadedRelief, IProgressHandler ^progressHandler);


			/// <summary>
			/// Creates a bitmap from this raster using the specified rasterSymbolizer
			/// </summary>
			/// <param name="raster">The raster to draw to the bitmap based on the layout specified in the rasterSymbolizer</param>
			/// <param name="rasterSymbolizer">The raster symbolizer to use for assigning colors</param>
			/// <param name="bitmap">This must be an Format32bbpArgb bitmap that has already been saved to a file so that it exists.</param>
			/// <returns>A System.Drawing.Bitmap if the operation was successful or null.</returns>
			/// <exception cref="TopoGraphicxGIS.Main.NullLogException">rasterSymbolizer cannot be null</exception>
			static void DrawToBitmap(IRaster ^raster, IRasterSymbolizer ^rasterSymbolizer, Bitmap ^bitmap);

			/// <summary>
			/// Creates a bitmap from this raster using the specified rasterSymbolizer
			/// </summary>
			/// <param name="raster">The raster to draw to a bitmap</param>
			/// <param name="rasterSymbolizer">The raster symbolizer to use for assigning colors</param>
			/// <param name="bitmap">This must be an Format32bbpArgb bitmap that has already been saved to a file so that it exists.</param>
			/// <param name="progressHandler">The progress handler to use.</param>
			/// <returns>A System.Drawing.Bitmap if the operation was successful or null.</returns>
			/// <exception cref="TopoGraphicxGIS.Main.NullLogException">rasterSymbolizer cannot be null</exception>
			static void DrawToBitmap(IRaster ^raster, IRasterSymbolizer ^rasterSymbolizer, Bitmap ^bitmap, IProgressHandler ^progressHandler);


			/// <summary>
			/// Creates a bitmap using only the colorscheme, even if a hillshade was specified
			/// </summary>
			/// <param name="raster">The Raster containing values that need to be drawn to the bitmap as a color scheme.</param>
			/// <param name="bitmap">The bitmap to edit.  Ensure that this has been created and saved at least once</param>
			/// <param name="progressHandler">An IProgressHandler</param>
			/// <param name="rasterSymbolizer">The raster symbolizer to use</param>
			/// <exception cref="TopoGraphicxGIS.Main.NullLogException">rasterSymbolizer cannot be null</exception>
			static void PaintColorSchemeToBitmap(IRaster ^raster, IRasterSymbolizer ^rasterSymbolizer, Bitmap ^bitmap, IProgressHandler ^progressHandler);

			#pragma endregion

			#pragma region Unique Values

			/// <summary>
			/// Obtains a list of unique values from the grid.
			/// </summary>
			/// <param name="raster">The IRaster to obtain unique values for</param>
			/// <returns>A list of double values, where no value is repeated.</returns>
			static List<double> ^GetUniqueValues(IRaster ^raster);

			/// <summary>
			/// Obtains a list of unique values.  If there are more than maxCount values, the process stops and overMaxCount is set to true.
			/// </summary>
			/// <param name="raster">the raster to obtain the unique values from.</param>
			/// <param name="maxCount">An integer specifying the maximum number of values to add to the list of unique values</param>
			/// <param name="overMaxCount">A boolean that will be true if the process was halted prematurely.</param>
			/// <returns>A list of doubles representing the independant values.</returns>
			static List<double> ^GetUniqueValues(IRaster ^raster, int maxCount, [System::Runtime::InteropServices::Out] bool %overMaxCount);

			/// <summary>
			/// This will sample randomly from the raster, preventing duplicates.
			/// If the sampleSize is larger than this raster, this returns all of the
			/// values from the raster.
			/// </summary>
			/// <param name="raster"></param>
			/// <param name="sampleSize"></param>
			/// <returns></returns>
			static List<double> ^GetRandomValues(IRaster ^raster, int sampleSize);

			#pragma endregion


			/// <summary>
			/// Gets a boolean that is true if the Window extents contain are all the information for the raster.
			/// In otherwords, StartRow = StartColumn = 0, EndRow = NumRowsInFile - 1, and EndColumn = NumColumnsInFile - 1
			/// </summary>
			static bool IsFullyWindowed(IRaster ^raster);

			#pragma endregion

			#pragma region Properties



			#pragma endregion



		};
	}
}
