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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/14/2009 4:32:25 PM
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
			/// Not sure why we have all these county based Minnesota and Wisconsin projections
			/// </summary>
			public ref class Minnesota : CoordinateSystemCategory
			{
				#pragma region Private Variables

			public:
				initonly ProjectionInfo ^NAD1983HARNAdjMNAitkinFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNAitkinMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNAnokaFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNAnokaMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNBeckerFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNBeckerMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNBeltramiNorthFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNBeltramiNorthMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNBeltramiSouthFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNBeltramiSouthMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNBentonFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNBentonMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNBigStoneFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNBigStoneMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNBlueEarthFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNBlueEarthMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNBrownFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNBrownMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNCarltonFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNCarltonMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNCarverFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNCarverMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNCassNorthFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNCassNorthMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNCassSouthFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNCassSouthMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNChippewaFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNChippewaMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNChisagoFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNChisagoMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNClayFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNClayMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNClearwaterFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNClearwaterMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNCookNorthFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNCookNorthMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNCookSouthFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNCookSouthMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNCottonwoodFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNCottonwoodMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNCrowWingFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNCrowWingMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNDakotaFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNDakotaMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNDodgeFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNDodgeMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNDouglasFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNDouglasMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNFaribaultFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNFaribaultMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNFillmoreFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNFillmoreMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNFreebornFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNFreebornMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNGoodhueFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNGoodhueMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNGrantFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNGrantMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNHennepinFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNHennepinMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNHoustonFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNHoustonMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNHubbardFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNHubbardMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNIsantiFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNIsantiMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNItascaNorthFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNItascaNorthMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNItascaSouthFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNItascaSouthMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNJacksonFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNJacksonMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNKanabecFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNKanabecMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNKandiyohiFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNKandiyohiMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNKittsonFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNKittsonMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNKoochichingFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNKoochichingMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNLacQuiParleFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNLacQuiParleMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNLakeFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNLakeMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNLakeoftheWoodsNorthFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNLakeoftheWoodsNorthMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNLakeoftheWoodsSouthFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNLakeoftheWoodsSouthMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNLeSueurFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNLeSueurMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNLincolnFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNLincolnMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNLyonFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNLyonMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNMahnomenFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNMahnomenMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNMarshallFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNMarshallMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNMartinFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNMartinMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNMcLeodFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNMcLeodMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNMeekerFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNMeekerMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNMilleLacsFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNMilleLacsMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNMorrisonFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNMorrisonMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNMowerFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNMowerMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNMurrayFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNMurrayMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNNicolletFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNNicolletMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNNoblesFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNNoblesMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNNormanFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNNormanMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNOlmstedFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNOlmstedMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNOttertailFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNOttertailMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNPenningtonFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNPenningtonMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNPineFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNPineMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNPipestoneFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNPipestoneMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNPolkFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNPolkMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNPopeFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNPopeMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNRamseyFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNRamseyMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNRedLakeFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNRedLakeMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNRedwoodFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNRedwoodMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNRenvilleFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNRenvilleMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNRiceFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNRiceMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNRockFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNRockMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNRoseauFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNRoseauMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNScottFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNScottMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNSherburneFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNSherburneMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNSibleyFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNSibleyMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNStearnsFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNStearnsMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNSteeleFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNSteeleMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNStevensFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNStevensMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNStLouisCentralFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNStLouisCentralMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNStLouisNorthFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNStLouisNorthMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNStLouisSouthFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNStLouisSouthMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNSwiftFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNSwiftMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNToddFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNToddMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNTraverseFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNTraverseMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNWabashaFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNWabashaMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNWadenaFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNWadenaMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNWasecaFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNWasecaMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNWashingtonFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNWashingtonMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNWatonwanFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNWatonwanMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNWilkinFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNWilkinMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNWinonaFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNWinonaMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNWrightFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNWrightMeters;
				initonly ProjectionInfo ^NAD1983HARNAdjMNYellowMedicineFeet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNYellowMedicineMeters;


				#pragma endregion

				#pragma region Constructors

				/// <summary>
				/// Creates a new instance of Minnesota
				/// </summary>
				Minnesota();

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
