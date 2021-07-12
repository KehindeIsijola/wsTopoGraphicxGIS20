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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/14/2009 4:57:57 PM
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
			/// StatePlaneNad1983
			/// </summary>
			public ref class StatePlaneNad1983 : CoordinateSystemCategory
			{
				#pragma region Private Variables

				///<summary>
				/// Michigan Geo Ref 2008
				///</summary>
			public:
				initonly ProjectionInfo ^MichiganGeoRef2008;

				///<summary>
				///</summary>
				initonly ProjectionInfo ^NAD1983Maine2000CentralZone;

				initonly ProjectionInfo ^NAD1983Maine2000EastZone;
				initonly ProjectionInfo ^NAD1983Maine2000WestZone;
				initonly ProjectionInfo ^NAD1983StatePlaneAlabamaEastFIPS0101;
				initonly ProjectionInfo ^NAD1983StatePlaneAlabamaWestFIPS0102;
				initonly ProjectionInfo ^NAD1983StatePlaneAlaska10FIPS5010;
				initonly ProjectionInfo ^NAD1983StatePlaneAlaska1FIPS5001;
				initonly ProjectionInfo ^NAD1983StatePlaneAlaska2FIPS5002;
				initonly ProjectionInfo ^NAD1983StatePlaneAlaska3FIPS5003;
				initonly ProjectionInfo ^NAD1983StatePlaneAlaska4FIPS5004;
				initonly ProjectionInfo ^NAD1983StatePlaneAlaska5FIPS5005;
				initonly ProjectionInfo ^NAD1983StatePlaneAlaska6FIPS5006;
				initonly ProjectionInfo ^NAD1983StatePlaneAlaska7FIPS5007;
				initonly ProjectionInfo ^NAD1983StatePlaneAlaska8FIPS5008;
				initonly ProjectionInfo ^NAD1983StatePlaneAlaska9FIPS5009;
				initonly ProjectionInfo ^NAD1983StatePlaneArizonaCentralFIPS0202;
				initonly ProjectionInfo ^NAD1983StatePlaneArizonaEastFIPS0201;
				initonly ProjectionInfo ^NAD1983StatePlaneArizonaWestFIPS0203;
				initonly ProjectionInfo ^NAD1983StatePlaneArkansasNorthFIPS0301;
				initonly ProjectionInfo ^NAD1983StatePlaneArkansasSouthFIPS0302;
				initonly ProjectionInfo ^NAD1983StatePlaneCaliforniaIFIPS0401;
				initonly ProjectionInfo ^NAD1983StatePlaneCaliforniaIIFIPS0402;
				initonly ProjectionInfo ^NAD1983StatePlaneCaliforniaIIIFIPS0403;
				initonly ProjectionInfo ^NAD1983StatePlaneCaliforniaIVFIPS0404;
				initonly ProjectionInfo ^NAD1983StatePlaneCaliforniaVFIPS0405;
				initonly ProjectionInfo ^NAD1983StatePlaneCaliforniaVIFIPS0406;
				initonly ProjectionInfo ^NAD1983StatePlaneColoradoCentralFIPS0502;
				initonly ProjectionInfo ^NAD1983StatePlaneColoradoNorthFIPS0501;
				initonly ProjectionInfo ^NAD1983StatePlaneColoradoSouthFIPS0503;
				initonly ProjectionInfo ^NAD1983StatePlaneConnecticutFIPS0600;
				initonly ProjectionInfo ^NAD1983StatePlaneDelawareFIPS0700;
				initonly ProjectionInfo ^NAD1983StatePlaneFloridaEastFIPS0901;
				initonly ProjectionInfo ^NAD1983StatePlaneFloridaNorthFIPS0903;
				initonly ProjectionInfo ^NAD1983StatePlaneFloridaWestFIPS0902;
				initonly ProjectionInfo ^NAD1983StatePlaneGeorgiaEastFIPS1001;
				initonly ProjectionInfo ^NAD1983StatePlaneGeorgiaWestFIPS1002;
				initonly ProjectionInfo ^NAD1983StatePlaneGuamFIPS5400;
				initonly ProjectionInfo ^NAD1983StatePlaneHawaii1FIPS5101;
				initonly ProjectionInfo ^NAD1983StatePlaneHawaii2FIPS5102;
				initonly ProjectionInfo ^NAD1983StatePlaneHawaii3FIPS5103;
				initonly ProjectionInfo ^NAD1983StatePlaneHawaii4FIPS5104;
				initonly ProjectionInfo ^NAD1983StatePlaneHawaii5FIPS5105;
				initonly ProjectionInfo ^NAD1983StatePlaneIdahoCentralFIPS1102;
				initonly ProjectionInfo ^NAD1983StatePlaneIdahoEastFIPS1101;
				initonly ProjectionInfo ^NAD1983StatePlaneIdahoWestFIPS1103;
				initonly ProjectionInfo ^NAD1983StatePlaneIllinoisEastFIPS1201;
				initonly ProjectionInfo ^NAD1983StatePlaneIllinoisWestFIPS1202;
				initonly ProjectionInfo ^NAD1983StatePlaneIndianaEastFIPS1301;
				initonly ProjectionInfo ^NAD1983StatePlaneIndianaWestFIPS1302;
				initonly ProjectionInfo ^NAD1983StatePlaneIowaNorthFIPS1401;
				initonly ProjectionInfo ^NAD1983StatePlaneIowaSouthFIPS1402;
				initonly ProjectionInfo ^NAD1983StatePlaneKansasNorthFIPS1501;
				initonly ProjectionInfo ^NAD1983StatePlaneKansasSouthFIPS1502;
				initonly ProjectionInfo ^NAD1983StatePlaneKentuckyFIPS1600;
				initonly ProjectionInfo ^NAD1983StatePlaneKentuckyNorthFIPS1601;
				initonly ProjectionInfo ^NAD1983StatePlaneKentuckySouthFIPS1602;
				initonly ProjectionInfo ^NAD1983StatePlaneLouisianaNorthFIPS1701;
				initonly ProjectionInfo ^NAD1983StatePlaneLouisianaSouthFIPS1702;
				initonly ProjectionInfo ^NAD1983StatePlaneMaineEastFIPS1801;
				initonly ProjectionInfo ^NAD1983StatePlaneMaineWestFIPS1802;
				initonly ProjectionInfo ^NAD1983StatePlaneMarylandFIPS1900;
				initonly ProjectionInfo ^NAD1983StatePlaneMassachusettsIslandFIPS2002;
				initonly ProjectionInfo ^NAD1983StatePlaneMassachusettsMainlandFIPS2001;
				initonly ProjectionInfo ^NAD1983StatePlaneMichiganCentralFIPS2112;
				initonly ProjectionInfo ^NAD1983StatePlaneMichiganNorthFIPS2111;
				initonly ProjectionInfo ^NAD1983StatePlaneMichiganSouthFIPS2113;
				initonly ProjectionInfo ^NAD1983StatePlaneMinnesotaCentralFIPS2202;
				initonly ProjectionInfo ^NAD1983StatePlaneMinnesotaNorthFIPS2201;
				initonly ProjectionInfo ^NAD1983StatePlaneMinnesotaSouthFIPS2203;
				initonly ProjectionInfo ^NAD1983StatePlaneMississippiEastFIPS2301;
				initonly ProjectionInfo ^NAD1983StatePlaneMississippiWestFIPS2302;
				initonly ProjectionInfo ^NAD1983StatePlaneMissouriCentralFIPS2402;
				initonly ProjectionInfo ^NAD1983StatePlaneMissouriEastFIPS2401;
				initonly ProjectionInfo ^NAD1983StatePlaneMissouriWestFIPS2403;
				initonly ProjectionInfo ^NAD1983StatePlaneMontanaFIPS2500;
				initonly ProjectionInfo ^NAD1983StatePlaneNebraskaFIPS2600;
				initonly ProjectionInfo ^NAD1983StatePlaneNevadaCentralFIPS2702;
				initonly ProjectionInfo ^NAD1983StatePlaneNevadaEastFIPS2701;
				initonly ProjectionInfo ^NAD1983StatePlaneNevadaWestFIPS2703;
				initonly ProjectionInfo ^NAD1983StatePlaneNewHampshireFIPS2800;
				initonly ProjectionInfo ^NAD1983StatePlaneNewJerseyFIPS2900;
				initonly ProjectionInfo ^NAD1983StatePlaneNewMexicoCentralFIPS3002;
				initonly ProjectionInfo ^NAD1983StatePlaneNewMexicoEastFIPS3001;
				initonly ProjectionInfo ^NAD1983StatePlaneNewMexicoWestFIPS3003;
				initonly ProjectionInfo ^NAD1983StatePlaneNewYorkCentralFIPS3102;
				initonly ProjectionInfo ^NAD1983StatePlaneNewYorkEastFIPS3101;
				initonly ProjectionInfo ^NAD1983StatePlaneNewYorkLongIslandFIPS3104;
				initonly ProjectionInfo ^NAD1983StatePlaneNewYorkWestFIPS3103;
				initonly ProjectionInfo ^NAD1983StatePlaneNorthCarolinaFIPS3200;
				initonly ProjectionInfo ^NAD1983StatePlaneNorthDakotaNorthFIPS3301;
				initonly ProjectionInfo ^NAD1983StatePlaneNorthDakotaSouthFIPS3302;
				initonly ProjectionInfo ^NAD1983StatePlaneOhioNorthFIPS3401;
				initonly ProjectionInfo ^NAD1983StatePlaneOhioSouthFIPS3402;
				initonly ProjectionInfo ^NAD1983StatePlaneOklahomaNorthFIPS3501;
				initonly ProjectionInfo ^NAD1983StatePlaneOklahomaSouthFIPS3502;
				initonly ProjectionInfo ^NAD1983StatePlaneOregonNorthFIPS3601;
				initonly ProjectionInfo ^NAD1983StatePlaneOregonSouthFIPS3602;
				initonly ProjectionInfo ^NAD1983StatePlanePennsylvaniaNorthFIPS3701;
				initonly ProjectionInfo ^NAD1983StatePlanePennsylvaniaSouthFIPS3702;
				initonly ProjectionInfo ^NAD1983StatePlanePuertoRicoVirginIslandsFIPS5200;
				initonly ProjectionInfo ^NAD1983StatePlaneRhodeIslandFIPS3800;
				initonly ProjectionInfo ^NAD1983StatePlaneSouthCarolinaFIPS3900;
				initonly ProjectionInfo ^NAD1983StatePlaneSouthDakotaNorthFIPS4001;
				initonly ProjectionInfo ^NAD1983StatePlaneSouthDakotaSouthFIPS4002;
				initonly ProjectionInfo ^NAD1983StatePlaneTennesseeFIPS4100;
				initonly ProjectionInfo ^NAD1983StatePlaneTexasCentralFIPS4203;
				initonly ProjectionInfo ^NAD1983StatePlaneTexasNorthCentralFIPS4202;
				initonly ProjectionInfo ^NAD1983StatePlaneTexasNorthFIPS4201;
				initonly ProjectionInfo ^NAD1983StatePlaneTexasSouthCentralFIPS4204;
				initonly ProjectionInfo ^NAD1983StatePlaneTexasSouthFIPS4205;
				initonly ProjectionInfo ^NAD1983StatePlaneUtahCentralFIPS4302;
				initonly ProjectionInfo ^NAD1983StatePlaneUtahNorthFIPS4301;
				initonly ProjectionInfo ^NAD1983StatePlaneUtahSouthFIPS4303;
				initonly ProjectionInfo ^NAD1983StatePlaneVermontFIPS4400;
				initonly ProjectionInfo ^NAD1983StatePlaneVirginiaNorthFIPS4501;
				initonly ProjectionInfo ^NAD1983StatePlaneVirginiaSouthFIPS4502;
				initonly ProjectionInfo ^NAD1983StatePlaneWashingtonNorthFIPS4601;
				initonly ProjectionInfo ^NAD1983StatePlaneWashingtonSouthFIPS4602;
				initonly ProjectionInfo ^NAD1983StatePlaneWestVirginiaNorthFIPS4701;
				initonly ProjectionInfo ^NAD1983StatePlaneWestVirginiaSouthFIPS4702;
				initonly ProjectionInfo ^NAD1983StatePlaneWisconsinCentralFIPS4802;
				initonly ProjectionInfo ^NAD1983StatePlaneWisconsinNorthFIPS4801;
				initonly ProjectionInfo ^NAD1983StatePlaneWisconsinSouthFIPS4803;
				initonly ProjectionInfo ^NAD1983StatePlaneWyomingEastCentralFIPS4902;
				initonly ProjectionInfo ^NAD1983StatePlaneWyomingEastFIPS4901;
				initonly ProjectionInfo ^NAD1983StatePlaneWyomingWestCentralFIPS4903;
				initonly ProjectionInfo ^NAD1983StatePlaneWyomingWestFIPS4904;

				#pragma endregion

				#pragma region Constructors

				/// <summary>
				/// Creates a new instance of StatePlaneNad1983
				/// </summary>
				StatePlaneNad1983();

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
