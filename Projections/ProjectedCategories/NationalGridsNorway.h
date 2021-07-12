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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/14/2009 4:53:34 PM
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
			/// NationalGridsNorway
			/// </summary>
			public ref class NationalGridsNorway : CoordinateSystemCategory
			{
				#pragma region Private Variables

			public:
				initonly ProjectionInfo ^NGO1948BaerumKommune;
				initonly ProjectionInfo ^NGO1948Bergenhalvoen;
				initonly ProjectionInfo ^NGO1948NorwayZone1;
				initonly ProjectionInfo ^NGO1948NorwayZone2;
				initonly ProjectionInfo ^NGO1948NorwayZone3;
				initonly ProjectionInfo ^NGO1948NorwayZone4;
				initonly ProjectionInfo ^NGO1948NorwayZone5;
				initonly ProjectionInfo ^NGO1948NorwayZone6;
				initonly ProjectionInfo ^NGO1948NorwayZone7;
				initonly ProjectionInfo ^NGO1948NorwayZone8;
				initonly ProjectionInfo ^NGO1948OsloKommune;
				initonly ProjectionInfo ^NGO1948OsloNorwayZone1;
				initonly ProjectionInfo ^NGO1948OsloNorwayZone2;
				initonly ProjectionInfo ^NGO1948OsloNorwayZone3;
				initonly ProjectionInfo ^NGO1948OsloNorwayZone4;
				initonly ProjectionInfo ^NGO1948OsloNorwayZone5;
				initonly ProjectionInfo ^NGO1948OsloNorwayZone6;
				initonly ProjectionInfo ^NGO1948OsloNorwayZone7;
				initonly ProjectionInfo ^NGO1948OsloNorwayZone8;


				#pragma endregion

				#pragma region Constructors

				/// <summary>
				/// Creates a new instance of NationalGridsNorway
				/// </summary>
				NationalGridsNorway();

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
