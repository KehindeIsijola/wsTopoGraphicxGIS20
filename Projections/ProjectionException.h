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
// The Initial Developer of this Original Code is Ted Dunsford. Created 7/23/2009 1:44:00 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;


namespace TopoGraphicxGIS
{
	namespace Projections
	{


		/// <summary>
		/// ProjectionErrorCodes
		/// </summary>
		public ref class ProjectionException : Exception
		{

		private:
			initonly int _errorCode;

			/// <summary>
			/// Creates a new projection exception with the appropriate message code
			/// </summary>
			/// <param name="errorCode"></param>
		public:
			ProjectionException(int errorCode);

			/// <summary>
			/// Creates a new projection exception with the specified message
			/// </summary>
			/// <param name="message"></param>
			ProjectionException(String ^message);

			/// <summary>
			/// Gets the error code that was used when this exception was created
			/// </summary>
			property int ErrorCode
			{
				int get();
			}

			/// <summary>
			/// Returns a string message given the correct numeric code.
			/// </summary>
			/// <param name="projectionCode"></param>
			/// <returns></returns>
			static String ^GetMessage(int projectionCode);




		};
	}
}
