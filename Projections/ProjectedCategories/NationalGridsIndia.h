#pragma once

using namespace System;

#include "../CoordinateSystemCategory.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/14/2009 4:49:00 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************


//C# TO C++ CONVERTER TODO TASK: C++ #pragma warning numbers are different from C# #pragma warning numbers:
#pragma warning( disable: 1591 )
namespace TopoGraphicxGIS
{
	namespace Projections
	{
		namespace ProjectedCategories
		{


			/// <summary>
			/// IndianSubcontinent
			/// </summary>
			public ref class NationalGridsIndia : CoordinateSystemCategory
			{
				#pragma region Private Variables

			public:
				initonly ProjectionInfo ^Kalianpur1880IndiaZone0;
				initonly ProjectionInfo ^Kalianpur1880IndiaZoneI;
				initonly ProjectionInfo ^Kalianpur1880IndiaZoneIIa;
				initonly ProjectionInfo ^Kalianpur1880IndiaZoneIIb;
				initonly ProjectionInfo ^Kalianpur1880IndiaZoneIII;
				initonly ProjectionInfo ^Kalianpur1880IndiaZoneIV;
				initonly ProjectionInfo ^Kalianpur1937IndiaZoneIIb;
				initonly ProjectionInfo ^Kalianpur1937UTMZone45N;
				initonly ProjectionInfo ^Kalianpur1937UTMZone46N;
				initonly ProjectionInfo ^Kalianpur1962IndiaZoneI;
				initonly ProjectionInfo ^Kalianpur1962IndiaZoneIIa;
				initonly ProjectionInfo ^Kalianpur1962UTMZone41N;
				initonly ProjectionInfo ^Kalianpur1962UTMZone42N;
				initonly ProjectionInfo ^Kalianpur1962UTMZone43N;
				initonly ProjectionInfo ^Kalianpur1975IndiaZoneI;
				initonly ProjectionInfo ^Kalianpur1975IndiaZoneIIa;
				initonly ProjectionInfo ^Kalianpur1975IndiaZoneIIb;
				initonly ProjectionInfo ^Kalianpur1975IndiaZoneIII;
				initonly ProjectionInfo ^Kalianpur1975IndiaZoneIV;
				initonly ProjectionInfo ^Kalianpur1975UTMZone42N;
				initonly ProjectionInfo ^Kalianpur1975UTMZone43N;
				initonly ProjectionInfo ^Kalianpur1975UTMZone44N;
				initonly ProjectionInfo ^Kalianpur1975UTMZone45N;
				initonly ProjectionInfo ^Kalianpur1975UTMZone46N;
				initonly ProjectionInfo ^Kalianpur1975UTMZone47N;


				#pragma endregion

				#pragma region Constructors

				/// <summary>
				/// Creates a new instance of IndianSubcontinent
				/// </summary>
				NationalGridsIndia();

				#pragma endregion

				#pragma region Methods

				#pragma endregion

				#pragma region Properties



				#pragma endregion



			};
		}
	}
}
//C# TO C++ CONVERTER TODO TASK: C++ #pragma warning numbers are different from C# #pragma warning numbers:
#pragma warning( default: 1591 )
