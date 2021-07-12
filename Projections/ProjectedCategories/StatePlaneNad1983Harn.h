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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/14/2009 5:01:59 PM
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
			/// StatePlaneNad1983Harn
			/// </summary>
			public ref class StatePlaneNad1983Harn : CoordinateSystemCategory
			{
				#pragma region Private Variables

			public:
				initonly ProjectionInfo ^NAD1983HARNMaine2000CentralZone;
				initonly ProjectionInfo ^NAD1983HARNMaine2000EastZone;
				initonly ProjectionInfo ^NAD1983HARNMaine2000WestZone;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneAlabamaEastFIPS0101;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneAlabamaWestFIPS0102;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneArizonaCentralFIPS0202;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneArizonaEastFIPS0201;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneArizonaWestFIPS0203;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneArkansasNorthFIPS0301;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneArkansasSouthFIPS0302;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneCaliforniaIFIPS0401;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneCaliforniaIIFIPS0402;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneCaliforniaIIIFIPS0403;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneCaliforniaIVFIPS0404;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneCaliforniaVFIPS0405;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneCaliforniaVIFIPS0406;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneColoradoCentralFIPS0502;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneColoradoNorthFIPS0501;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneColoradoSouthFIPS0503;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneConnecticutFIPS0600;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneDelawareFIPS0700;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneFloridaEastFIPS0901;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneFloridaNorthFIPS0903;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneFloridaWestFIPS0902;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneGeorgiaEastFIPS1001;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneGeorgiaWestFIPS1002;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneHawaii1FIPS5101;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneHawaii2FIPS5102;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneHawaii3FIPS5103;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneHawaii4FIPS5104;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneHawaii5FIPS5105;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneIdahoCentralFIPS1102;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneIdahoEastFIPS1101;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneIdahoWestFIPS1103;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneIllinoisEastFIPS1201;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneIllinoisWestFIPS1202;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneIndianaEastFIPS1301;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneIndianaWestFIPS1302;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneIowaNorthFIPS1401;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneIowaSouthFIPS1402;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneKansasNorthFIPS1501;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneKansasSouthFIPS1502;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneKentuckyNorthFIPS1601;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneKentuckySouthFIPS1602;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneLouisianaNorthFIPS1701;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneLouisianaSouthFIPS1702;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneMaineEastFIPS1801;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneMaineWestFIPS1802;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneMarylandFIPS1900;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneMassachusettsIslandFIPS2002;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneMassachusettsMainlandFIPS2001;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneMichiganCentralFIPS2112;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneMichiganNorthFIPS2111;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneMichiganSouthFIPS2113;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneMinnesotaCentralFIPS2202;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneMinnesotaNorthFIPS2201;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneMinnesotaSouthFIPS2203;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneMississippiEastFIPS2301;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneMississippiWestFIPS2302;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneMissouriCentralFIPS2402;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneMissouriEastFIPS2401;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneMissouriWestFIPS2403;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneMontanaFIPS2500;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneNebraskaFIPS2600;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneNevadaCentralFIPS2702;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneNevadaEastFIPS2701;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneNevadaWestFIPS2703;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneNewHampshireFIPS2800;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneNewJerseyFIPS2900;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneNewMexicoCentralFIPS3002;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneNewMexicoEastFIPS3001;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneNewMexicoWestFIPS3003;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneNewYorkCentralFIPS3102;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneNewYorkEastFIPS3101;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneNewYorkLongIslandFIPS3104;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneNewYorkWestFIPS3103;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneNorthDakotaNorthFIPS3301;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneNorthDakotaSouthFIPS3302;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneOhioNorthFIPS3401;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneOhioSouthFIPS3402;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneOklahomaNorthFIPS3501;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneOklahomaSouthFIPS3502;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneOregonNorthFIPS3601;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneOregonSouthFIPS3602;
				initonly ProjectionInfo ^NAD1983HARNStatePlanePRVirginIslandsFIPS5200;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneRhodeIslandFIPS3800;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneSouthDakotaNorthFIPS4001;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneSouthDakotaSouthFIPS4002;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneTennesseeFIPS4100;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneTexasCentralFIPS4203;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneTexasNorthCentralFIPS4202;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneTexasNorthFIPS4201;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneTexasSouthCentralFIPS4204;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneTexasSouthFIPS4205;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneUtahCentralFIPS4302;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneUtahNorthFIPS4301;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneUtahSouthFIPS4303;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneVermontFIPS4400;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneVirginiaNorthFIPS4501;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneVirginiaSouthFIPS4502;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneWashingtonNorthFIPS4601;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneWashingtonSouthFIPS4602;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneWestVirginiaNorthFIPS4701;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneWestVirginiaSouthFIPS4702;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneWisconsinCentralFIPS4802;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneWisconsinNorthFIPS4801;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneWisconsinSouthFIPS4803;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneWyomingEastFIPS4901;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneWyomingECFIPS4902;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneWyomingWCFIPS4903;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneWyomingWestFIPS4904;


				#pragma endregion

				#pragma region Constructors

				/// <summary>
				/// Creates a new instance of StatePlaneNad1983Harn
				/// </summary>
				StatePlaneNad1983Harn();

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
