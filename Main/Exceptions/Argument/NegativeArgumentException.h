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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/31/2008 9:46:39 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;

namespace TopoGraphicxGIS
{
	namespace Main
	{


		/// <summary>
		/// NegativeInvalidException
		/// </summary>
		public ref class NegativeArgumentException : ArgumentException
		{
			/// <summary>
			/// This creates a new instance of an exception that occurs if a negative value was passed as an argument and this is invalid
			/// </summary>
			/// <param name="parameterName">The name of the parameter that was negative</param>
		public:
			NegativeArgumentException(String ^parameterName);



		};
	}
}
