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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/14/2009 5:10:15 PM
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
			/// UtmWgs1972
			/// </summary>
			public ref class UtmWgs1972 : CoordinateSystemCategory
			{
				#pragma region Private Variables

			public:
				initonly ProjectionInfo ^WGS1972UTMZone10N;
				initonly ProjectionInfo ^WGS1972UTMZone10S;
				initonly ProjectionInfo ^WGS1972UTMZone11N;
				initonly ProjectionInfo ^WGS1972UTMZone11S;
				initonly ProjectionInfo ^WGS1972UTMZone12N;
				initonly ProjectionInfo ^WGS1972UTMZone12S;
				initonly ProjectionInfo ^WGS1972UTMZone13N;
				initonly ProjectionInfo ^WGS1972UTMZone13S;
				initonly ProjectionInfo ^WGS1972UTMZone14N;
				initonly ProjectionInfo ^WGS1972UTMZone14S;
				initonly ProjectionInfo ^WGS1972UTMZone15N;
				initonly ProjectionInfo ^WGS1972UTMZone15S;
				initonly ProjectionInfo ^WGS1972UTMZone16N;
				initonly ProjectionInfo ^WGS1972UTMZone16S;
				initonly ProjectionInfo ^WGS1972UTMZone17N;
				initonly ProjectionInfo ^WGS1972UTMZone17S;
				initonly ProjectionInfo ^WGS1972UTMZone18N;
				initonly ProjectionInfo ^WGS1972UTMZone18S;
				initonly ProjectionInfo ^WGS1972UTMZone19N;
				initonly ProjectionInfo ^WGS1972UTMZone19S;
				initonly ProjectionInfo ^WGS1972UTMZone1N;
				initonly ProjectionInfo ^WGS1972UTMZone1S;
				initonly ProjectionInfo ^WGS1972UTMZone20N;
				initonly ProjectionInfo ^WGS1972UTMZone20S;
				initonly ProjectionInfo ^WGS1972UTMZone21N;
				initonly ProjectionInfo ^WGS1972UTMZone21S;
				initonly ProjectionInfo ^WGS1972UTMZone22N;
				initonly ProjectionInfo ^WGS1972UTMZone22S;
				initonly ProjectionInfo ^WGS1972UTMZone23N;
				initonly ProjectionInfo ^WGS1972UTMZone23S;
				initonly ProjectionInfo ^WGS1972UTMZone24N;
				initonly ProjectionInfo ^WGS1972UTMZone24S;
				initonly ProjectionInfo ^WGS1972UTMZone25N;
				initonly ProjectionInfo ^WGS1972UTMZone25S;
				initonly ProjectionInfo ^WGS1972UTMZone26N;
				initonly ProjectionInfo ^WGS1972UTMZone26S;
				initonly ProjectionInfo ^WGS1972UTMZone27N;
				initonly ProjectionInfo ^WGS1972UTMZone27S;
				initonly ProjectionInfo ^WGS1972UTMZone28N;
				initonly ProjectionInfo ^WGS1972UTMZone28S;
				initonly ProjectionInfo ^WGS1972UTMZone29N;
				initonly ProjectionInfo ^WGS1972UTMZone29S;
				initonly ProjectionInfo ^WGS1972UTMZone2N;
				initonly ProjectionInfo ^WGS1972UTMZone2S;
				initonly ProjectionInfo ^WGS1972UTMZone30N;
				initonly ProjectionInfo ^WGS1972UTMZone30S;
				initonly ProjectionInfo ^WGS1972UTMZone31N;
				initonly ProjectionInfo ^WGS1972UTMZone31S;
				initonly ProjectionInfo ^WGS1972UTMZone32N;
				initonly ProjectionInfo ^WGS1972UTMZone32S;
				initonly ProjectionInfo ^WGS1972UTMZone33N;
				initonly ProjectionInfo ^WGS1972UTMZone33S;
				initonly ProjectionInfo ^WGS1972UTMZone34N;
				initonly ProjectionInfo ^WGS1972UTMZone34S;
				initonly ProjectionInfo ^WGS1972UTMZone35N;
				initonly ProjectionInfo ^WGS1972UTMZone35S;
				initonly ProjectionInfo ^WGS1972UTMZone36N;
				initonly ProjectionInfo ^WGS1972UTMZone36S;
				initonly ProjectionInfo ^WGS1972UTMZone37N;
				initonly ProjectionInfo ^WGS1972UTMZone37S;
				initonly ProjectionInfo ^WGS1972UTMZone38N;
				initonly ProjectionInfo ^WGS1972UTMZone38S;
				initonly ProjectionInfo ^WGS1972UTMZone39N;
				initonly ProjectionInfo ^WGS1972UTMZone39S;
				initonly ProjectionInfo ^WGS1972UTMZone3N;
				initonly ProjectionInfo ^WGS1972UTMZone3S;
				initonly ProjectionInfo ^WGS1972UTMZone40N;
				initonly ProjectionInfo ^WGS1972UTMZone40S;
				initonly ProjectionInfo ^WGS1972UTMZone41N;
				initonly ProjectionInfo ^WGS1972UTMZone41S;
				initonly ProjectionInfo ^WGS1972UTMZone42N;
				initonly ProjectionInfo ^WGS1972UTMZone42S;
				initonly ProjectionInfo ^WGS1972UTMZone43N;
				initonly ProjectionInfo ^WGS1972UTMZone43S;
				initonly ProjectionInfo ^WGS1972UTMZone44N;
				initonly ProjectionInfo ^WGS1972UTMZone44S;
				initonly ProjectionInfo ^WGS1972UTMZone45N;
				initonly ProjectionInfo ^WGS1972UTMZone45S;
				initonly ProjectionInfo ^WGS1972UTMZone46N;
				initonly ProjectionInfo ^WGS1972UTMZone46S;
				initonly ProjectionInfo ^WGS1972UTMZone47N;
				initonly ProjectionInfo ^WGS1972UTMZone47S;
				initonly ProjectionInfo ^WGS1972UTMZone48N;
				initonly ProjectionInfo ^WGS1972UTMZone48S;
				initonly ProjectionInfo ^WGS1972UTMZone49N;
				initonly ProjectionInfo ^WGS1972UTMZone49S;
				initonly ProjectionInfo ^WGS1972UTMZone4N;
				initonly ProjectionInfo ^WGS1972UTMZone4S;
				initonly ProjectionInfo ^WGS1972UTMZone50N;
				initonly ProjectionInfo ^WGS1972UTMZone50S;
				initonly ProjectionInfo ^WGS1972UTMZone51N;
				initonly ProjectionInfo ^WGS1972UTMZone51S;
				initonly ProjectionInfo ^WGS1972UTMZone52N;
				initonly ProjectionInfo ^WGS1972UTMZone52S;
				initonly ProjectionInfo ^WGS1972UTMZone53N;
				initonly ProjectionInfo ^WGS1972UTMZone53S;
				initonly ProjectionInfo ^WGS1972UTMZone54N;
				initonly ProjectionInfo ^WGS1972UTMZone54S;
				initonly ProjectionInfo ^WGS1972UTMZone55N;
				initonly ProjectionInfo ^WGS1972UTMZone55S;
				initonly ProjectionInfo ^WGS1972UTMZone56N;
				initonly ProjectionInfo ^WGS1972UTMZone56S;
				initonly ProjectionInfo ^WGS1972UTMZone57N;
				initonly ProjectionInfo ^WGS1972UTMZone57S;
				initonly ProjectionInfo ^WGS1972UTMZone58N;
				initonly ProjectionInfo ^WGS1972UTMZone58S;
				initonly ProjectionInfo ^WGS1972UTMZone59N;
				initonly ProjectionInfo ^WGS1972UTMZone59S;
				initonly ProjectionInfo ^WGS1972UTMZone5N;
				initonly ProjectionInfo ^WGS1972UTMZone5S;
				initonly ProjectionInfo ^WGS1972UTMZone60N;
				initonly ProjectionInfo ^WGS1972UTMZone60S;
				initonly ProjectionInfo ^WGS1972UTMZone6N;
				initonly ProjectionInfo ^WGS1972UTMZone6S;
				initonly ProjectionInfo ^WGS1972UTMZone7N;
				initonly ProjectionInfo ^WGS1972UTMZone7S;
				initonly ProjectionInfo ^WGS1972UTMZone8N;
				initonly ProjectionInfo ^WGS1972UTMZone8S;
				initonly ProjectionInfo ^WGS1972UTMZone9N;
				initonly ProjectionInfo ^WGS1972UTMZone9S;


				#pragma endregion

				#pragma region Constructors

				/// <summary>
				/// Creates a new instance of UtmWgs1972
				/// </summary>
				UtmWgs1972();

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
