#pragma once

using namespace System;

#include "Transforms/TransverseMercator.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/14/2009 1:51:39 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
//C# TO C++ CONVERTER TODO TASK: C++ #pragma warning numbers are different from C# #pragma warning numbers:
#pragma warning( disable: 1591 )
using namespace TopoGraphicxGIS::Projections::ProjectedCategories;
using namespace System::Reflection;
namespace TopoGraphicxGIS
{
	namespace Projections
	{


		/// <summary>
		/// Projected
		/// </summary>
		public ref class ProjectedSystems
		{
		private:
			array<String^> ^_names;

			#pragma region Fields

		public:
			initonly Africa ^Africa;
			initonly Asia ^Asia;
			initonly Europe ^Europe;
			initonly GaussKrugerBeijing1954 ^GausKrugerBeijing1954;
			initonly GaussKrugerOther ^GausKrugerOther;
			initonly GaussKrugerPulkovo1942 ^GaussKrugerPulkovo1942;
			initonly KrugerZian1980 ^KrugerZian1980;
			initonly Minnesota ^MinnesotaCounties;
			initonly Nad1983IntlFeet ^Nad1983IntlFeet;
			initonly NationalGrids ^NationalGrids;
			initonly NationalGridsAustralia ^NationalGridsAustralia;
			initonly NationalGridsCanada ^NationalGridsCanada;
			initonly NationalGridsIndia ^NationalGridsIndia;
			initonly NationalGridsJapan ^NationalGridsJapan;
			initonly NationalGridsNewZealand ^NationalGridsNewZealand;
			initonly NationalGridsNorway ^NationalGridsNorway;
			initonly NationalGridsSweden ^NationalGridsSweden;
			initonly NorthAmerica ^NorthAmerica;
			initonly Polar ^Polar;
			initonly SouthAmerica ^SouthAmerica;
			initonly SpheroidBased ^SpheroidBased;
			initonly StatePlaneNad1927 ^StatePlaneNad1927;
			initonly StatePlaneNad1983 ^StatePlaneNad1983;
			initonly StatePlaneNad1983Feet ^StatePlaneNad1983Feet;
			initonly StatePlaneNad1983Harn ^StatePlaneNad1983Harn;
			initonly StatePlaneNad1983HarnFeet ^StatePlaneNad1983HarnFeet;
			initonly StatePlaneOther ^StatePlaneOther;
			initonly StateSystems ^StateSystems;
			initonly TransverseMercatorSystems ^TransverseMercator;
			initonly UtmNad1927 ^UtmNad1927;
			initonly UtmNad1983 ^UtmNad1983;
			initonly UtmOther ^UtmOther;
			initonly UtmWgs1972 ^UtmWgs1972;
			initonly UtmWgs1984 ^UtmWgs1984;
			initonly Wisconsin ^Wisconsin;
			initonly World ^World;
			initonly WorldSpheroid ^WorldSpheroid;
			#pragma endregion



			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of Projected
			/// </summary>
			ProjectedSystems();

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
