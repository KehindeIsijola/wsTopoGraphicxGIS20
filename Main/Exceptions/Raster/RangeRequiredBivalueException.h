#pragma once

#include "../ILogException.h"

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.Main.Exceptions.Raster.dll Alpha
// Description:  The basic module for TopoGraphicxGIS.Main.Exceptions.Raster version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from TopoGraphicxGIS.Main.Exceptions.Raster.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/28/2008 3:10:58 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;

using namespace TopoGraphicxGIS::Components;
namespace TopoGraphicxGIS
{
	namespace Main
	{


		/// <summary>
		/// RangeRequiredBivalueException
		/// </summary>
		public ref class RangeRequiredBivalueException : InvalidOperationException, ILogException
		{
			#pragma region Private Variables

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of RangeRequiredBivalueException
			/// </summary>
		public:
			RangeRequiredBivalueException();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Logs this exception with any Loggers
			/// </summary>
			virtual void Log() sealed;


			#pragma endregion

			#pragma region Properties



			#pragma endregion



		};
	}
}
