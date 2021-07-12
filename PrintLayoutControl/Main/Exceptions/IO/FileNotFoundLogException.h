#pragma once

#include "../ILogException.h"

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The core libraries for the TopoGraphicxGIS 6.0 project.
//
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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/25/2008 4:47:08 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Components;
namespace TopoGraphicxGIS
{
	namespace Main
	{


		/// <summary>
		/// FileNotFound
		/// </summary>
		public ref class FileNotFoundLogException : System::IO::FileNotFoundException, ILogException
		{

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of FileNotFoundLogException, but does not set the message or fire the log event.
			/// </summary>
		public:
			FileNotFoundLogException();

			/// <summary>
			/// Creates a new instance of FileNotFoundLogException, creates a message based on the filename, and
			/// calls the Log() method.
			/// </summary>
			FileNotFoundLogException(String ^filename);


			#pragma endregion

			#pragma region Methods
			/// <summary>
			/// Actually logs the exception.  This happens after the message has been set in the constructors of the classes of this exception.
			/// </summary>
			virtual void Log();
			#pragma endregion





		};
	}
}
