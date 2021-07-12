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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/14/2009 4:56:40 PM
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
			/// StatePlaneNad1927
			/// </summary>
			public ref class StatePlaneNad1927 : CoordinateSystemCategory
			{
				#pragma region Private Variables

			public:
				initonly ProjectionInfo ^NAD1927StatePlaneAlabamaEastFIPS0101;
				initonly ProjectionInfo ^NAD1927StatePlaneAlabamaWestFIPS0102;
				initonly ProjectionInfo ^NAD1927StatePlaneAlaska10FIPS5010;
				initonly ProjectionInfo ^NAD1927StatePlaneAlaska1FIPS5001;
				initonly ProjectionInfo ^NAD1927StatePlaneAlaska2FIPS5002;
				initonly ProjectionInfo ^NAD1927StatePlaneAlaska3FIPS5003;
				initonly ProjectionInfo ^NAD1927StatePlaneAlaska4FIPS5004;
				initonly ProjectionInfo ^NAD1927StatePlaneAlaska5FIPS5005;
				initonly ProjectionInfo ^NAD1927StatePlaneAlaska6FIPS5006;
				initonly ProjectionInfo ^NAD1927StatePlaneAlaska7FIPS5007;
				initonly ProjectionInfo ^NAD1927StatePlaneAlaska8FIPS5008;
				initonly ProjectionInfo ^NAD1927StatePlaneAlaska9FIPS5009;
				initonly ProjectionInfo ^NAD1927StatePlaneArizonaCentralFIPS0202;
				initonly ProjectionInfo ^NAD1927StatePlaneArizonaEastFIPS0201;
				initonly ProjectionInfo ^NAD1927StatePlaneArizonaWestFIPS0203;
				initonly ProjectionInfo ^NAD1927StatePlaneArkansasNorthFIPS0301;
				initonly ProjectionInfo ^NAD1927StatePlaneArkansasSouthFIPS0302;
				initonly ProjectionInfo ^NAD1927StatePlaneCaliforniaIFIPS0401;
				initonly ProjectionInfo ^NAD1927StatePlaneCaliforniaIIFIPS0402;
				initonly ProjectionInfo ^NAD1927StatePlaneCaliforniaIIIFIPS0403;
				initonly ProjectionInfo ^NAD1927StatePlaneCaliforniaIVFIPS0404;
				initonly ProjectionInfo ^NAD1927StatePlaneCaliforniaVFIPS0405;
				initonly ProjectionInfo ^NAD1927StatePlaneCaliforniaVIFIPS0406;
				initonly ProjectionInfo ^NAD1927StatePlaneCaliforniaVIIFIPS0407;
				initonly ProjectionInfo ^NAD1927StatePlaneColoradoCentralFIPS0502;
				initonly ProjectionInfo ^NAD1927StatePlaneColoradoNorthFIPS0501;
				initonly ProjectionInfo ^NAD1927StatePlaneColoradoSouthFIPS0503;
				initonly ProjectionInfo ^NAD1927StatePlaneConnecticutFIPS0600;
				initonly ProjectionInfo ^NAD1927StatePlaneDelawareFIPS0700;
				initonly ProjectionInfo ^NAD1927StatePlaneFloridaEastFIPS0901;
				initonly ProjectionInfo ^NAD1927StatePlaneFloridaNorthFIPS0903;
				initonly ProjectionInfo ^NAD1927StatePlaneFloridaWestFIPS0902;
				initonly ProjectionInfo ^NAD1927StatePlaneGeorgiaEastFIPS1001;
				initonly ProjectionInfo ^NAD1927StatePlaneGeorgiaWestFIPS1002;
				initonly ProjectionInfo ^NAD1927StatePlaneGuamFIPS5400;
				initonly ProjectionInfo ^NAD1927StatePlaneIdahoCentralFIPS1102;
				initonly ProjectionInfo ^NAD1927StatePlaneIdahoEastFIPS1101;
				initonly ProjectionInfo ^NAD1927StatePlaneIdahoWestFIPS1103;
				initonly ProjectionInfo ^NAD1927StatePlaneIllinoisEastFIPS1201;
				initonly ProjectionInfo ^NAD1927StatePlaneIllinoisWestFIPS1202;
				initonly ProjectionInfo ^NAD1927StatePlaneIndianaEastFIPS1301;
				initonly ProjectionInfo ^NAD1927StatePlaneIndianaWestFIPS1302;
				initonly ProjectionInfo ^NAD1927StatePlaneIowaNorthFIPS1401;
				initonly ProjectionInfo ^NAD1927StatePlaneIowaSouthFIPS1402;
				initonly ProjectionInfo ^NAD1927StatePlaneKansasNorthFIPS1501;
				initonly ProjectionInfo ^NAD1927StatePlaneKansasSouthFIPS1502;
				initonly ProjectionInfo ^NAD1927StatePlaneKentuckyNorthFIPS1601;
				initonly ProjectionInfo ^NAD1927StatePlaneKentuckySouthFIPS1602;
				initonly ProjectionInfo ^NAD1927StatePlaneLouisianaNorthFIPS1701;
				initonly ProjectionInfo ^NAD1927StatePlaneLouisianaSouthFIPS1702;
				initonly ProjectionInfo ^NAD1927StatePlaneMaineEastFIPS1801;
				initonly ProjectionInfo ^NAD1927StatePlaneMaineWestFIPS1802;
				initonly ProjectionInfo ^NAD1927StatePlaneMarylandFIPS1900;
				initonly ProjectionInfo ^NAD1927StatePlaneMassachusettsIslandFIPS2002;
				initonly ProjectionInfo ^NAD1927StatePlaneMassachusettsMainlandFIPS2001;
				initonly ProjectionInfo ^NAD1927StatePlaneMichiganCentralFIPS2112;
				initonly ProjectionInfo ^NAD1927StatePlaneMichiganNorthFIPS2111;
				initonly ProjectionInfo ^NAD1927StatePlaneMichiganSouthFIPS2113;
				initonly ProjectionInfo ^NAD1927StatePlaneMinnesotaCentralFIPS2202;
				initonly ProjectionInfo ^NAD1927StatePlaneMinnesotaNorthFIPS2201;
				initonly ProjectionInfo ^NAD1927StatePlaneMinnesotaSouthFIPS2203;
				initonly ProjectionInfo ^NAD1927StatePlaneMississippiEastFIPS2301;
				initonly ProjectionInfo ^NAD1927StatePlaneMississippiWestFIPS2302;
				initonly ProjectionInfo ^NAD1927StatePlaneMissouriCentralFIPS2402;
				initonly ProjectionInfo ^NAD1927StatePlaneMissouriEastFIPS2401;
				initonly ProjectionInfo ^NAD1927StatePlaneMissouriWestFIPS2403;
				initonly ProjectionInfo ^NAD1927StatePlaneMontanaCentralFIPS2502;
				initonly ProjectionInfo ^NAD1927StatePlaneMontanaNorthFIPS2501;
				initonly ProjectionInfo ^NAD1927StatePlaneMontanaSouthFIPS2503;
				initonly ProjectionInfo ^NAD1927StatePlaneNebraskaNorthFIPS2601;
				initonly ProjectionInfo ^NAD1927StatePlaneNebraskaSouthFIPS2602;
				initonly ProjectionInfo ^NAD1927StatePlaneNevadaCentralFIPS2702;
				initonly ProjectionInfo ^NAD1927StatePlaneNevadaEastFIPS2701;
				initonly ProjectionInfo ^NAD1927StatePlaneNevadaWestFIPS2703;
				initonly ProjectionInfo ^NAD1927StatePlaneNewHampshireFIPS2800;
				initonly ProjectionInfo ^NAD1927StatePlaneNewJerseyFIPS2900;
				initonly ProjectionInfo ^NAD1927StatePlaneNewMexicoCentralFIPS3002;
				initonly ProjectionInfo ^NAD1927StatePlaneNewMexicoEastFIPS3001;
				initonly ProjectionInfo ^NAD1927StatePlaneNewMexicoWestFIPS3003;
				initonly ProjectionInfo ^NAD1927StatePlaneNewYorkCentralFIPS3102;
				initonly ProjectionInfo ^NAD1927StatePlaneNewYorkEastFIPS3101;
				initonly ProjectionInfo ^NAD1927StatePlaneNewYorkLongIslandFIPS3104;
				initonly ProjectionInfo ^NAD1927StatePlaneNewYorkWestFIPS3103;
				initonly ProjectionInfo ^NAD1927StatePlaneNorthCarolinaFIPS3200;
				initonly ProjectionInfo ^NAD1927StatePlaneNorthDakotaNorthFIPS3301;
				initonly ProjectionInfo ^NAD1927StatePlaneNorthDakotaSouthFIPS3302;
				initonly ProjectionInfo ^NAD1927StatePlaneOhioNorthFIPS3401;
				initonly ProjectionInfo ^NAD1927StatePlaneOhioSouthFIPS3402;
				initonly ProjectionInfo ^NAD1927StatePlaneOklahomaNorthFIPS3501;
				initonly ProjectionInfo ^NAD1927StatePlaneOklahomaSouthFIPS3502;
				initonly ProjectionInfo ^NAD1927StatePlaneOregonNorthFIPS3601;
				initonly ProjectionInfo ^NAD1927StatePlaneOregonSouthFIPS3602;
				initonly ProjectionInfo ^NAD1927StatePlanePennsylvaniaNorthFIPS3701;
				initonly ProjectionInfo ^NAD1927StatePlanePennsylvaniaSouthFIPS3702;
				initonly ProjectionInfo ^NAD1927StatePlanePuertoRicoFIPS5201;
				initonly ProjectionInfo ^NAD1927StatePlaneRhodeIslandFIPS3800;
				initonly ProjectionInfo ^NAD1927StatePlaneSouthCarolinaNorthFIPS3901;
				initonly ProjectionInfo ^NAD1927StatePlaneSouthCarolinaSouthFIPS3902;
				initonly ProjectionInfo ^NAD1927StatePlaneSouthDakotaNorthFIPS4001;
				initonly ProjectionInfo ^NAD1927StatePlaneSouthDakotaSouthFIPS4002;
				initonly ProjectionInfo ^NAD1927StatePlaneTennesseeFIPS4100;
				initonly ProjectionInfo ^NAD1927StatePlaneTexasCentralFIPS4203;
				initonly ProjectionInfo ^NAD1927StatePlaneTexasNorthCentralFIPS4202;
				initonly ProjectionInfo ^NAD1927StatePlaneTexasNorthFIPS4201;
				initonly ProjectionInfo ^NAD1927StatePlaneTexasSouthCentralFIPS4204;
				initonly ProjectionInfo ^NAD1927StatePlaneTexasSouthFIPS4205;
				initonly ProjectionInfo ^NAD1927StatePlaneUtahCentralFIPS4302;
				initonly ProjectionInfo ^NAD1927StatePlaneUtahNorthFIPS4301;
				initonly ProjectionInfo ^NAD1927StatePlaneUtahSouthFIPS4303;
				initonly ProjectionInfo ^NAD1927StatePlaneVermontFIPS3400;
				initonly ProjectionInfo ^NAD1927StatePlaneVirginiaNorthFIPS4501;
				initonly ProjectionInfo ^NAD1927StatePlaneVirginiaSouthFIPS4502;
				initonly ProjectionInfo ^NAD1927StatePlaneWashingtonNorthFIPS4601;
				initonly ProjectionInfo ^NAD1927StatePlaneWashingtonSouthFIPS4602;
				initonly ProjectionInfo ^NAD1927StatePlaneWestVirginiaNorthFIPS4701;
				initonly ProjectionInfo ^NAD1927StatePlaneWestVirginiaSouthFIPS4702;
				initonly ProjectionInfo ^NAD1927StatePlaneWisconsinCentralFIPS4802;
				initonly ProjectionInfo ^NAD1927StatePlaneWisconsinNorthFIPS4801;
				initonly ProjectionInfo ^NAD1927StatePlaneWisconsinSouthFIPS4803;
				initonly ProjectionInfo ^NAD1927StatePlaneWyomingEastCentralFIPS4902;
				initonly ProjectionInfo ^NAD1927StatePlaneWyomingEastFIPS4901;
				initonly ProjectionInfo ^NAD1927StatePlaneWyomingWestCentralFIPS4903;
				initonly ProjectionInfo ^NAD1927StatePlaneWyomingWestFIPS4904;


				#pragma endregion

				#pragma region Constructors

				/// <summary>
				/// Creates a new instance of StatePlaneNad1927
				/// </summary>
				StatePlaneNad1927();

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
