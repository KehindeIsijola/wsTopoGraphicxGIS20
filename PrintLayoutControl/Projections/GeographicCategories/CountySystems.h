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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/14/2009 4:07:32 PM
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
		namespace GeographicCategories
		{


			/// <summary>
			/// CountySystems
			/// </summary>
			public ref class CountySystems : CoordinateSystemCategory
			{
				#pragma region Private Variables

			public:
				initonly ProjectionInfo ^NAD1983HARNAdjMNAnoka;
				initonly ProjectionInfo ^NAD1983HARNAdjMNBecker;
				initonly ProjectionInfo ^NAD1983HARNAdjMNBeltramiNorth;
				initonly ProjectionInfo ^NAD1983HARNAdjMNBeltramiSouth;
				initonly ProjectionInfo ^NAD1983HARNAdjMNBenton;
				initonly ProjectionInfo ^NAD1983HARNAdjMNBigStone;
				initonly ProjectionInfo ^NAD1983HARNAdjMNBlueEarth;
				initonly ProjectionInfo ^NAD1983HARNAdjMNBrown;
				initonly ProjectionInfo ^NAD1983HARNAdjMNCarlton;
				initonly ProjectionInfo ^NAD1983HARNAdjMNCarver;
				initonly ProjectionInfo ^NAD1983HARNAdjMNCassNorth;
				initonly ProjectionInfo ^NAD1983HARNAdjMNCassSouth;
				initonly ProjectionInfo ^NAD1983HARNAdjMNChippewa;
				initonly ProjectionInfo ^NAD1983HARNAdjMNChisago;
				initonly ProjectionInfo ^NAD1983HARNAdjMNCookNorth;
				initonly ProjectionInfo ^NAD1983HARNAdjMNCookSouth;
				initonly ProjectionInfo ^NAD1983HARNAdjMNCottonwood;
				initonly ProjectionInfo ^NAD1983HARNAdjMNCrowWing;
				initonly ProjectionInfo ^NAD1983HARNAdjMNDakota;
				initonly ProjectionInfo ^NAD1983HARNAdjMNDodge;
				initonly ProjectionInfo ^NAD1983HARNAdjMNDouglas;
				initonly ProjectionInfo ^NAD1983HARNAdjMNFaribault;
				initonly ProjectionInfo ^NAD1983HARNAdjMNFillmore;
				initonly ProjectionInfo ^NAD1983HARNAdjMNFreeborn;
				initonly ProjectionInfo ^NAD1983HARNAdjMNGoodhue;
				initonly ProjectionInfo ^NAD1983HARNAdjMNGrant;
				initonly ProjectionInfo ^NAD1983HARNAdjMNHennepin;
				initonly ProjectionInfo ^NAD1983HARNAdjMNHouston;
				initonly ProjectionInfo ^NAD1983HARNAdjMNIsanti;
				initonly ProjectionInfo ^NAD1983HARNAdjMNItascaNorth;
				initonly ProjectionInfo ^NAD1983HARNAdjMNItascaSouth;
				initonly ProjectionInfo ^NAD1983HARNAdjMNJackson;
				initonly ProjectionInfo ^NAD1983HARNAdjMNKanabec;
				initonly ProjectionInfo ^NAD1983HARNAdjMNKandiyohi;
				initonly ProjectionInfo ^NAD1983HARNAdjMNKittson;
				initonly ProjectionInfo ^NAD1983HARNAdjMNKoochiching;
				initonly ProjectionInfo ^NAD1983HARNAdjMNLacQuiParle;
				initonly ProjectionInfo ^NAD1983HARNAdjMNLakeoftheWoodsNorth;
				initonly ProjectionInfo ^NAD1983HARNAdjMNLakeoftheWoodsSouth;
				initonly ProjectionInfo ^NAD1983HARNAdjMNLeSueur;
				initonly ProjectionInfo ^NAD1983HARNAdjMNLincoln;
				initonly ProjectionInfo ^NAD1983HARNAdjMNLyon;
				initonly ProjectionInfo ^NAD1983HARNAdjMNMahnomen;
				initonly ProjectionInfo ^NAD1983HARNAdjMNMarshall;
				initonly ProjectionInfo ^NAD1983HARNAdjMNMartin;
				initonly ProjectionInfo ^NAD1983HARNAdjMNMcLeod;
				initonly ProjectionInfo ^NAD1983HARNAdjMNMeeker;
				initonly ProjectionInfo ^NAD1983HARNAdjMNMorrison;
				initonly ProjectionInfo ^NAD1983HARNAdjMNMower;
				initonly ProjectionInfo ^NAD1983HARNAdjMNMurray;
				initonly ProjectionInfo ^NAD1983HARNAdjMNNicollet;
				initonly ProjectionInfo ^NAD1983HARNAdjMNNobles;
				initonly ProjectionInfo ^NAD1983HARNAdjMNNorman;
				initonly ProjectionInfo ^NAD1983HARNAdjMNOlmsted;
				initonly ProjectionInfo ^NAD1983HARNAdjMNOttertail;
				initonly ProjectionInfo ^NAD1983HARNAdjMNPennington;
				initonly ProjectionInfo ^NAD1983HARNAdjMNPine;
				initonly ProjectionInfo ^NAD1983HARNAdjMNPipestone;
				initonly ProjectionInfo ^NAD1983HARNAdjMNPolk;
				initonly ProjectionInfo ^NAD1983HARNAdjMNPope;
				initonly ProjectionInfo ^NAD1983HARNAdjMNRamsey;
				initonly ProjectionInfo ^NAD1983HARNAdjMNRedLake;
				initonly ProjectionInfo ^NAD1983HARNAdjMNRedwood;
				initonly ProjectionInfo ^NAD1983HARNAdjMNRenville;
				initonly ProjectionInfo ^NAD1983HARNAdjMNRice;
				initonly ProjectionInfo ^NAD1983HARNAdjMNRock;
				initonly ProjectionInfo ^NAD1983HARNAdjMNRoseau;
				initonly ProjectionInfo ^NAD1983HARNAdjMNScott;
				initonly ProjectionInfo ^NAD1983HARNAdjMNSherburne;
				initonly ProjectionInfo ^NAD1983HARNAdjMNSibley;
				initonly ProjectionInfo ^NAD1983HARNAdjMNStLouisCentral;
				initonly ProjectionInfo ^NAD1983HARNAdjMNStLouisNorth;
				initonly ProjectionInfo ^NAD1983HARNAdjMNStLouisSouth;
				initonly ProjectionInfo ^NAD1983HARNAdjMNStearns;
				initonly ProjectionInfo ^NAD1983HARNAdjMNSteele;
				initonly ProjectionInfo ^NAD1983HARNAdjMNStevens;
				initonly ProjectionInfo ^NAD1983HARNAdjMNSwift;
				initonly ProjectionInfo ^NAD1983HARNAdjMNTodd;
				initonly ProjectionInfo ^NAD1983HARNAdjMNTraverse;
				initonly ProjectionInfo ^NAD1983HARNAdjMNWabasha;
				initonly ProjectionInfo ^NAD1983HARNAdjMNWadena;
				initonly ProjectionInfo ^NAD1983HARNAdjMNWaseca;
				initonly ProjectionInfo ^NAD1983HARNAdjMNWatonwan;
				initonly ProjectionInfo ^NAD1983HARNAdjMNWinona;
				initonly ProjectionInfo ^NAD1983HARNAdjMNWright;
				initonly ProjectionInfo ^NAD1983HARNAdjMNYellowMedicine;
				initonly ProjectionInfo ^NAD1983HARNAdjWIAdams;
				initonly ProjectionInfo ^NAD1983HARNAdjWIAshland;
				initonly ProjectionInfo ^NAD1983HARNAdjWIBarron;
				initonly ProjectionInfo ^NAD1983HARNAdjWIBayfield;
				initonly ProjectionInfo ^NAD1983HARNAdjWIBrown;
				initonly ProjectionInfo ^NAD1983HARNAdjWIBuffalo;
				initonly ProjectionInfo ^NAD1983HARNAdjWIBurnett;
				initonly ProjectionInfo ^NAD1983HARNAdjWICalumet;
				initonly ProjectionInfo ^NAD1983HARNAdjWIChippewa;
				initonly ProjectionInfo ^NAD1983HARNAdjWIClark;
				initonly ProjectionInfo ^NAD1983HARNAdjWIColumbia;
				initonly ProjectionInfo ^NAD1983HARNAdjWICrawford;
				initonly ProjectionInfo ^NAD1983HARNAdjWIDane;
				initonly ProjectionInfo ^NAD1983HARNAdjWIDodge;
				initonly ProjectionInfo ^NAD1983HARNAdjWIDoor;
				initonly ProjectionInfo ^NAD1983HARNAdjWIDouglas;
				initonly ProjectionInfo ^NAD1983HARNAdjWIDunn;
				initonly ProjectionInfo ^NAD1983HARNAdjWIEauClaire;
				initonly ProjectionInfo ^NAD1983HARNAdjWIFlorence;
				initonly ProjectionInfo ^NAD1983HARNAdjWIFondduLac;
				initonly ProjectionInfo ^NAD1983HARNAdjWIForest;
				initonly ProjectionInfo ^NAD1983HARNAdjWIGrant;
				initonly ProjectionInfo ^NAD1983HARNAdjWIGreen;
				initonly ProjectionInfo ^NAD1983HARNAdjWIGreenLake;
				initonly ProjectionInfo ^NAD1983HARNAdjWIIowa;
				initonly ProjectionInfo ^NAD1983HARNAdjWIIron;
				initonly ProjectionInfo ^NAD1983HARNAdjWIJackson;
				initonly ProjectionInfo ^NAD1983HARNAdjWIJefferson;
				initonly ProjectionInfo ^NAD1983HARNAdjWIJuneau;
				initonly ProjectionInfo ^NAD1983HARNAdjWIKenosha;
				initonly ProjectionInfo ^NAD1983HARNAdjWIKewaunee;
				initonly ProjectionInfo ^NAD1983HARNAdjWILaCrosse;
				initonly ProjectionInfo ^NAD1983HARNAdjWILafayette;
				initonly ProjectionInfo ^NAD1983HARNAdjWILanglade;
				initonly ProjectionInfo ^NAD1983HARNAdjWILincoln;
				initonly ProjectionInfo ^NAD1983HARNAdjWIManitowoc;
				initonly ProjectionInfo ^NAD1983HARNAdjWIMarathon;
				initonly ProjectionInfo ^NAD1983HARNAdjWIMarinette;
				initonly ProjectionInfo ^NAD1983HARNAdjWIMarquette;
				initonly ProjectionInfo ^NAD1983HARNAdjWIMenominee;
				initonly ProjectionInfo ^NAD1983HARNAdjWIMilwaukee;
				initonly ProjectionInfo ^NAD1983HARNAdjWIMonroe;
				initonly ProjectionInfo ^NAD1983HARNAdjWIOconto;
				initonly ProjectionInfo ^NAD1983HARNAdjWIOneida;
				initonly ProjectionInfo ^NAD1983HARNAdjWIOutagamie;
				initonly ProjectionInfo ^NAD1983HARNAdjWIOzaukee;
				initonly ProjectionInfo ^NAD1983HARNAdjWIPepin;
				initonly ProjectionInfo ^NAD1983HARNAdjWIPierce;
				initonly ProjectionInfo ^NAD1983HARNAdjWIPolk;
				initonly ProjectionInfo ^NAD1983HARNAdjWIPortage;
				initonly ProjectionInfo ^NAD1983HARNAdjWIPrice;
				initonly ProjectionInfo ^NAD1983HARNAdjWIRacine;
				initonly ProjectionInfo ^NAD1983HARNAdjWIRichland;
				initonly ProjectionInfo ^NAD1983HARNAdjWIRock;
				initonly ProjectionInfo ^NAD1983HARNAdjWIRusk;
				initonly ProjectionInfo ^NAD1983HARNAdjWISauk;
				initonly ProjectionInfo ^NAD1983HARNAdjWISawyer;
				initonly ProjectionInfo ^NAD1983HARNAdjWIShawano;
				initonly ProjectionInfo ^NAD1983HARNAdjWISheboygan;
				initonly ProjectionInfo ^NAD1983HARNAdjWIStCroix;
				initonly ProjectionInfo ^NAD1983HARNAdjWITaylor;
				initonly ProjectionInfo ^NAD1983HARNAdjWITrempealeau;
				initonly ProjectionInfo ^NAD1983HARNAdjWIVernon;
				initonly ProjectionInfo ^NAD1983HARNAdjWIVilas;
				initonly ProjectionInfo ^NAD1983HARNAdjWIWalworth;
				initonly ProjectionInfo ^NAD1983HARNAdjWIWashburn;
				initonly ProjectionInfo ^NAD1983HARNAdjWIWashington;
				initonly ProjectionInfo ^NAD1983HARNAdjWIWaukesha;
				initonly ProjectionInfo ^NAD1983HARNAdjWIWaupaca;
				initonly ProjectionInfo ^NAD1983HARNAdjWIWaushara;
				initonly ProjectionInfo ^NAD1983HARNAdjWIWinnebago;
				initonly ProjectionInfo ^NAD1983HARNAdjWIWood;


				#pragma endregion

				#pragma region Constructors

				/// <summary>
				/// Creates a new instance of CountySystems
				/// </summary>
				CountySystems();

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
