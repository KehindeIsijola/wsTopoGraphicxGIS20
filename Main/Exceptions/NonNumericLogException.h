#pragma once

#include "ILogException.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/29/2008 2:32:41 PM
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
using namespace TopoGraphicxGIS::Components;
namespace TopoGraphicxGIS
{
	namespace Main
	{


		/// <summary>
		/// NonNumericLogException
		/// </summary>
		public ref class NonNumericLogException : InvalidOperationException, ILogException
		{
			#pragma region Private Variables



			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of NonNumericLogException
			/// </summary>
			/// <param name="invalidVariable">The string name of the variable, or value that cannot be parsed as a number.</param>
		public:
			NonNumericLogException(String ^invalidVariable);

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Logs the exception
			/// </summary>
			virtual void Log() sealed;

			#pragma endregion

			#pragma region Properties



			#pragma endregion




		};
	}
}
