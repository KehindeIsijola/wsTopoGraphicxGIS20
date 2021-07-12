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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/14/2009 4:21:38 PM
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
		namespace GeographicCategories
		{


			/// <summary>
			/// World
			/// </summary>
			public ref class World : CoordinateSystemCategory
			{
				#pragma region Private Variables

			public:
				initonly ProjectionInfo ^GRS1980;
				initonly ProjectionInfo ^ITRF1988;
				initonly ProjectionInfo ^ITRF1989;
				initonly ProjectionInfo ^ITRF1990;
				initonly ProjectionInfo ^ITRF1991;
				initonly ProjectionInfo ^ITRF1992;
				initonly ProjectionInfo ^ITRF1993;
				initonly ProjectionInfo ^ITRF1994;
				initonly ProjectionInfo ^ITRF1996;
				initonly ProjectionInfo ^ITRF1997;
				initonly ProjectionInfo ^ITRF2000;
				initonly ProjectionInfo ^NSWC9Z2;
				initonly ProjectionInfo ^WGS1966;
				initonly ProjectionInfo ^WGS1972;
				initonly ProjectionInfo ^WGS1972TBE;
				initonly ProjectionInfo ^WGS1984;


				#pragma endregion

				#pragma region Constructors

				/// <summary>
				/// Creates a new instance of World
				/// </summary>
				World();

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
