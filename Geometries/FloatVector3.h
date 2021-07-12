#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Geometries { ref class CoordinateF; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The basic module for TopoGraphicxGIS version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOlhsT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from TopoGraphicxGIS.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/3/2008 3:29:47 PM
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
		/// IFloatVector3
		/// </summary>
		public value class FloatVector3
		{
			#pragma region Private Variables
			/// <summary>
			/// X
			/// </summary>
		public:
			float X = 0;

			/// <summary>
			/// Y
			/// </summary>
			float Y = 0;

			/// <summary>
			/// Z
			/// </summary>
			float Z = 0;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Copies the X, Y and Z values from the CoordinateF without doing a conversion.
			/// </summary>
			/// <param name="coord">X, Y Z</param>
			FloatVector3(CoordinateF ^coord);

			/// <summary>
			/// Creates a new FloatVector3 with the specified values
			/// </summary>
			/// <param name="xValue">X</param>
			/// <param name="yValue">Y</param>
			/// <param name="zValue">Z</param>
			FloatVector3(float xValue, float yValue, float zValue);

			/// <summary>
			/// Uses the X, Y and Z values from the coordinate to create a new FloatVector3
			/// </summary>
			/// <param name="coord">The coordinate to obtain X, Y and Z values from</param>
			FloatVector3(Coordinate ^coord);


			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// tests to see if the specified object has the same X, Y and Z values
			/// </summary>
			/// <param name="obj"></param>
			/// <returns></returns>
			virtual bool Equals(Object ^obj) override;

			/// <summary>
			/// Not sure what I should be doing here since Int can't really contain this much info very well
			/// </summary>
			/// <returns></returns>
			virtual int GetHashCode() override;

			/// <summary>
			/// Adds all the scalar members of the the two vectors
			/// </summary>
			/// <param name="lhs">Left hand side</param>
			/// <param name="rhs">Right hand side</param>
			/// <returns></returns>
			static FloatVector3 Add(FloatVector3 lhs, FloatVector3 rhs);

			/// <summary>
			/// Adds the specified v
			/// </summary>
			/// <param name="vector">A FloatVector3 to add to this vector</param>
			void Add(FloatVector3 vector);

			/// <summary>
			/// Subtracts all the scalar members of the the two vectors
			/// </summary>
			/// <param name="lhs">Left hand side</param>
			/// <param name="rhs">Right hand side</param>
			/// <returns></returns>
			static FloatVector3 Subtract(FloatVector3 lhs, FloatVector3 rhs);

			/// <summary>
			/// Subtracts the specified value
			/// </summary>
			/// <param name="vector">A FloatVector3</param>
			void Subtract(FloatVector3 vector);

			/// <summary>
			/// Returns the Cross Product of two vectors lhs and V
			/// </summary>
			/// <param name="lhs">Vector, the first input vector</param>
			/// <param name="rhs">Vector, the second input vector</param>
			/// <returns>A FloatVector3 containing the cross product of lhs and V</returns>
			static FloatVector3 CrossProduct(FloatVector3 lhs, FloatVector3 rhs);

			/// <summary>
			/// Multiplies all the scalar members of the the two vectors
			/// </summary>
			/// <param name="lhs">Left hand side</param>
			/// <param name="rhs">Right hand side</param>
			/// <returns></returns>
			static float Dot(FloatVector3 lhs, FloatVector3 rhs);

			/// <summary>
			/// Multiplies the source vector by a scalar.
			/// </summary>
			/// <param name="source"></param>
			/// <param name="scalar"></param>
			/// <returns></returns>
			static FloatVector3 Multiply(FloatVector3 source, float scalar);

			/// <summary>
			/// Multiplies this vector by a scalar value.
			/// </summary>
			/// <param name="scalar">The scalar to multiply by</param>
			void Multiply(float scalar);

			/// <summary>
			///  Normalizes the vectors
			/// </summary>
			void Normalize();


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets the length of the vector
			/// </summary>
			property float Length
			{
				float get();
			}

			/// <summary>
			/// Gets the square of length of this vector
			/// </summary>
			property float LengthSq
			{
				float get();
			}


			#pragma endregion

			#pragma region Static Operators

			#pragma region -------------------- ADD VECTORS -------------------------
			/// <summary>
			/// Adds the vectors lhs and V using vector addition, which adds the corresponding components
			/// </summary>
			/// <param name="lhs">One vector to be added</param>
			/// <param name="rhs">A second vector to be added</param>
			/// <returns>The sum of the vectors</returns>
			static FloatVector3 operator + (FloatVector3 lhs, FloatVector3 rhs);


			/// <summary>
			/// Tests equality
			/// </summary>
			/// <param name="lhs">A FloatVector3 to test</param>
			/// <param name="rhs">A FloatVector3 to test</param>
			/// <returns>Returns true if X, Y and Z are equal</returns>
			static bool operator == (FloatVector3 lhs, FloatVector3 rhs);
			/// <summary>
			/// Tests equality
			/// </summary>
			/// <param name="lhs">A FloatVector3 to test</param>
			/// <param name="rhs">A FloatVector3 to test</param>
			/// <returns>Returns true if X, Y and Z are equal</returns>
			static bool operator != (FloatVector3 lhs, FloatVector3 rhs);


			#pragma endregion

			#pragma region -------------------- CROSS PRODUCT ------------------------
			/// <summary>
			/// Returns the Cross Product of two vectors lhs and rhs
			/// </summary>
			/// <param name="lhs">Vector, the first input vector</param>
			/// <param name="rhs">Vector, the second input vector</param>
			/// <returns>A FloatVector3 containing the cross product of lhs and V</returns>
			static FloatVector3 operator ^(FloatVector3 lhs, FloatVector3 rhs);
			#pragma endregion

			#pragma region -------------------- DIVIDE VECTORS ----------------------
			/// <summary>
			/// Divides the components of vector lhs by the respective components
			/// ov vector V and returns the resulting vector. 
			/// </summary>
			/// <param name="lhs">FloatVector3 Dividend (Numbers to be divided)</param>
			/// <param name="rhs">FloatVector3 Divisor (Numbers to divide by)</param>
			/// <returns>A FloatVector3 quotient of lhs and V</returns>
			/// <remarks>To prevent divide by 0, if a 0 is in V, it will return 0 in the result</remarks>
			static FloatVector3 operator / (FloatVector3 lhs, FloatVector3 rhs);
			/// <summary>
			/// Multiplies each component of vector lhs by the Scalar value
			/// </summary>
			/// <param name="lhs">A vector representing the vector to be multiplied</param>
			/// <param name="Scalar">Double, the scalar value to mulitiply the vector components by</param>
			/// <returns>A FloatVector3 representing the vector product of vector lhs and the Scalar</returns>
			static FloatVector3 operator / (FloatVector3 lhs, float Scalar);
			#pragma endregion

			#pragma region -------------------- DOT PRODUCT --------------------------
			/// <summary>
			/// Returns the Inner Product also known as the dot product of two vectors, lhs and V
			/// </summary>
			/// <param name="lhs">The input vector</param>
			/// <param name="rhs">The vector to take the inner product against lhs</param>
			/// <returns>a Double containing the dot product of lhs and V</returns>
			static float operator * (FloatVector3 lhs, FloatVector3 rhs);
			#pragma endregion

			#pragma region -------------------- MULTIPLY VECTORS --------------------
			/// <summary>
			/// Multiplies the vectors lhs and V using vector multiplication,
			/// which adds the corresponding components
			/// </summary>
			/// <param name="Scalar">A scalar to multpy to the vector</param>
			/// <param name="rhs">A vector to be multiplied</param>
			/// <returns>The scalar product for the vectors</returns>
			static FloatVector3 operator * (float Scalar, FloatVector3 rhs);
			/// <summary>
			/// Multiplies each component of vector lhs by the Scalar value
			/// </summary>
			/// <param name="lhs">A vector representing the vector to be multiplied</param>
			/// <param name="Scalar">Double, the scalar value to mulitiply the vector components by</param>
			/// <returns>A FloatVector3 representing the vector product of vector lhs and the Scalar</returns>
			static FloatVector3 operator * (FloatVector3 lhs, float Scalar);
			#pragma endregion

			#pragma region -------------------- SUBTRACT VECTORS --------------------

			/// <summary>
			/// Subtracts FloatVector3 V from FloatVector3 lhs
			/// </summary>
			/// <param name="lhs">A FloatVector3 to subtract from</param>
			/// <param name="rhs">A FloatVector3 to subtract</param>
			/// <returns>The FloatVector3 difference lhs - V</returns>
			static FloatVector3 operator - (FloatVector3 lhs, FloatVector3 rhs);



			#pragma endregion

			#pragma endregion



		};
	}
}
