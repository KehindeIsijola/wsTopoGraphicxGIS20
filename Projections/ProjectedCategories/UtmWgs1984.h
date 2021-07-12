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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/14/2009 5:11:31 PM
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
			/// UtmWgs1984
			/// </summary>
			public ref class UtmWgs1984 : CoordinateSystemCategory
			{
				#pragma region Private Variables

			public:
				initonly ProjectionInfo ^WGS1984ComplexUTMZone20N;
				initonly ProjectionInfo ^WGS1984ComplexUTMZone21N;
				initonly ProjectionInfo ^WGS1984ComplexUTMZone22N;
				initonly ProjectionInfo ^WGS1984ComplexUTMZone23N;
				initonly ProjectionInfo ^WGS1984ComplexUTMZone24N;
				initonly ProjectionInfo ^WGS1984ComplexUTMZone25N;
				initonly ProjectionInfo ^WGS1984ComplexUTMZone26N;
				initonly ProjectionInfo ^WGS1984ComplexUTMZone27N;
				initonly ProjectionInfo ^WGS1984ComplexUTMZone28N;
				initonly ProjectionInfo ^WGS1984ComplexUTMZone29N;
				initonly ProjectionInfo ^WGS1984ComplexUTMZone30N;
				initonly ProjectionInfo ^WGS1984UTMZone10N;
				initonly ProjectionInfo ^WGS1984UTMZone10S;
				initonly ProjectionInfo ^WGS1984UTMZone11N;
				initonly ProjectionInfo ^WGS1984UTMZone11S;
				initonly ProjectionInfo ^WGS1984UTMZone12N;
				initonly ProjectionInfo ^WGS1984UTMZone12S;
				initonly ProjectionInfo ^WGS1984UTMZone13N;
				initonly ProjectionInfo ^WGS1984UTMZone13S;
				initonly ProjectionInfo ^WGS1984UTMZone14N;
				initonly ProjectionInfo ^WGS1984UTMZone14S;
				initonly ProjectionInfo ^WGS1984UTMZone15N;
				initonly ProjectionInfo ^WGS1984UTMZone15S;
				initonly ProjectionInfo ^WGS1984UTMZone16N;
				initonly ProjectionInfo ^WGS1984UTMZone16S;
				initonly ProjectionInfo ^WGS1984UTMZone17N;
				initonly ProjectionInfo ^WGS1984UTMZone17S;
				initonly ProjectionInfo ^WGS1984UTMZone18N;
				initonly ProjectionInfo ^WGS1984UTMZone18S;
				initonly ProjectionInfo ^WGS1984UTMZone19N;
				initonly ProjectionInfo ^WGS1984UTMZone19S;
				initonly ProjectionInfo ^WGS1984UTMZone1N;
				initonly ProjectionInfo ^WGS1984UTMZone1S;
				initonly ProjectionInfo ^WGS1984UTMZone20N;
				initonly ProjectionInfo ^WGS1984UTMZone20S;
				initonly ProjectionInfo ^WGS1984UTMZone21N;
				initonly ProjectionInfo ^WGS1984UTMZone21S;
				initonly ProjectionInfo ^WGS1984UTMZone22N;
				initonly ProjectionInfo ^WGS1984UTMZone22S;
				initonly ProjectionInfo ^WGS1984UTMZone23N;
				initonly ProjectionInfo ^WGS1984UTMZone23S;
				initonly ProjectionInfo ^WGS1984UTMZone24N;
				initonly ProjectionInfo ^WGS1984UTMZone24S;
				initonly ProjectionInfo ^WGS1984UTMZone25N;
				initonly ProjectionInfo ^WGS1984UTMZone25S;
				initonly ProjectionInfo ^WGS1984UTMZone26N;
				initonly ProjectionInfo ^WGS1984UTMZone26S;
				initonly ProjectionInfo ^WGS1984UTMZone27N;
				initonly ProjectionInfo ^WGS1984UTMZone27S;
				initonly ProjectionInfo ^WGS1984UTMZone28N;
				initonly ProjectionInfo ^WGS1984UTMZone28S;
				initonly ProjectionInfo ^WGS1984UTMZone29N;
				initonly ProjectionInfo ^WGS1984UTMZone29S;
				initonly ProjectionInfo ^WGS1984UTMZone2N;
				initonly ProjectionInfo ^WGS1984UTMZone2S;
				initonly ProjectionInfo ^WGS1984UTMZone30N;
				initonly ProjectionInfo ^WGS1984UTMZone30S;
				initonly ProjectionInfo ^WGS1984UTMZone31N;
				initonly ProjectionInfo ^WGS1984UTMZone31S;
				initonly ProjectionInfo ^WGS1984UTMZone32N;
				initonly ProjectionInfo ^WGS1984UTMZone32S;
				initonly ProjectionInfo ^WGS1984UTMZone33N;
				initonly ProjectionInfo ^WGS1984UTMZone33S;
				initonly ProjectionInfo ^WGS1984UTMZone34N;
				initonly ProjectionInfo ^WGS1984UTMZone34S;
				initonly ProjectionInfo ^WGS1984UTMZone35N;
				initonly ProjectionInfo ^WGS1984UTMZone35S;
				initonly ProjectionInfo ^WGS1984UTMZone36N;
				initonly ProjectionInfo ^WGS1984UTMZone36S;
				initonly ProjectionInfo ^WGS1984UTMZone37N;
				initonly ProjectionInfo ^WGS1984UTMZone37S;
				initonly ProjectionInfo ^WGS1984UTMZone38N;
				initonly ProjectionInfo ^WGS1984UTMZone38S;
				initonly ProjectionInfo ^WGS1984UTMZone39N;
				initonly ProjectionInfo ^WGS1984UTMZone39S;
				initonly ProjectionInfo ^WGS1984UTMZone3N;
				initonly ProjectionInfo ^WGS1984UTMZone3S;
				initonly ProjectionInfo ^WGS1984UTMZone40N;
				initonly ProjectionInfo ^WGS1984UTMZone40S;
				initonly ProjectionInfo ^WGS1984UTMZone41N;
				initonly ProjectionInfo ^WGS1984UTMZone41S;
				initonly ProjectionInfo ^WGS1984UTMZone42N;
				initonly ProjectionInfo ^WGS1984UTMZone42S;
				initonly ProjectionInfo ^WGS1984UTMZone43N;
				initonly ProjectionInfo ^WGS1984UTMZone43S;
				initonly ProjectionInfo ^WGS1984UTMZone44N;
				initonly ProjectionInfo ^WGS1984UTMZone44S;
				initonly ProjectionInfo ^WGS1984UTMZone45N;
				initonly ProjectionInfo ^WGS1984UTMZone45S;
				initonly ProjectionInfo ^WGS1984UTMZone46N;
				initonly ProjectionInfo ^WGS1984UTMZone46S;
				initonly ProjectionInfo ^WGS1984UTMZone47N;
				initonly ProjectionInfo ^WGS1984UTMZone47S;
				initonly ProjectionInfo ^WGS1984UTMZone48N;
				initonly ProjectionInfo ^WGS1984UTMZone48S;
				initonly ProjectionInfo ^WGS1984UTMZone49N;
				initonly ProjectionInfo ^WGS1984UTMZone49S;
				initonly ProjectionInfo ^WGS1984UTMZone4N;
				initonly ProjectionInfo ^WGS1984UTMZone4S;
				initonly ProjectionInfo ^WGS1984UTMZone50N;
				initonly ProjectionInfo ^WGS1984UTMZone50S;
				initonly ProjectionInfo ^WGS1984UTMZone51N;
				initonly ProjectionInfo ^WGS1984UTMZone51S;
				initonly ProjectionInfo ^WGS1984UTMZone52N;
				initonly ProjectionInfo ^WGS1984UTMZone52S;
				initonly ProjectionInfo ^WGS1984UTMZone53N;
				initonly ProjectionInfo ^WGS1984UTMZone53S;
				initonly ProjectionInfo ^WGS1984UTMZone54N;
				initonly ProjectionInfo ^WGS1984UTMZone54S;
				initonly ProjectionInfo ^WGS1984UTMZone55N;
				initonly ProjectionInfo ^WGS1984UTMZone55S;
				initonly ProjectionInfo ^WGS1984UTMZone56N;
				initonly ProjectionInfo ^WGS1984UTMZone56S;
				initonly ProjectionInfo ^WGS1984UTMZone57N;
				initonly ProjectionInfo ^WGS1984UTMZone57S;
				initonly ProjectionInfo ^WGS1984UTMZone58N;
				initonly ProjectionInfo ^WGS1984UTMZone58S;
				initonly ProjectionInfo ^WGS1984UTMZone59N;
				initonly ProjectionInfo ^WGS1984UTMZone59S;
				initonly ProjectionInfo ^WGS1984UTMZone5N;
				initonly ProjectionInfo ^WGS1984UTMZone5S;
				initonly ProjectionInfo ^WGS1984UTMZone60N;
				initonly ProjectionInfo ^WGS1984UTMZone60S;
				initonly ProjectionInfo ^WGS1984UTMZone6N;
				initonly ProjectionInfo ^WGS1984UTMZone6S;
				initonly ProjectionInfo ^WGS1984UTMZone7N;
				initonly ProjectionInfo ^WGS1984UTMZone7S;
				initonly ProjectionInfo ^WGS1984UTMZone8N;
				initonly ProjectionInfo ^WGS1984UTMZone8S;
				initonly ProjectionInfo ^WGS1984UTMZone9N;
				initonly ProjectionInfo ^WGS1984UTMZone9S;


				#pragma endregion

				#pragma region Constructors

				/// <summary>
				/// Creates a new instance of UtmWgs1984
				/// </summary>
				UtmWgs1984();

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
