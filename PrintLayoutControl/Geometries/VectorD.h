#pragma once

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/27/2008 1:51:53 PM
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
	namespace Geometries
	{


		/// <summary>
		/// Creates a mathematical vector of doubles of the arbitrary length N.  
		/// </summary>
		public ref class VectorD : Coordinate, VectorD
		{
			#pragma region Private Variables


			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// If no indicator is given for the number of elements in the vector,
			/// a 3D vector is assumed.
			/// </summary>
		public:
			VectorD();

			/// <summary>
			/// Creates a new instance of VectorN.
			/// </summary>
			VectorD(int n);
			/// <summary>
			/// creates an N dimensional vector from the ordinates specified in the array
			/// </summary>
			/// <param name="values">The double values to use for the sequential vector values.</param>
			VectorD(array<double> ^values);

			/// <summary>
			/// Creates a 2D vector from ordinates
			/// </summary>
			/// <param name="x"></param>
			/// <param name="y"></param>
			VectorD(double x, double y);

			/// <summary>
			/// Creates a 3D vector from the specified values
			/// </summary>
			/// <param name="x"></param>
			/// <param name="y"></param>
			/// <param name="z"></param>
			VectorD(double x, double y, double z);




			#pragma endregion

			#pragma region Methods

			#pragma endregion

			#pragma region Properties




			#pragma endregion




			#pragma region VectorD Members

			/// <summary>
			/// Adds vectors
			/// </summary>
			/// <param name="v"></param>
			/// <returns></returns>
			VectorD ^Add(VectorD ^v);

			/// <summary>
			/// Currently this is only supported as a 3 dimensional opperation.  The two dimensional
			/// version where you are looking for an angle is not implemented here, and higher dimensions
			/// are (other than some special cases like 7) don't become degenerate to a vector of the 
			/// same dimension that you started with, but rather end up with a matrix.
			/// </summary>
			/// <param name="v"></param>
			/// <returns></returns>
			VectorD ^Cross(VectorD ^v);

			/// <summary>
			/// The dot product
			/// </summary>
			/// <param name="v"></param>
			/// <returns></returns>
			double Dot(VectorD ^v);

			/// <summary>
			/// Multiplies this vector by the specified scalar.
			/// </summary>
			/// <param name="scalar">A double value to multiply against all of the terms</param>
			/// <returns>Another vector</returns>
			VectorD ^Multiply(double scalar);

			/// <summary>
			/// Divides every term by the length of the vector, so that the length of the new
			/// vector will be 1, but the direction will be the same as the original.
			/// </summary>
			void Normalize();

			/// <summary>
			/// Subtracts the specified vector from this vector
			/// </summary>
			/// <param name="v">The vector to subtract from this vector</param>
			/// <returns>A new vector</returns>
			VectorD ^Subtract(VectorD ^v);

			/// <summary>
			/// Gets the euclidean length of this vector.  This includes all of the ordinates.
			/// </summary>
			property double Length
			{
				double get();

			}


			#pragma endregion




		};
	}
}
