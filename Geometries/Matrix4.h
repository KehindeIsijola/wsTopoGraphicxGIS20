#pragma once

#include "IMatrix4.h"
#include "MatrixD.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Geometries { ref class IMatrix4; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/27/2008 5:21:13 PM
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
		/// Matrix4
		/// </summary>
		public ref class Matrix4 : MatrixD, IMatrix4
		{
			#pragma region Private Variables

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of Matrix4 that is an identity matrix
			/// </summary>
		public:
			Matrix4();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Rotates this matrix by the specified angle in degrees about the X axis.
			/// </summary>
			/// <param name="degrees">Specified the angle in degrees to rotate counter clockwise about the positive axis</param>
			/// <returns></returns>
			virtual IMatrix4 ^RotateX(double degrees) sealed;

			/// <summary>
			/// Rotates this matrix by the specified angle in degrees about the Y axis.
			/// </summary>
			/// <param name="degrees"></param>
			/// <returns></returns>
			virtual IMatrix4 ^RotateY(double degrees) sealed;

			/// <summary>
			/// Rotates this matrix by the specified angle in degrees about the Z axis.
			/// </summary>
			/// <param name="degrees"></param>
			/// <returns></returns>
			virtual IMatrix4 ^RotateZ(double degrees) sealed;

			/// <summary>
			/// Translates the matrix by the specified amount in each of the directions
			/// by multiplying by a translation matrix created from the specified values.
			/// </summary>
			/// <param name="x">The translation in the X coordinate</param>
			/// <param name="y">The translation in the Y coordinate</param>
			/// <param name="z">The translation in the Z coordinate</param>
			/// <returns></returns>
			virtual IMatrix4 ^Translate(double x, double y, double z) sealed;


			#pragma endregion

			#pragma region Properties



			#pragma endregion

			/// <summary>
			/// 
			/// </summary>
			static property Matrix4 ^Identity
			{
				Matrix4 ^get();
			}

			/// <summary>
			/// Creates a 4 x 4 matrix that can be used to rotate a 3D vector about the X axis.
			/// </summary>
			/// <param name="degrees">The counter-clockwise angle of rotation when looking at the origin from the positive axis</param>
			/// <returns>A 4x4 rotation matrix</returns>
			static Matrix4 ^RotationX(double degrees);

			/// <summary>
			/// Creates a 4 x 4 matrix that can be used to rotate a 3D vector about the Y axis.
			/// </summary>
			/// <param name="degrees">The counter-clockwise angle of rotation when looking at the origin from the positive axis</param>
			/// <returns>A 4x4 rotation matrix</returns>
			static Matrix4 ^RotationY(double degrees);

			/// <summary>
			/// Creates a 4 x 4 matrix that can be used to rotate a 3D vector about the Z axis.
			/// </summary>
			/// <param name="degrees">The counter-clockwise angle of rotation when looking at the origin from the positive axis</param>
			/// <returns>A 4x4 rotation matrix</returns>
			static Matrix4 ^RotationZ(double degrees);

			/// <summary>
			/// Creates a 4 x 4 matrix where all the values represent an identity matrix except
			/// that the bottom row has been set to be the translation values.  The result is
			/// that if a 3D vector is transformed by this matrix, the last row will
			/// control the translation terms.
			/// </summary>
			/// <param name="x">The translation in the x direction</param>
			/// <param name="y">The translation in the y direction</param>
			/// <param name="z">The translation in the z direction</param>
			/// <returns>The translation matrix</returns>
			static Matrix4 ^Translation(double x, double y, double z);





		};
	}
}
