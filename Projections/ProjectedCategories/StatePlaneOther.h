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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/14/2009 5:04:41 PM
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
			/// StatePlaneOther
			/// </summary>
			public ref class StatePlaneOther : CoordinateSystemCategory
			{
				#pragma region Private Variables

			public:
				initonly ProjectionInfo ^AmericanSamoa1962StatePlaneAmericanSamoaFIPS5300;
				initonly ProjectionInfo ^NAD1983HARNGuamMapGrid;
				initonly ProjectionInfo ^NAD1983HARNUTMZone2S;
				initonly ProjectionInfo ^NADMichiganStatePlaneMichiganCentralFIPS2112;
				initonly ProjectionInfo ^NADMichiganStatePlaneMichiganCentralOldFIPS2102;
				initonly ProjectionInfo ^NADMichiganStatePlaneMichiganEastOldFIPS2101;
				initonly ProjectionInfo ^NADMichiganStatePlaneMichiganNorthFIPS2111;
				initonly ProjectionInfo ^NADMichiganStatePlaneMichiganSouthFIPS2113;
				initonly ProjectionInfo ^NADMichiganStatePlaneMichiganWestOldFIPS2103;
				initonly ProjectionInfo ^OldHawaiianStatePlaneHawaii1FIPS5101;
				initonly ProjectionInfo ^OldHawaiianStatePlaneHawaii2FIPS5102;
				initonly ProjectionInfo ^OldHawaiianStatePlaneHawaii3FIPS5103;
				initonly ProjectionInfo ^OldHawaiianStatePlaneHawaii4FIPS5104;
				initonly ProjectionInfo ^OldHawaiianStatePlaneHawaii5FIPS5105;
				initonly ProjectionInfo ^PuertoRicoStatePlanePuertoRicoFIPS5201;
				initonly ProjectionInfo ^PuertoRicoStatePlaneVirginIslandsStCroixFIPS5202;


				#pragma endregion

				#pragma region Constructors

				/// <summary>
				/// Creates a new instance of StatePlaneOther
				/// </summary>
				StatePlaneOther();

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
