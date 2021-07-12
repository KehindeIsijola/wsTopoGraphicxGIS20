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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/14/2009 4:33:59 PM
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
			/// Wisconsin
			/// </summary>
			public ref class Wisconsin : CoordinateSystemCategory
			{
				#pragma region Private Variables

			public:
				initonly ProjectionInfo ^NAD1983HARNAdjWIAdamsFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIAdamsMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIAshlandFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIAshlandMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIBarronFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIBarronMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIBayfieldFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIBayfieldMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIBrownFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIBrownMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIBuffaloFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIBuffaloMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIBurnettFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIBurnettMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWICalumetFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWICalumetMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIChippewaFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIChippewaMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIClarkFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIClarkMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIColumbiaFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIColumbiaMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWICrawfordFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWICrawfordMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIDaneFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIDaneMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIDodgeFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIDodgeMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIDoorFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIDoorMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIDouglasFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIDouglasMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIDunnFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIDunnMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIEauClaireFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIEauClaireMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIFlorenceFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIFlorenceMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIFondduLacFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIFondduLacMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIForestFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIForestMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIGrantFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIGrantMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIGreenFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIGreenLakeFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIGreenLakeMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIGreenMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIIowaFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIIowaMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIIronFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIIronMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIJacksonFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIJacksonMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIJeffersonFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIJeffersonMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIJuneauFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIJuneauMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIKenoshaFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIKenoshaMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIKewauneeFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIKewauneeMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWILaCrosseFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWILaCrosseMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWILafayetteFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWILafayetteMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWILangladeFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWILangladeMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWILincolnFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWILincolnMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIManitowocFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIManitowocMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIMarathonFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIMarathonMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIMarinetteFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIMarinetteMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIMarquetteFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIMarquetteMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIMenomineeFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIMenomineeMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIMilwaukeeFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIMilwaukeeMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIMonroeFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIMonroeMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIOcontoFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIOcontoMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIOneidaFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIOneidaMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIOutagamieFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIOutagamieMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIOzaukeeFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIOzaukeeMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIPepinFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIPepinMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIPierceFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIPierceMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIPolkFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIPolkMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIPortageFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIPortageMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIPriceFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIPriceMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIRacineFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIRacineMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIRichlandFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIRichlandMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIRockFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIRockMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIRuskFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIRuskMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWISaukFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWISaukMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWISawyerFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWISawyerMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIShawanoFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIShawanoMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWISheboyganFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWISheboyganMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIStCroixFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIStCroixMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWITaylorFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWITaylorMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWITrempealeauFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWITrempealeauMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIVernonFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIVernonMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIVilasFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIVilasMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIWalworthFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIWalworthMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIWashburnFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIWashburnMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIWashingtonFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIWashingtonMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIWaukeshaFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIWaukeshaMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIWaupacaFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIWaupacaMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIWausharaFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIWausharaMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIWinnebagoFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIWinnebagoMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjWIWoodFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIWoodMeters;


				#pragma endregion

				#pragma region Constructors

				/// <summary>
				/// Creates a new instance of Wisconsin
				/// </summary>
				Wisconsin();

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
