#pragma once

#include "IMatrixD.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Geometries { ref class IMatrixD; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IMatrix; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/27/2008 12:59:41 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;

namespace TopoGraphicxGIS
{
	namespace Geometries
	{


		/// <summary>
		/// A 4 x 4 matrix is required for transformations in 3 dimensions
		/// </summary>
		public ref class MatrixD : IMatrixD
		{
			#pragma region Private Variables

		private:
			array<double, 2> ^_values;
			int _n = 0;
			int _m = 0;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new squre identity matrix of the specified size
			/// </summary>
			/// <param name="m">The size of the matrix to create</param>
		public:
			MatrixD(int m);

			/// <summary>
			/// Creates a new instance of Matrix with m rows and n columns
			/// </summary>
			MatrixD(int m, int n);

			/// <summary>
			/// Creates a matrix using the specified values.
			/// </summary>
			/// <param name="values"></param>
			MatrixD(array<double, 2> ^values);

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Matrix multiplication only works if the number of columns of the first matrix is the same
			/// as the number of rows of the second matrix.  The first matrix is this object, so this
			/// will only work if inMatrix has the same number of rows as this matrix has columns.
			/// </summary>
			/// <param name="inMatrix">The IMatrix to multiply against this matrix</param>
			/// <returns></returns>
			virtual IMatrixD ^Multiply(IMatrixD ^inMatrix) sealed;
			virtual IMatrix ^IMatrix_Multiply(IMatrix ^inMatrix) sealed = IMatrix::Multiply;

			/// <summary>
			/// Multiplies this matrix by the specified scalar value.
			/// </summary>
			/// <param name="inScalar"></param>
			/// <returns></returns>
			virtual IMatrixD ^Multiply(double inScalar) sealed;


			#pragma endregion

			#pragma region Properties


			/// <summary>
			/// Gets the number of rows
			/// </summary>
			property int NumRows
			{
				virtual int get() sealed;
			}

			/// <summary>
			/// Gets the number of rows
			/// </summary>
			property int M
			{
				int get();
			}

			/// <summary>
			/// Gets the number of columns
			/// </summary>
			property int NumColumns
			{
				virtual int get() sealed;
			}

			/// <summary>
			/// Gets the number of columns
			/// </summary>
			property int N
			{
				int get();
			}

			/// <summary>
			/// Gets or sets the values for this matrix
			/// </summary>
			property array<double, 2> ^Values
			{
				virtual array<double, 2> ^get() sealed;
				virtual void set(array<double, 2> ^value) sealed;
			}



			#pragma endregion


		};
	}
}
