#pragma once

using namespace System;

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/27/2008 1:07:43 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************


namespace TopoGraphicxGIS
{
	namespace Geometries
	{


		/// <summary>
		/// IMatrix
		/// </summary>
		public interface class IMatrix
		{


			#pragma region Methods

			/// <summary>
			/// Performs the matrix multiplication against the specified matrix
			/// </summary>
			/// <param name="Matrix"></param>
			/// <returns></returns>
			IMatrix ^Multiply(IMatrix ^Matrix);




			#pragma endregion

			#pragma region Properties


			/// <summary>
			/// Gets the number of rows
			/// </summary>
			property int NumRows{int get();}

			/// <summary>
			/// Gets the number of columns
			/// </summary>
			property int NumColumns{int get();}


			#pragma endregion



		};
	}
}
