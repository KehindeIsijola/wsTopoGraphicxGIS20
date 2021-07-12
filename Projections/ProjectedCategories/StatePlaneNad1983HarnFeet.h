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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/14/2009 5:03:19 PM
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
			/// StatePlaneNad1983HarnFeet
			/// </summary>
			public ref class StatePlaneNad1983HarnFeet : CoordinateSystemCategory
			{
				#pragma region Private Variables


			public:
				initonly ProjectionInfo ^NAD1983HARNStatePlaneArizonaCentralFIPS0202FeetIntl;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneArizonaEastFIPS0201FeetIntl;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneArizonaWestFIPS0203FeetIntl;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneCaliforniaIFIPS0401Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneCaliforniaIIFIPS0402Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneCaliforniaIIIFIPS0403Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneCaliforniaIVFIPS0404Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneCaliforniaVFIPS0405Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneCaliforniaVIFIPS0406Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneColoradoCentralFIPS0502Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneColoradoNorthFIPS0501Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneColoradoSouthFIPS0503Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneConnecticutFIPS0600Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneDelawareFIPS0700Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneFloridaEastFIPS0901Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneFloridaNorthFIPS0903Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneFloridaWestFIPS0902Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneGeorgiaEastFIPS1001Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneGeorgiaWestFIPS1002Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneHawaii1FIPS5101Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneHawaii2FIPS5102Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneHawaii3FIPS5103Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneHawaii4FIPS5104Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneHawaii5FIPS5105Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneIdahoCentralFIPS1102Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneIdahoEastFIPS1101Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneIdahoWestFIPS1103Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneIndianaEastFIPS1301Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneIndianaWestFIPS1302Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneKentuckyNorthFIPS1601Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneKentuckySouthFIPS1602Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneMarylandFIPS1900Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneMassachusettsIslandFIPS2002Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneMassachusettsMainlandFIPS2001Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneMichiganCentralFIPS2112FeetIntl;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneMichiganNorthFIPS2111FeetIntl;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneMichiganSouthFIPS2113FeetIntl;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneMississippiEastFIPS2301Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneMississippiWestFIPS2302Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneMontanaFIPS2500FeetIntl;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneNewMexicoCentralFIPS3002Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneNewMexicoEastFIPS3001Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneNewMexicoWestFIPS3003Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneNewYorkCentralFIPS3102Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneNewYorkEastFIPS3101Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneNewYorkLongIslandFIPS3104Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneNewYorkWestFIPS3103Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneNorthDakotaNorthFIPS3301FeetIntl;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneNorthDakotaSouthFIPS3302FeetIntl;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneOklahomaNorthFIPS3501Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneOklahomaSouthFIPS3502Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneOregonNorthFIPS3601FeetIntl;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneOregonSouthFIPS3602FeetIntl;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneTennesseeFIPS4100Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneTexasCentralFIPS4203Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneTexasNorthCentralFIPS4202Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneTexasNorthFIPS4201Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneTexasSouthCentralFIPS4204Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneTexasSouthFIPS4205Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneUtahCentralFIPS4302FeetIntl;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneUtahNorthFIPS4301FeetIntl;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneUtahSouthFIPS4303FeetIntl;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneVirginiaNorthFIPS4501Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneVirginiaSouthFIPS4502Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneWashingtonNorthFIPS4601Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneWashingtonSouthFIPS4602Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneWisconsinCentralFIPS4802Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneWisconsinNorthFIPS4801Feet;
				initonly ProjectionInfo ^NAD1983HARNStatePlaneWisconsinSouthFIPS4803Feet;


				#pragma endregion

				#pragma region Constructors

				/// <summary>
				/// Creates a new instance of StatePlaneNad1983HarnFeet
				/// </summary>
				StatePlaneNad1983HarnFeet();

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
