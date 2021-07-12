#pragma once

using namespace System;

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Projections { ref class CoordinateSystemCategory; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/14/2009 5:36:37 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

//C# TO C++ CONVERTER TODO TASK: C++ #pragma warning numbers are different from C# #pragma warning numbers:
#pragma warning( disable: 1591 )
using namespace TopoGraphicxGIS::Projections::GeographicCategories;
using namespace System::Reflection;
namespace TopoGraphicxGIS
{
	namespace Projections
	{


		/// <summary>
		/// GeographicSystems
		/// </summary>
		public ref class GeographicSystems
		{
			#pragma region Private Variables

		private:
			array<String^> ^_names;

		public:
			initonly Africa ^Africa;
			initonly Antarctica ^Antarctica;
			initonly Asia ^Asia;
			initonly Australia ^Australia;
			initonly CountySystems ^CountySystems;
			initonly Europe ^Europe;
			initonly NorthAmerica ^NorthAmerica;
			initonly Oceans ^Oceans;
			initonly SolarSystem ^SolarSystem;
			initonly SouthAmerica ^SouthAmerica;
			initonly SpheroidBased ^SpheroidBased;
			initonly World ^World;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of GeographicSystems
			/// </summary>
			GeographicSystems();


		private:
			void AddNames();

			/// <summary>
			/// Gets an array of all the names of the coordinate system categories 
			/// in this collection of systems.
			/// </summary>
		public:
			property array<String^> ^Names
			{
				array<String^> ^get();
			}

			/// <summary>
			/// Given the string name, this will return the specified coordinate category
			/// </summary>
			/// <param name="name"></param>
			/// <returns></returns>
			CoordinateSystemCategory ^GetCategory(String ^name);


			#pragma endregion




		};
	}
}
//C# TO C++ CONVERTER TODO TASK: C++ #pragma warning numbers are different from C# #pragma warning numbers:
#pragma warning( default: 1591 )
