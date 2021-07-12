#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Projections { ref class ProjectionInfo; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/14/2009 5:43:46 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Reflection;
namespace TopoGraphicxGIS
{
	namespace Projections
	{


		/// <summary>
		/// CoordinateSystem
		/// </summary>
		public ref class CoordinateSystemCategory
		{
			#pragma region Private Variables

		private:
			initonly array<String^> ^_names;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of CoordinateSystem
			/// </summary>
		public:
			CoordinateSystemCategory();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Retrieves the specified projection given the specified name.
			/// </summary>
			/// <param name="name">The string name of the projection to obtain information for</param>
			/// <returns></returns>
			ProjectionInfo ^GetProjection(String ^name);


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets the list of names of all the members on this object
			/// </summary>
			property array<String^> ^Names
			{
				array<String^> ^get();
			}

			/// <summary>
			/// Obtains all the members of this category, building a single
			/// array of the projection info classes.  This returns the
			/// original classes, not a copy.
			/// </summary>
			/// <returns>The array of projection info classes</returns>
			array<ProjectionInfo^> ^ToArray();

			#pragma endregion



		};
	}
}
