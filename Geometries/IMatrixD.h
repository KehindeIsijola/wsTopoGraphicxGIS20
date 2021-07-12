#pragma once

using namespace System;

#include "IMatrix.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/27/2008 1:03:44 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************


namespace TopoGraphicxGIS
{
	namespace Geometries
	{


		/// <summary>
		/// IMatrix4
		/// </summary>
		public interface class IMatrixD : IMatrix
		{

			#pragma region Methods


			/// <summary>
			/// Multiplies every value in the specified n x m matrix by the specified double inScalar.
			/// </summary>
			/// <param name="inScalar">The double precision floating point to multiply all the members against</param>
			/// <returns>A new n x m matrix</returns>
			IMatrixD ^Multiply(double inScalar);

			/// <summary>
			/// This replaces the underlying general multiplication with a more specific type.
			/// </summary>
			/// <param name="matrix"></param>
			/// <returns></returns>
			IMatrixD ^Multiply(IMatrixD ^matrix);


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the values for this matrix of double precision coordinates
			/// </summary>
			property array<double, 2> ^Values{array<double, 2> ^get(); void set(array<double, 2> ^value);}


			#pragma endregion



		};
	}
}
