#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Data { ref class IRasterBounds; } }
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
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/13/2009 1:51:04 PM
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
using namespace System::IO;
namespace TopoGraphicxGIS
{
	namespace Data
	{


		/// <summary>
		/// RasterBoundsEM
		/// </summary>
		public ref class RasterBoundsEM sealed abstract
		{


			/// <summary>
			/// Calculates the area of this envelope.  Because the word Area,
			/// like Volume, is dimension specific, this method only looks
			/// at the X and Y ordinates, and requires at least 2 ordinates.
			/// </summary>
			/// <param name="self">The IEnvelope to use with this method</param>
			/// <returns>The 2D area as a double value.</returns>
		public:
			static double Area(IRasterBounds ^self);

			/// <summary>
			/// Gets the minY, which is Y - Height.
			/// </summary>
			/// <param name="self">The <c>IRasterBounds</c> that this calculation is for.</param>
			/// <returns></returns>
			static double Bottom(IRasterBounds ^self);


			/// <summary>
			/// Uses the specified distance to expand the envelope by that amount in all dimensions.
			/// </summary>
			/// <param name="self">The <c>IRasterBounds</c> that this calculation is for.</param>
			/// <param name="distance">The double distance to expand in all directions.</param>
			static void ExpandBy(IRasterBounds ^self, double distance);

			/// <summary>
			/// Gets the left value for this rectangle.  This should be the
			/// X coordinate, but is added for clarity.
			/// </summary>
			/// <param name="self">The <c>IRasterBounds</c> that this calculation is for.</param>
			/// <returns></returns>
			static double Left(IRasterBounds ^self);

			/// <summary>
			/// Gets the right value, which is X + Width.
			/// </summary>
			/// <param name="self">The <c>IRasterBounds</c> that this calculation is for.</param>
			/// <returns></returns>
			static double Right(IRasterBounds ^self);

			/// <summary>
			/// Gets the maxY value, which should be Y.
			/// </summary>
			/// <param name="self">The <c>IRasterBounds</c> that this calculation is for.</param>
			/// <returns>The double value representing the Max Y value of this rectangle</returns>
			static double Top(IRasterBounds ^self);




			/// <summary>
			/// Use the Open method instead of this extension.  This only provides
			/// a default behavior that can optionally be used by implementers
			/// of the IRasterBounds interface.
			/// </summary>
			/// <param name="bounds">The bounds to open</param>
			/// <param name="filename">The *.wld or *.**w world file to open</param>
			static void OpenWorldFile(IRasterBounds ^bounds, String ^filename);

			/// <summary>
			/// Use the Save method instead of this extension.  This only provides
			/// a default behavior that can optionally be used by implementers
			/// of the IRasterBounds interface.
			/// </summary>
			static void SaveWorldFile(IRasterBounds ^bounds);


			#pragma region projection Handling

			/// <summary>
			/// Given any input row or column, this returns the appropriate geographic location for the 
			/// position of the center of the cell.
			/// </summary>
			/// <param name="bounds">The raster bounds to perform the calculation on</param>
			/// <param name="row">The integer row index from 0 to numRows - 1</param>
			/// <param name="column">The integer column index from 0 to numColumns - 1</param>
			/// <returns>The geographic position of the center of the specified cell</returns>
			static Coordinate ^CellCenter_ToProj(IRasterBounds ^bounds, int row, int column);

			/// <summary>
			/// Given the row and column, this returns the geographic position of the top left corner of the cell
			/// </summary>
			/// <param name="bounds">The raster bounds to perform the calculation on</param>
			/// <param name="row">The integer row index from 0 to numRows - 1</param>
			/// <param name="column">The integer column index from 0 to numColumns - 1</param>
			/// <returns>The geographic position of the top left corner of the specified cell</returns>
			static Coordinate ^CellTopLeft_ToProj(IRasterBounds ^bounds, int row, int column);

			/// <summary>
			/// Given the row and column, this returns the geographic position of the top right corner of the cell
			/// </summary>
			/// <param name="bounds">The raster bounds to perform the calculation on</param>
			/// <param name="row">The integer row index from 0 to numRows - 1</param>
			/// <param name="column">The integer column index from 0 to numColumns - 1</param>
			/// <returns>The geographic position of the top right corner of the specified cell</returns>
			static Coordinate ^CellTopRight_ToProj(IRasterBounds ^bounds, int row, int column);

			/// <summary>
			/// Given the row and column, this returns the geographic position of the bottom left corner of the cell
			/// </summary>
			/// <param name="bounds">The raster bounds to perform the calculation on</param>
			/// <param name="row">The integer row index from 0 to numRows - 1</param>
			/// <param name="column">The integer column index from 0 to numColumns - 1</param>
			/// <returns>The geographic position of the bottom left corner of the specified cell</returns>
			static Coordinate ^CellBottomLeft_ToProj(IRasterBounds ^bounds, int row, int column);

			/// <summary>
			/// Given the row and column, this returns the geographic position of the bottom right corner of the cell
			/// </summary>
			/// <param name="bounds">The raster bounds to perform the calculation on</param>
			/// <param name="row">The integer row index from 0 to numRows - 1</param>
			/// <param name="column">The integer column index from 0 to numColumns - 1</param>
			/// <returns>The geographic position of the bottom right corner of the specified cell</returns>
			static Coordinate ^CellBottomRight_ToProj(IRasterBounds ^bounds, int row, int column);

			/// <summary>
			/// Returns the row col index
			/// </summary>
			/// <param name="bounds">The raster bounds to perform the calculation on</param>
			/// <param name="location">Gets or sets the ICoordinate</param>
			/// <returns>An RcIndex that shows the best row or column index for the specified coordiante.</returns>
			static RcIndex ProjToCell(IRasterBounds ^bounds, Coordinate ^location);


			#pragma endregion

			/// <summary>
			/// Generates a new version of the affine transform that will
			/// cover the same region, but using the specified number of
			/// rows and columns instead.
			/// </summary>
			/// <param name="bounds">The raster bounds to resample</param>
			/// <param name="numRows">The new number of rows </param>
			/// <param name="numColumns">The new number of columns</param>
			/// <returns>
			/// X = [0] + [1] * Column + [2] * Row
			/// Y = [3] + [4] * Column + [5] * Row 
			/// </returns>
			static IRasterBounds ^ResampleTransform(IRasterBounds ^bounds, int numRows, int numColumns);




			/// <summary>
			/// Attemps to save the affine coefficients to the specified worldfile file name
			/// </summary>
			/// <param name="bounds">The bounds to save</param>
			/// <param name="filename">The filename to save this bounds to</param>
			static void SaveAs(IRasterBounds ^bounds, String ^filename);


			/// <summary>
			/// Converts creates a float precisions drawing matrix from the double precision affine 
			/// coordinates.  The Matrix can be manipulated and then set back.  Some precision will
			/// be lost, however, as only floats are supported.
			/// </summary>
			static System::Drawing::Drawing2D::Matrix ^Get_AffineMatrix(IRasterBounds ^bounds);
			/// <summary>
			/// Re-defines the double precision affine transform values based on the specified
			/// system.Drawing.Drawing2D.Matrix.
			/// </summary>
			/// <param name="bounds">The bounds to adjust based on the matrix</param>
			/// <param name="matrix">The matrix to use as a guide for adjustments.</param>
			static void Set_AffineMatrix(IRasterBounds ^bounds, System::Drawing::Drawing2D::Matrix ^matrix);



			/// <summary>
			/// Images can be skewed, so this gets the point that actually defines the bottom left
			/// corner of the data in geographic coordinates
			/// </summary>
			static Coordinate ^BottomLeft(IRasterBounds ^bounds);

			/// <summary>
			/// Images can be skewed, so this gets the point that actually defines the bottom right
			/// corner of the data in geographic coordinates
			/// </summary>
			static Coordinate ^BottomRight(IRasterBounds ^bounds);






			///// <summary>
			///// Gets the Left bound of the envelope completely containing this raster.
			///// </summary>
			///// <param name="bounds">The IRasterBounds to get the value for</param>
			//public static double Left(this IRasterBounds bounds)
			//{

			//    double l = bounds.BottomLeft().X;
			//    double x = bounds.BottomRight().X; if (x < l) l = x;
			//    x = bounds.TopLeft().X; if (x < l) l = x;
			//    x = bounds.TopRight().X; if (x < l) l = x;

			//    // left is actually half a cell width further left
			//    l = l - bounds.AffineCoefficients[1] * .5;
			//    return l;


			//}


			///// <summary>
			///// Gets the right bound of the envelope completely containing this raster.
			///// </summary>
			//public static double Right(this IRasterBounds bounds)
			//{

			//    double r = bounds.BottomLeft().X;
			//    double x = bounds.BottomRight().X; if (x > r) r = x;
			//    x = bounds.TopLeft().X; if (x > r) r = x;
			//    x = bounds.TopRight().X; if (x > r) r = x;
			//    // right is actually half a cell width further right
			//    r = r + bounds.AffineCoefficients[1] * .5;
			//    return r;

			//}

			///// <summary>
			///// Gets the top bound of the envelope completely containing this raster.
			///// </summary>
			//public static double Top(this IRasterBounds bounds)
			//{
			//    IRectangle r = bounds as IRectangle;


			//    double t = bounds.BottomLeft().Y;
			//    double y = bounds.BottomRight().Y; if (y > t) t = y;
			//    y = bounds.TopRight().Y; if (y > t) t = y;
			//    y = bounds.TopLeft().Y; if (y > t) t = y;
			//    // the top is actually half a cell width further north
			//    t += Math.Abs(bounds.AffineCoefficients[5]) * .5;
			//    return t;

			//}


			/// <summary>
			/// Images can be skewed, so this gets the point that actually defines the top left
			/// corner of the data in geographic coordinates
			/// </summary>
			/// <param name="bounds">The IRasterBounds to obtain the top left of</param>
			static Coordinate ^TopLeft(IRasterBounds ^bounds);

			/// <summary>
			/// Images can be skewed, so this gets the point that actually defines the top right
			/// corner of the data in geographic coordinates
			/// </summary>
			static Coordinate ^TopRight(IRasterBounds ^bounds);






		};
	}
}
