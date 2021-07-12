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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/14/2009 4:59:34 PM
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
			/// StatePlaneNad1983Feet
			/// </summary>
			public ref class StatePlaneNad1983Feet : CoordinateSystemCategory
			{
				#pragma region Private Variables

			public:
				initonly ProjectionInfo ^NAD1983StatePlaneAlabamaEastFIPS0101Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneAlabamaWestFIPS0102Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneAlaska10FIPS5010Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneAlaska1FIPS5001Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneAlaska2FIPS5002Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneAlaska3FIPS5003Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneAlaska4FIPS5004Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneAlaska5FIPS5005Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneAlaska6FIPS5006Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneAlaska7FIPS5007Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneAlaska8FIPS5008Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneAlaska9FIPS5009Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneArizonaCentralFIPS0202Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneArizonaEastFIPS0201Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneArizonaWestFIPS0203Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneArkansasNorthFIPS0301Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneArkansasSouthFIPS0302Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneCaliforniaIFIPS0401Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneCaliforniaIIFIPS0402Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneCaliforniaIIIFIPS0403Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneCaliforniaIVFIPS0404Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneCaliforniaVFIPS0405Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneCaliforniaVIFIPS0406Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneColoradoCentralFIPS0502Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneColoradoNorthFIPS0501Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneColoradoSouthFIPS0503Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneConnecticutFIPS0600Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneDelawareFIPS0700Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneFloridaEastFIPS0901Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneFloridaNorthFIPS0903Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneFloridaWestFIPS0902Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneGeorgiaEastFIPS1001Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneGeorgiaWestFIPS1002Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneGuamFIPS5400Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneHawaii1FIPS5101Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneHawaii2FIPS5102Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneHawaii3FIPS5103Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneHawaii4FIPS5104Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneHawaii5FIPS5105Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneIdahoCentralFIPS1102Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneIdahoEastFIPS1101Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneIdahoWestFIPS1103Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneIllinoisEastFIPS1201Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneIllinoisWestFIPS1202Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneIndianaEastFIPS1301Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneIndianaWestFIPS1302Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneIowaNorthFIPS1401Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneIowaSouthFIPS1402Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneKansasNorthFIPS1501Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneKansasSouthFIPS1502Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneKentuckyFIPS1600Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneKentuckyNorthFIPS1601Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneKentuckySouthFIPS1602Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneLouisianaNorthFIPS1701Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneLouisianaSouthFIPS1702Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneMaineEastFIPS1801Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneMaineWestFIPS1802Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneMarylandFIPS1900Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneMassachusettsIslandFIPS2002Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneMassachusettsMainlandFIPS2001Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneMichiganCentralFIPS2112Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneMichiganNorthFIPS2111Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneMichiganSouthFIPS2113Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneMinnesotaCentralFIPS2202Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneMinnesotaNorthFIPS2201Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneMinnesotaSouthFIPS2203Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneMississippiEastFIPS2301Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneMississippiWestFIPS2302Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneMissouriCentralFIPS2402Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneMissouriEastFIPS2401Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneMissouriWestFIPS2403Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneMontanaFIPS2500Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneNebraskaFIPS2600Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneNevadaCentralFIPS2702Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneNevadaEastFIPS2701Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneNevadaWestFIPS2703Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneNewHampshireFIPS2800Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneNewJerseyFIPS2900Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneNewMexicoCentralFIPS3002Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneNewMexicoEastFIPS3001Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneNewMexicoWestFIPS3003Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneNewYorkCentralFIPS3102Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneNewYorkEastFIPS3101Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneNewYorkLongIslandFIPS3104Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneNewYorkWestFIPS3103Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneNorthCarolinaFIPS3200Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneNorthDakotaNorthFIPS3301Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneNorthDakotaSouthFIPS3302Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneOhioNorthFIPS3401Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneOhioSouthFIPS3402Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneOklahomaNorthFIPS3501Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneOklahomaSouthFIPS3502Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneOregonNorthFIPS3601Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneOregonSouthFIPS3602Feet;
				initonly ProjectionInfo ^NAD1983StatePlanePennsylvaniaNorthFIPS3701Feet;
				initonly ProjectionInfo ^NAD1983StatePlanePennsylvaniaSouthFIPS3702Feet;
				initonly ProjectionInfo ^NAD1983StatePlanePRVirginIslandsFIPS5200Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneRhodeIslandFIPS3800Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneSouthCarolinaFIPS3900Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneSouthDakotaNorthFIPS4001Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneSouthDakotaSouthFIPS4002Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneTennesseeFIPS4100Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneTexasCentralFIPS4203Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneTexasNorthCentralFIPS4202Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneTexasNorthFIPS4201Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneTexasSouthCentralFIPS4204Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneTexasSouthFIPS4205Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneUtahCentralFIPS4302Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneUtahNorthFIPS4301Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneUtahSouthFIPS4303Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneVermontFIPS4400Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneVirginiaNorthFIPS4501Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneVirginiaSouthFIPS4502Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneWashingtonNorthFIPS4601Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneWashingtonSouthFIPS4602Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneWestVirginiaNorthFIPS4701Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneWestVirginiaSouthFIPS4702Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneWisconsinCentralFIPS4802Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneWisconsinNorthFIPS4801Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneWisconsinSouthFIPS4803Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneWyomingEastCentralFIPS4902Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneWyomingEastFIPS4901Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneWyomingWestCentralFIPS4903Feet;
				initonly ProjectionInfo ^NAD1983StatePlaneWyomingWestFIPS4904Feet;


				#pragma endregion

				#pragma region Constructors

				/// <summary>
				/// Creates a new instance of StatePlaneNad1983Feet
				/// </summary>
				StatePlaneNad1983Feet();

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
