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
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/13/2009 6:09:31 PM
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
		/// InsufficientDimensionsException
		/// </summary>
		public ref class InsufficientDimensionsException : ArgumentException
		{
			#pragma region Private Variables

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of InsufficientDimensionsException
			/// </summary>
		public:
			InsufficientDimensionsException();

			/// <summary>
			/// Creates a new instance of InsufficientDimesionsException, but specifies the name of the argument,
			/// or a similar string like "both envelopes".
			/// </summary>
			/// <param name="argumentName">The string name of the argument to introduce in to exception message</param>
			InsufficientDimensionsException(String ^argumentName);

			#pragma endregion

			#pragma region Methods

			#pragma endregion

			#pragma region Properties



			#pragma endregion



		};
	}
}
