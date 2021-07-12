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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/26/2009 3:20:43 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// PointFeatureException
		/// </summary>
		public ref class PointFeatureTypeException : ArgumentException
		{


			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of PointFeatureTypeException
			/// </summary>
		public:
			PointFeatureTypeException();

			/// <summary>
			/// Creates a new instance of PointFeatureTypeException, but with a custom error message
			/// </summary>
			/// <param name="message">The string error message to include in the exception</param>
			PointFeatureTypeException(String ^message);

			#pragma endregion



		};
	}
}
