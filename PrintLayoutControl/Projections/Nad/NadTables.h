#pragma once

using namespace System;

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Projections { ref class NadTable; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/17/2009 4:52:04 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Collections::Generic;
using namespace System::IO;
using namespace System::Reflection;
namespace TopoGraphicxGIS
{
	namespace Projections
	{


		/// <summary>
		/// NadTables
		/// </summary>
		public ref class NadTables
		{
			#pragma region Private Variables

		private:
			initonly Dictionary<String^, NadTable^> ^_tables;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of NadTables
			/// </summary>
		public:
			NadTables();

			#pragma endregion

			#pragma region Methods

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets an array of the lla tables that have been added as a resource
			/// </summary>
			property Dictionary<String^, NadTable^> ^Tables
			{
				Dictionary<String^, NadTable^> ^get();
			}

			#pragma endregion



		};
	}
}
