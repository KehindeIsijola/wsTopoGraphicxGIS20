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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/14/2009 5:08:05 PM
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
			/// UtmNad1983
			/// </summary>
			public ref class UtmNad1983 : CoordinateSystemCategory
			{
				#pragma region Private Variables

			public:
				initonly ProjectionInfo ^NAD1983UTMZone10N;
				initonly ProjectionInfo ^NAD1983UTMZone11N;
				initonly ProjectionInfo ^NAD1983UTMZone12N;
				initonly ProjectionInfo ^NAD1983UTMZone13N;
				initonly ProjectionInfo ^NAD1983UTMZone14N;
				initonly ProjectionInfo ^NAD1983UTMZone15N;
				initonly ProjectionInfo ^NAD1983UTMZone16N;
				initonly ProjectionInfo ^NAD1983UTMZone17N;
				initonly ProjectionInfo ^NAD1983UTMZone18N;
				initonly ProjectionInfo ^NAD1983UTMZone19N;
				initonly ProjectionInfo ^NAD1983UTMZone1N;
				initonly ProjectionInfo ^NAD1983UTMZone20N;
				initonly ProjectionInfo ^NAD1983UTMZone21N;
				initonly ProjectionInfo ^NAD1983UTMZone22N;
				initonly ProjectionInfo ^NAD1983UTMZone23N;
				initonly ProjectionInfo ^NAD1983UTMZone2N;
				initonly ProjectionInfo ^NAD1983UTMZone3N;
				initonly ProjectionInfo ^NAD1983UTMZone4N;
				initonly ProjectionInfo ^NAD1983UTMZone59N;
				initonly ProjectionInfo ^NAD1983UTMZone5N;
				initonly ProjectionInfo ^NAD1983UTMZone60N;
				initonly ProjectionInfo ^NAD1983UTMZone6N;
				initonly ProjectionInfo ^NAD1983UTMZone7N;
				initonly ProjectionInfo ^NAD1983UTMZone8N;
				initonly ProjectionInfo ^NAD1983UTMZone9N;


				#pragma endregion

				#pragma region Constructors

				/// <summary>
				/// Creates a new instance of UtmNad1983
				/// </summary>
				UtmNad1983();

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
