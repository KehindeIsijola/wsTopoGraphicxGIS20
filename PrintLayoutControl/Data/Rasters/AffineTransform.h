#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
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
// The Initial Developer of this Original Code is Ted Dunsford. Created 11/25/2008 9:34:48 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Data
	{
		/// <summary>
		/// AffineTransform
		/// </summary>
		public ref class AffineTransform
		{
			#pragma region Private Variables

		private:
			array<double> ^_coefficients;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of AffineTransform
			/// </summary>
		public:
			AffineTransform(array<double> ^inCoefficients);

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Given any input row or column, this returns the appropriate geographic location for the 
			/// position of the center of the cell.
			/// </summary>
			/// <param name="row">The integer row index from 0 to numRows - 1</param>
			/// <param name="column">The integer column index from 0 to numColumns - 1</param>
			/// <returns>The geographic position of the center of the specified cell</returns>
			Coordinate ^CellCenter_ToProj(int row, int column);

			/// <summary>
			/// Given the row and column, this returns the geographic position of the top left corner of the cell
			/// </summary>
			/// <param name="row">The integer row index from 0 to numRows - 1</param>
			/// <param name="column">The integer column index from 0 to numColumns - 1</param>
			/// <returns>The geographic position of the top left corner of the specified cell</returns>
			Coordinate ^CellTopLeft_ToProj(int row, int column);

			/// <summary>
			/// Given the row and column, this returns the geographic position of the top right corner of the cell
			/// </summary>
			/// <param name="row">The integer row index from 0 to numRows - 1</param>
			/// <param name="column">The integer column index from 0 to numColumns - 1</param>
			/// <returns>The geographic position of the top right corner of the specified cell</returns>
			Coordinate ^CellTopRight_ToProj(int row, int column);

			/// <summary>
			/// Given the row and column, this returns the geographic position of the bottom left corner of the cell
			/// </summary>
			/// <param name="row">The integer row index from 0 to numRows - 1</param>
			/// <param name="column">The integer column index from 0 to numColumns - 1</param>
			/// <returns>The geographic position of the bottom left corner of the specified cell</returns>
			Coordinate ^CellBottomLeft_ToProj(int row, int column);

			/// <summary>
			/// Given the row and column, this returns the geographic position of the bottom right corner of the cell
			/// </summary>
			/// <param name="row">The integer row index from 0 to numRows - 1</param>
			/// <param name="column">The integer column index from 0 to numColumns - 1</param>
			/// <returns>The geographic position of the bottom right corner of the specified cell</returns>
			Coordinate ^CellBottomRight_ToProj(int row, int column);

			/// <summary>
			/// Returns the row col index
			/// </summary>
			/// <param name="location">Gets or sets the ICoordinate</param>
			/// <returns>An RcIndex that shows the best row or column index for the specified coordiante.</returns>
			RcIndex ProjToCell(Coordinate ^location);

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the array of coefficeints for this transform
			/// </summary>
			property array<double> ^Coefficients
			{
				array<double> ^get();
				void set(array<double> ^value);
			}

			#pragma endregion
		};
	}
}
