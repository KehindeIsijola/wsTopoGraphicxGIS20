#pragma once

using namespace System;

#include "../CoordinateSystemCategory.h"
#include "../Transforms/NewZealandMapGrid.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/14/2009 4:43:09 PM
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
			/// NationalGrids
			/// </summary>
			public ref class NationalGrids : CoordinateSystemCategory
			{
				#pragma region Private Variables

			public:
				initonly ProjectionInfo ^Abidjan1987TM5NW;
				initonly ProjectionInfo ^AccraGhanaGrid;
				initonly ProjectionInfo ^AccraTM1NW;
				initonly ProjectionInfo ^AinelAbdAramcoLambert;
				initonly ProjectionInfo ^AmericanSamoa1962SamoaLambert;
				initonly ProjectionInfo ^Anguilla1957BritishWestIndiesGrid;
				initonly ProjectionInfo ^Antigua1943BritishWestIndiesGrid;
				initonly ProjectionInfo ^ArgentinaZone1;
				initonly ProjectionInfo ^ArgentinaZone2;
				initonly ProjectionInfo ^ArgentinaZone3;
				initonly ProjectionInfo ^ArgentinaZone4;
				initonly ProjectionInfo ^ArgentinaZone5;
				initonly ProjectionInfo ^ArgentinaZone6;
				initonly ProjectionInfo ^ArgentinaZone7;
				initonly ProjectionInfo ^AustriaFerroCentralZone;
				initonly ProjectionInfo ^AustriaFerroEastZone;
				initonly ProjectionInfo ^AustriaFerroWestZone;
				initonly ProjectionInfo ^BahrainStateGrid;
				initonly ProjectionInfo ^Barbados1938BarbadosGrid;
				initonly ProjectionInfo ^Barbados1938BritishWestIndiesGrid;
				initonly ProjectionInfo ^BataviaNEIEZ;
				initonly ProjectionInfo ^BataviaTM109SE;
				initonly ProjectionInfo ^BelgeLambert1950;
				initonly ProjectionInfo ^BelgeLambert1972;
				initonly ProjectionInfo ^Bermuda2000NationalGrid;
				initonly ProjectionInfo ^Bern1898BernLV03C;
				initonly ProjectionInfo ^BritishNationalGridOSGB36;
				initonly ProjectionInfo ^CamacupaTM1130SE;
				initonly ProjectionInfo ^CamacupaTM12SE;
				initonly ProjectionInfo ^CarthageTM11NE;
				initonly ProjectionInfo ^CentreFrance;
				initonly ProjectionInfo ^CH1903LV03;
				initonly ProjectionInfo ^CH1903LV95;
				initonly ProjectionInfo ^ChosMalal1914Argentina2;
				initonly ProjectionInfo ^ColombiaBogotaZone;
				initonly ProjectionInfo ^ColombiaEastZone;
				initonly ProjectionInfo ^ColombiaECentralZone;
				initonly ProjectionInfo ^ColombiaWestZone;
				initonly ProjectionInfo ^Corse;
				initonly ProjectionInfo ^Datum73HayfordGaussIGeoE;
				initonly ProjectionInfo ^Datum73HayfordGaussIPCC;
				initonly ProjectionInfo ^DeirezZorLevantStereographic;
				initonly ProjectionInfo ^DeirezZorLevantZone;
				initonly ProjectionInfo ^DeirezZorSyriaLambert;
				initonly ProjectionInfo ^DHDN3DegreeGaussZone1;
				initonly ProjectionInfo ^DHDN3DegreeGaussZone2;
				initonly ProjectionInfo ^DHDN3DegreeGaussZone3;
				initonly ProjectionInfo ^DHDN3DegreeGaussZone4;
				initonly ProjectionInfo ^DHDN3DegreeGaussZone5;
				initonly ProjectionInfo ^Dominica1945BritishWestIndiesGrid;
				initonly ProjectionInfo ^Douala1948AOFWest;
				initonly ProjectionInfo ^DutchRD;
				initonly ProjectionInfo ^ED1950FranceEuroLambert;
				initonly ProjectionInfo ^ED1950TM0N;
				initonly ProjectionInfo ^ED1950TM27;
				initonly ProjectionInfo ^ED1950TM30;
				initonly ProjectionInfo ^ED1950TM33;
				initonly ProjectionInfo ^ED1950TM36;
				initonly ProjectionInfo ^ED1950TM39;
				initonly ProjectionInfo ^ED1950TM42;
				initonly ProjectionInfo ^ED1950TM45;
				initonly ProjectionInfo ^ED1950TM5NE;
				initonly ProjectionInfo ^ED1950Turkey10;
				initonly ProjectionInfo ^ED1950Turkey11;
				initonly ProjectionInfo ^ED1950Turkey12;
				initonly ProjectionInfo ^ED1950Turkey13;
				initonly ProjectionInfo ^ED1950Turkey14;
				initonly ProjectionInfo ^ED1950Turkey15;
				initonly ProjectionInfo ^ED1950Turkey9;
				initonly ProjectionInfo ^EgyptBlueBelt;
				initonly ProjectionInfo ^EgyptExtendedPurpleBelt;
				initonly ProjectionInfo ^EgyptPurpleBelt;
				initonly ProjectionInfo ^EgyptRedBelt;
				initonly ProjectionInfo ^ELD1979Libya10;
				initonly ProjectionInfo ^ELD1979Libya11;
				initonly ProjectionInfo ^ELD1979Libya12;
				initonly ProjectionInfo ^ELD1979Libya13;
				initonly ProjectionInfo ^ELD1979Libya5;
				initonly ProjectionInfo ^ELD1979Libya6;
				initonly ProjectionInfo ^ELD1979Libya7;
				initonly ProjectionInfo ^ELD1979Libya8;
				initonly ProjectionInfo ^ELD1979Libya9;
				initonly ProjectionInfo ^ELD1979TM12NE;
				initonly ProjectionInfo ^Estonia1997EstoniaNationalGrid;
				initonly ProjectionInfo ^EstonianCoordinateSystemof1992;
				initonly ProjectionInfo ^ETRF1989TMBaltic1993;
				initonly ProjectionInfo ^ETRS1989Kp2000Bornholm;
				initonly ProjectionInfo ^ETRS1989Kp2000Jutland;
				initonly ProjectionInfo ^ETRS1989Kp2000Zealand;
				initonly ProjectionInfo ^ETRS1989PolandCS2000Zone5;
				initonly ProjectionInfo ^ETRS1989PolandCS2000Zone6;
				initonly ProjectionInfo ^ETRS1989PolandCS2000Zone7;
				initonly ProjectionInfo ^ETRS1989PolandCS2000Zone8;
				initonly ProjectionInfo ^ETRS1989PolandCS92;
				initonly ProjectionInfo ^ETRS1989TM30NE;
				initonly ProjectionInfo ^ETRS1989TMBaltic1993;
				initonly ProjectionInfo ^ETRS1989UWPP1992;
				initonly ProjectionInfo ^ETRS1989UWPP2000PAS5;
				initonly ProjectionInfo ^ETRS1989UWPP2000PAS6;
				initonly ProjectionInfo ^ETRS1989UWPP2000PAS7;
				initonly ProjectionInfo ^ETRS1989UWPP2000PAS8;
				initonly ProjectionInfo ^EUREFFINTM35FIN;
				initonly ProjectionInfo ^EverestModified1969RSOMalayaMeters;
				initonly ProjectionInfo ^FD1958Iraq;
				initonly ProjectionInfo ^FinlandZone1;
				initonly ProjectionInfo ^FinlandZone2;
				initonly ProjectionInfo ^FinlandZone3;
				initonly ProjectionInfo ^FinlandZone4;
				initonly ProjectionInfo ^FranceI;
				initonly ProjectionInfo ^FranceII;
				initonly ProjectionInfo ^FranceIII;
				initonly ProjectionInfo ^FranceIV;
				initonly ProjectionInfo ^GermanyZone1;
				initonly ProjectionInfo ^GermanyZone2;
				initonly ProjectionInfo ^GermanyZone3;
				initonly ProjectionInfo ^GermanyZone4;
				initonly ProjectionInfo ^GermanyZone5;
				initonly ProjectionInfo ^GhanaMetreGrid;
				initonly ProjectionInfo ^GreekGrid;
				initonly ProjectionInfo ^Grenada1953BritishWestIndiesGrid;
				initonly ProjectionInfo ^GuernseyGrid;
				initonly ProjectionInfo ^GunungSegaraNEIEZ;
				initonly ProjectionInfo ^Hanoi1972GK106NE;
				initonly ProjectionInfo ^HD1972EgysegesOrszagosVetuleti;
				initonly ProjectionInfo ^Helle1954JanMayenGrid;
				initonly ProjectionInfo ^HitoXVIII1963Argentina2;
				initonly ProjectionInfo ^HongKong1980Grid;
				initonly ProjectionInfo ^Indian1960TM106NE;
				initonly ProjectionInfo ^IRENET95IrishTranverseMercator;
				initonly ProjectionInfo ^IrishNationalGrid;
				initonly ProjectionInfo ^ISN1993Lambert1993;
				initonly ProjectionInfo ^IsraelTMGrid;
				initonly ProjectionInfo ^Jamaica1875OldGrid;
				initonly ProjectionInfo ^JamaicaGrid;
				initonly ProjectionInfo ^JordanJTM;
				initonly ProjectionInfo ^KandawalaCeylonBeltIndianYards1937;
				initonly ProjectionInfo ^KandawalaCeylonBeltMeters;
				initonly ProjectionInfo ^KertauRSOMalayaChains;
				initonly ProjectionInfo ^KertauRSOMalayaMeters;
				initonly ProjectionInfo ^KertauSingaporeGrid;
				initonly ProjectionInfo ^KOCLambert;
				initonly ProjectionInfo ^Korean1985KoreaCentralBelt;
				initonly ProjectionInfo ^Korean1985KoreaEastBelt;
				initonly ProjectionInfo ^Korean1985KoreaWestBelt;
				initonly ProjectionInfo ^KUDAMSKTM;
				initonly ProjectionInfo ^KuwaitOilCoLambert;
				initonly ProjectionInfo ^KuwaitUtilityKTM;
				initonly ProjectionInfo ^LakeMaracaiboGrid;
				initonly ProjectionInfo ^LakeMaracaiboGridM1;
				initonly ProjectionInfo ^LakeMaracaiboGridM3;
				initonly ProjectionInfo ^LakeMaracaiboLaRosaGrid;
				initonly ProjectionInfo ^LietuvosKoordinaciuSistema;
				initonly ProjectionInfo ^LisboaBesselBonne;
				initonly ProjectionInfo ^LisboaHayfordGaussIGeoE;
				initonly ProjectionInfo ^LisboaHayfordGaussIPCC;
				initonly ProjectionInfo ^Locodjo1965TM5NW;
				initonly ProjectionInfo ^Luxembourg1930Gauss;
				initonly ProjectionInfo ^Madrid1870MadridSpain;
				initonly ProjectionInfo ^MakassarNEIEZ;
				initonly ProjectionInfo ^MGI3DegreeGaussZone5;
				initonly ProjectionInfo ^MGI3DegreeGaussZone6;
				initonly ProjectionInfo ^MGI3DegreeGaussZone7;
				initonly ProjectionInfo ^MGI3DegreeGaussZone8;
				initonly ProjectionInfo ^MGIAustriaLambert;
				initonly ProjectionInfo ^MGIBalkans5;
				initonly ProjectionInfo ^MGIBalkans6;
				initonly ProjectionInfo ^MGIBalkans7;
				initonly ProjectionInfo ^MGIBalkans8;
				initonly ProjectionInfo ^MGIM28;
				initonly ProjectionInfo ^MGIM31;
				initonly ProjectionInfo ^MGIM34;
				initonly ProjectionInfo ^MGISloveniaGrid;
				initonly ProjectionInfo ^MonteMarioItaly1;
				initonly ProjectionInfo ^MonteMarioItaly2;
				initonly ProjectionInfo ^MonteMarioRomeItaly1;
				initonly ProjectionInfo ^MonteMarioRomeItaly2;
				initonly ProjectionInfo ^Montserrat1958BritishWestIndiesGrid;
				initonly ProjectionInfo ^MountDillonTobagoGrid;
				initonly ProjectionInfo ^NAD1927CubaNorte;
				initonly ProjectionInfo ^NAD1927CubaSur;
				initonly ProjectionInfo ^NAD1927GuatemalaNorte;
				initonly ProjectionInfo ^NAD1927GuatemalaSur;
				initonly ProjectionInfo ^NAD1927MichiganGeoRefMeters;
				initonly ProjectionInfo ^NAD1927MichiganGeoRefUSfeet;
				initonly ProjectionInfo ^NAD1983HARNGuamMapGrid;
				initonly ProjectionInfo ^NAD1983MichiganGeoReferencedMeters;
				initonly ProjectionInfo ^NAD1983MichiganGeoRefMeters;
				initonly ProjectionInfo ^NAD1983MichiganGeoRefUSfeet;
				initonly ProjectionInfo ^NewZealandMapGrid;
				initonly ProjectionInfo ^NewZealandNorthIsland;
				initonly ProjectionInfo ^NewZealandSouthIsland;
				initonly ProjectionInfo ^NigeriaEastBelt;
				initonly ProjectionInfo ^NigeriaMidBelt;
				initonly ProjectionInfo ^NigeriaWestBelt;
				initonly ProjectionInfo ^NordAlgerie;
				initonly ProjectionInfo ^NordAlgerieancienne;
				initonly ProjectionInfo ^NordAlgerieAnciennedegrees;
				initonly ProjectionInfo ^NordAlgeriedegrees;
				initonly ProjectionInfo ^NorddeGuerre;
				initonly ProjectionInfo ^NordFrance;
				initonly ProjectionInfo ^NordMaroc;
				initonly ProjectionInfo ^NordMarocdegrees;
				initonly ProjectionInfo ^NordTunisie;
				initonly ProjectionInfo ^NTFFranceIdegrees;
				initonly ProjectionInfo ^NTFFranceIIdegrees;
				initonly ProjectionInfo ^NTFFranceIIIdegrees;
				initonly ProjectionInfo ^NTFFranceIVdegrees;
				initonly ProjectionInfo ^ObservatorioMeteorologico1965MacauGrid;
				initonly ProjectionInfo ^OSNI1952IrishNationalGrid;
				initonly ProjectionInfo ^Palestine1923IsraelCSGrid;
				initonly ProjectionInfo ^Palestine1923PalestineBelt;
				initonly ProjectionInfo ^Palestine1923PalestineGrid;
				initonly ProjectionInfo ^PampadelCastilloArgentina2;
				initonly ProjectionInfo ^PeruCentralZone;
				initonly ProjectionInfo ^PeruEastZone;
				initonly ProjectionInfo ^PeruWestZone;
				initonly ProjectionInfo ^PhilippinesZoneI;
				initonly ProjectionInfo ^PhilippinesZoneII;
				initonly ProjectionInfo ^PhilippinesZoneIII;
				initonly ProjectionInfo ^PhilippinesZoneIV;
				initonly ProjectionInfo ^PhilippinesZoneV;
				initonly ProjectionInfo ^PitondesNeigesTMReunion;
				initonly ProjectionInfo ^PortugueseNationalGrid;
				initonly ProjectionInfo ^PSAD1956ICNRegional;
				initonly ProjectionInfo ^Qatar1948QatarGrid;
				initonly ProjectionInfo ^QatarNationalGrid;
				initonly ProjectionInfo ^RassadiranNakhleTaqi;
				initonly ProjectionInfo ^RGF1993Lambert93;
				initonly ProjectionInfo ^RGNC1991LambertNewCaledonia;
				initonly ProjectionInfo ^Rijksdriehoekstelsel;
				initonly ProjectionInfo ^Roma1940GaussBoagaEst;
				initonly ProjectionInfo ^Roma1940GaussBoagaOvest;
				initonly ProjectionInfo ^RT9025gonWest;
				initonly ProjectionInfo ^SAD1969BrazilPolyconic;
				initonly ProjectionInfo ^Sahara;
				initonly ProjectionInfo ^Saharadegrees;
				initonly ProjectionInfo ^SierraLeone1924NewColonyGrid;
				initonly ProjectionInfo ^SierraLeone1924NewWarOfficeGrid;
				initonly ProjectionInfo ^SJTSKFerroKrovak;
				initonly ProjectionInfo ^SJTSKFerroKrovakEastNorth;
				initonly ProjectionInfo ^SJTSKKrovak;
				initonly ProjectionInfo ^SJTSKKrovakEastNorth;
				initonly ProjectionInfo ^Stereo1933;
				initonly ProjectionInfo ^Stereo1970;
				initonly ProjectionInfo ^StKitts1955BritishWestIndiesGrid;
				initonly ProjectionInfo ^StLucia1955BritishWestIndiesGrid;
				initonly ProjectionInfo ^StVincent1945BritishWestIndiesGrid;
				initonly ProjectionInfo ^SudAlgerie;
				initonly ProjectionInfo ^SudAlgerieAncienneDegree;
				initonly ProjectionInfo ^SudAlgeriedegrees;
				initonly ProjectionInfo ^SudFrance;
				initonly ProjectionInfo ^SudMaroc;
				initonly ProjectionInfo ^SudMarocdegrees;
				initonly ProjectionInfo ^SudTunisie;
				initonly ProjectionInfo ^SwedishNationalGrid;
				initonly ProjectionInfo ^Timbalai1948RSOBorneoChains;
				initonly ProjectionInfo ^Timbalai1948RSOBorneoFeet;
				initonly ProjectionInfo ^Timbalai1948RSOBorneoMeters;
				initonly ProjectionInfo ^TM75IrishGrid;
				initonly ProjectionInfo ^Trinidad1903TrinidadGrid;
				initonly ProjectionInfo ^Trinidad1903TrinidadGridFeetClarke;
				initonly ProjectionInfo ^UWPP1992;
				initonly ProjectionInfo ^UWPP2000pas5;
				initonly ProjectionInfo ^UWPP2000pas6;
				initonly ProjectionInfo ^UWPP2000pas7;
				initonly ProjectionInfo ^UWPP2000pas8;
				initonly ProjectionInfo ^WGS1972TM106NE;
				initonly ProjectionInfo ^WGS1984TM116SE;
				initonly ProjectionInfo ^WGS1984TM132SE;
				initonly ProjectionInfo ^WGS1984TM36SE;
				initonly ProjectionInfo ^WGS1984TM6NE;
				initonly ProjectionInfo ^ZanderijSurinameOldTM;
				initonly ProjectionInfo ^ZanderijSurinameTM;
				initonly ProjectionInfo ^ZanderijTM54NW;


				#pragma endregion

				#pragma region Constructors

				/// <summary>
				/// Creates a new instance of NationalGrids
				/// </summary>
				NationalGrids();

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
