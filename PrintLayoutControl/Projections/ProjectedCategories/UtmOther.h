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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/14/2009 5:08:45 PM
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
			/// UtmOther
			/// </summary>
			public ref class UtmOther : CoordinateSystemCategory
			{
				#pragma region Private Variables

			public:
				initonly ProjectionInfo ^Abidjan1987UTMZone29N;
				initonly ProjectionInfo ^Abidjan1987UTMZone30N;
				initonly ProjectionInfo ^AdindanUTMZone37N;
				initonly ProjectionInfo ^AdindanUTMZone38N;
				initonly ProjectionInfo ^AfgooyeUTMZone38N;
				initonly ProjectionInfo ^AfgooyeUTMZone39N;
				initonly ProjectionInfo ^AinelAbd1970UTMZone37N;
				initonly ProjectionInfo ^AinelAbd1970UTMZone38N;
				initonly ProjectionInfo ^AinelAbd1970UTMZone39N;
				initonly ProjectionInfo ^AmericanSamoa1962UTMZone2S;
				initonly ProjectionInfo ^AratuUTMZone22S;
				initonly ProjectionInfo ^AratuUTMZone23S;
				initonly ProjectionInfo ^AratuUTMZone24S;
				initonly ProjectionInfo ^Arc1950UTMZone34S;
				initonly ProjectionInfo ^Arc1950UTMZone35S;
				initonly ProjectionInfo ^Arc1950UTMZone36S;
				initonly ProjectionInfo ^Arc1960UTMZone35N;
				initonly ProjectionInfo ^Arc1960UTMZone35S;
				initonly ProjectionInfo ^Arc1960UTMZone36N;
				initonly ProjectionInfo ^Arc1960UTMZone36S;
				initonly ProjectionInfo ^Arc1960UTMZone37N;
				initonly ProjectionInfo ^Arc1960UTMZone37S;
				initonly ProjectionInfo ^ATS1977UTMZone19N;
				initonly ProjectionInfo ^ATS1977UTMZone20N;
				initonly ProjectionInfo ^AzoresCentral1995UTMZone26N;
				initonly ProjectionInfo ^AzoresOriental1995UTMZone26N;
				initonly ProjectionInfo ^BataviaUTMZone48S;
				initonly ProjectionInfo ^BataviaUTMZone49S;
				initonly ProjectionInfo ^BataviaUTMZone50S;
				initonly ProjectionInfo ^BissauUTMZone28N;
				initonly ProjectionInfo ^BogotaUTMZone17N;
				initonly ProjectionInfo ^BogotaUTMZone18N;
				initonly ProjectionInfo ^CamacupaUTMZone32S;
				initonly ProjectionInfo ^CamacupaUTMZone33S;
				initonly ProjectionInfo ^CampoInchauspeUTM19S;
				initonly ProjectionInfo ^CampoInchauspeUTM20S;
				initonly ProjectionInfo ^CapeUTMZone34S;
				initonly ProjectionInfo ^CapeUTMZone35S;
				initonly ProjectionInfo ^CapeUTMZone36S;
				initonly ProjectionInfo ^CarthageUTMZone32N;
				initonly ProjectionInfo ^Combani1950UTMZone38S;
				initonly ProjectionInfo ^Conakry1905UTMZone28N;
				initonly ProjectionInfo ^Conakry1905UTMZone29N;
				initonly ProjectionInfo ^CorregoAlegreUTMZone23S;
				initonly ProjectionInfo ^CorregoAlegreUTMZone24S;
				initonly ProjectionInfo ^CSG1967UTMZone22N;
				initonly ProjectionInfo ^DabolaUTMZone28N;
				initonly ProjectionInfo ^DabolaUTMZone29N;
				initonly ProjectionInfo ^Datum73UTMZone29N;
				initonly ProjectionInfo ^DoualaUTMZone32N;
				initonly ProjectionInfo ^ED1950ED77UTMZone38N;
				initonly ProjectionInfo ^ED1950ED77UTMZone39N;
				initonly ProjectionInfo ^ED1950ED77UTMZone40N;
				initonly ProjectionInfo ^ED1950ED77UTMZone41N;
				initonly ProjectionInfo ^ELD1979UTMZone32N;
				initonly ProjectionInfo ^ELD1979UTMZone33N;
				initonly ProjectionInfo ^ELD1979UTMZone34N;
				initonly ProjectionInfo ^ELD1979UTMZone35N;
				initonly ProjectionInfo ^ETRF1989UTMZone28N;
				initonly ProjectionInfo ^ETRF1989UTMZone29N;
				initonly ProjectionInfo ^ETRF1989UTMZone30N;
				initonly ProjectionInfo ^ETRF1989UTMZone31N;
				initonly ProjectionInfo ^ETRF1989UTMZone32N;
				initonly ProjectionInfo ^ETRF1989UTMZone33N;
				initonly ProjectionInfo ^ETRF1989UTMZone34N;
				initonly ProjectionInfo ^ETRF1989UTMZone35N;
				initonly ProjectionInfo ^ETRF1989UTMZone36N;
				initonly ProjectionInfo ^ETRF1989UTMZone37N;
				initonly ProjectionInfo ^ETRF1989UTMZone38N;
				initonly ProjectionInfo ^ETRS1989UTMZone26N;
				initonly ProjectionInfo ^ETRS1989UTMZone27N;
				initonly ProjectionInfo ^ETRS1989UTMZone28N;
				initonly ProjectionInfo ^ETRS1989UTMZone29N;
				initonly ProjectionInfo ^ETRS1989UTMZone30N;
				initonly ProjectionInfo ^ETRS1989UTMZone31N;
				initonly ProjectionInfo ^ETRS1989UTMZone32N;
				initonly ProjectionInfo ^ETRS1989UTMZone33N;
				initonly ProjectionInfo ^ETRS1989UTMZone34N;
				initonly ProjectionInfo ^ETRS1989UTMZone35N;
				initonly ProjectionInfo ^ETRS1989UTMZone36N;
				initonly ProjectionInfo ^ETRS1989UTMZone37N;
				initonly ProjectionInfo ^ETRS1989UTMZone38N;
				initonly ProjectionInfo ^ETRS1989UTMZone39N;
				initonly ProjectionInfo ^EuropeanDatum1950UTMZone28N;
				initonly ProjectionInfo ^EuropeanDatum1950UTMZone29N;
				initonly ProjectionInfo ^EuropeanDatum1950UTMZone30N;
				initonly ProjectionInfo ^EuropeanDatum1950UTMZone31N;
				initonly ProjectionInfo ^EuropeanDatum1950UTMZone32N;
				initonly ProjectionInfo ^EuropeanDatum1950UTMZone33N;
				initonly ProjectionInfo ^EuropeanDatum1950UTMZone34N;
				initonly ProjectionInfo ^EuropeanDatum1950UTMZone35N;
				initonly ProjectionInfo ^EuropeanDatum1950UTMZone36N;
				initonly ProjectionInfo ^EuropeanDatum1950UTMZone37N;
				initonly ProjectionInfo ^EuropeanDatum1950UTMZone38N;
				initonly ProjectionInfo ^FahudUTMZone39N;
				initonly ProjectionInfo ^FahudUTMZone40N;
				initonly ProjectionInfo ^FortDesaixUTMZone20N;
				initonly ProjectionInfo ^FortMarigotUTMZone20N;
				initonly ProjectionInfo ^GarouaUTMZone33N;
				initonly ProjectionInfo ^GraciosaBaseSW1948UTMZone26N;
				initonly ProjectionInfo ^GrandComorosUTMZone38S;
				initonly ProjectionInfo ^HitoXVIII1963UTMZone19S;
				initonly ProjectionInfo ^Hjorsey1955UTMZone26N;
				initonly ProjectionInfo ^Hjorsey1955UTMZone27N;
				initonly ProjectionInfo ^Hjorsey1955UTMZone28N;
				initonly ProjectionInfo ^HongKong1980UTMZone49N;
				initonly ProjectionInfo ^HongKong1980UTMZone50N;
				initonly ProjectionInfo ^IGM1995UTMZone32N;
				initonly ProjectionInfo ^IGM1995UTMZone33N;
				initonly ProjectionInfo ^IGN53MareUTMZone58S;
				initonly ProjectionInfo ^IGN56LifouUTMZone58S;
				initonly ProjectionInfo ^IGN72GrandeTerreUTMZone58S;
				initonly ProjectionInfo ^IGN72NukuHivaUTMZone7S;
				initonly ProjectionInfo ^Indian1954UTMZone46N;
				initonly ProjectionInfo ^Indian1954UTMZone47N;
				initonly ProjectionInfo ^Indian1954UTMZone48N;
				initonly ProjectionInfo ^Indian1960UTMZone48N;
				initonly ProjectionInfo ^Indian1960UTMZone49N;
				initonly ProjectionInfo ^Indian1975UTMZone47N;
				initonly ProjectionInfo ^Indian1975UTMZone48N;
				initonly ProjectionInfo ^Indonesia1974UTMZone46N;
				initonly ProjectionInfo ^Indonesia1974UTMZone46S;
				initonly ProjectionInfo ^Indonesia1974UTMZone47N;
				initonly ProjectionInfo ^Indonesia1974UTMZone47S;
				initonly ProjectionInfo ^Indonesia1974UTMZone48N;
				initonly ProjectionInfo ^Indonesia1974UTMZone48S;
				initonly ProjectionInfo ^Indonesia1974UTMZone49N;
				initonly ProjectionInfo ^Indonesia1974UTMZone49S;
				initonly ProjectionInfo ^Indonesia1974UTMZone50N;
				initonly ProjectionInfo ^Indonesia1974UTMZone50S;
				initonly ProjectionInfo ^Indonesia1974UTMZone51N;
				initonly ProjectionInfo ^Indonesia1974UTMZone51S;
				initonly ProjectionInfo ^Indonesia1974UTMZone52N;
				initonly ProjectionInfo ^Indonesia1974UTMZone52S;
				initonly ProjectionInfo ^Indonesia1974UTMZone53N;
				initonly ProjectionInfo ^Indonesia1974UTMZone53S;
				initonly ProjectionInfo ^Indonesia1974UTMZone54S;
				initonly ProjectionInfo ^IRENET95UTMZone29N;
				initonly ProjectionInfo ^JGD2000UTMZone51N;
				initonly ProjectionInfo ^JGD2000UTMZone52N;
				initonly ProjectionInfo ^JGD2000UTMZone53N;
				initonly ProjectionInfo ^JGD2000UTMZone54N;
				initonly ProjectionInfo ^JGD2000UTMZone55N;
				initonly ProjectionInfo ^JGD2000UTMZone56N;
				initonly ProjectionInfo ^K01949UTMZone42S;
				initonly ProjectionInfo ^KertauUTMZone47N;
				initonly ProjectionInfo ^KertauUTMZone48N;
				initonly ProjectionInfo ^KousseriUTMZone33N;
				initonly ProjectionInfo ^LaCanoaUTMZone18N;
				initonly ProjectionInfo ^LaCanoaUTMZone19N;
				initonly ProjectionInfo ^LaCanoaUTMZone20N;
				initonly ProjectionInfo ^LaCanoaUTMZone21N;
				initonly ProjectionInfo ^Locodjo1965UTMZone29N;
				initonly ProjectionInfo ^Locodjo1965UTMZone30N;
				initonly ProjectionInfo ^LomeUTMZone31N;
				initonly ProjectionInfo ^Malongo1987UTMZone32S;
				initonly ProjectionInfo ^Manoca1962UTMZone32N;
				initonly ProjectionInfo ^MassawaUTMZone37N;
				initonly ProjectionInfo ^MhastUTMZone32S;
				initonly ProjectionInfo ^MinnaUTMZone31N;
				initonly ProjectionInfo ^MinnaUTMZone32N;
				initonly ProjectionInfo ^MOP78UTMZone1S;
				initonly ProjectionInfo ^MoznetUTMZone36S;
				initonly ProjectionInfo ^MoznetUTMZone37S;
				initonly ProjectionInfo ^MporalokoUTMZone32N;
				initonly ProjectionInfo ^MporalokoUTMZone32S;
				initonly ProjectionInfo ^NAD1927BLMZone14N;
				initonly ProjectionInfo ^NAD1927BLMZone15N;
				initonly ProjectionInfo ^NAD1927BLMZone16N;
				initonly ProjectionInfo ^NAD1927BLMZone17N;
				initonly ProjectionInfo ^NAD1983HARNUTMZone11N;
				initonly ProjectionInfo ^NAD1983HARNUTMZone12N;
				initonly ProjectionInfo ^NAD1983HARNUTMZone13N;
				initonly ProjectionInfo ^NAD1983HARNUTMZone18N;
				initonly ProjectionInfo ^NAD1983HARNUTMZone2S;
				initonly ProjectionInfo ^NAD1983HARNUTMZone4N;
				initonly ProjectionInfo ^NAD1983HARNUTMZone5N;
				initonly ProjectionInfo ^Nahrwan1967UTMZone38N;
				initonly ProjectionInfo ^Nahrwan1967UTMZone39N;
				initonly ProjectionInfo ^Nahrwan1967UTMZone40N;
				initonly ProjectionInfo ^Naparima1955UTMZone20N;
				initonly ProjectionInfo ^Naparima1972UTMZone20N;
				initonly ProjectionInfo ^NEA74NoumeaUTMZone58S;
				initonly ProjectionInfo ^NGNUTMZone38N;
				initonly ProjectionInfo ^NGNUTMZone39N;
				initonly ProjectionInfo ^NGO1948UTMZone32N;
				initonly ProjectionInfo ^NGO1948UTMZone33N;
				initonly ProjectionInfo ^NGO1948UTMZone34N;
				initonly ProjectionInfo ^NGO1948UTMZone35N;
				initonly ProjectionInfo ^NordSahara1959UTMZone29N;
				initonly ProjectionInfo ^NordSahara1959UTMZone30N;
				initonly ProjectionInfo ^NordSahara1959UTMZone31N;
				initonly ProjectionInfo ^NordSahara1959UTMZone32N;
				initonly ProjectionInfo ^NZGD1949UTMZone58S;
				initonly ProjectionInfo ^NZGD1949UTMZone59S;
				initonly ProjectionInfo ^NZGD1949UTMZone60S;
				initonly ProjectionInfo ^NZGD2000UTMZone58S;
				initonly ProjectionInfo ^NZGD2000UTMZone59S;
				initonly ProjectionInfo ^NZGD2000UTMZone60S;
				initonly ProjectionInfo ^ObservMeteorologico1939UTMZone25N;
				initonly ProjectionInfo ^OldHawaiianUTMZone4N;
				initonly ProjectionInfo ^OldHawaiianUTMZone5N;
				initonly ProjectionInfo ^PDO1993UTMZone39N;
				initonly ProjectionInfo ^PDO1993UTMZone40N;
				initonly ProjectionInfo ^PointeNoireUTMZone32S;
				initonly ProjectionInfo ^PortoSanto1936UTMZone28N;
				initonly ProjectionInfo ^PortoSanto1995UTMZone28N;
				initonly ProjectionInfo ^ProvSAmerDatumUTMZone17s;
				initonly ProjectionInfo ^ProvSAmerDatumUTMZone18N;
				initonly ProjectionInfo ^ProvSAmerDatumUTMZone18S;
				initonly ProjectionInfo ^ProvSAmerDatumUTMZone19N;
				initonly ProjectionInfo ^ProvSAmerDatumUTMZone19S;
				initonly ProjectionInfo ^ProvSAmerDatumUTMZone20N;
				initonly ProjectionInfo ^ProvSAmerDatumUTMZone20S;
				initonly ProjectionInfo ^ProvSAmerDatumUTMZone21N;
				initonly ProjectionInfo ^ProvSAmerDatumUTMZone22S;
				initonly ProjectionInfo ^PuertoRicoUTMZone20N;
				initonly ProjectionInfo ^Qornoq1927UTMZone22N;
				initonly ProjectionInfo ^Qornoq1927UTMZone23N;
				initonly ProjectionInfo ^REGVENUTMZone18N;
				initonly ProjectionInfo ^REGVENUTMZone19N;
				initonly ProjectionInfo ^REGVENUTMZone20N;
				initonly ProjectionInfo ^RGFG1995UTMZone22N;
				initonly ProjectionInfo ^RGR1992UTMZone40S;
				initonly ProjectionInfo ^RRAF1991UTMZone20N;
				initonly ProjectionInfo ^SainteAnneUTMZone20N;
				initonly ProjectionInfo ^SaintPierreetMiquelon1950UTMZone21N;
				initonly ProjectionInfo ^SambojaUTMZone50S;
				initonly ProjectionInfo ^SaoBrazUTMZone26N;
				initonly ProjectionInfo ^SapperHill1943UTMZone20S;
				initonly ProjectionInfo ^SapperHill1943UTMZone21S;
				initonly ProjectionInfo ^SchwarzeckUTMZone33S;
				initonly ProjectionInfo ^SelvagemGrande1938UTMZone28N;
				initonly ProjectionInfo ^SierraLeone1968UTMZone28N;
				initonly ProjectionInfo ^SierraLeone1968UTMZone29N;
				initonly ProjectionInfo ^SIRGASUTMZone17N;
				initonly ProjectionInfo ^SIRGASUTMZone17S;
				initonly ProjectionInfo ^SIRGASUTMZone18N;
				initonly ProjectionInfo ^SIRGASUTMZone18S;
				initonly ProjectionInfo ^SIRGASUTMZone19N;
				initonly ProjectionInfo ^SIRGASUTMZone19S;
				initonly ProjectionInfo ^SIRGASUTMZone20N;
				initonly ProjectionInfo ^SIRGASUTMZone20S;
				initonly ProjectionInfo ^SIRGASUTMZone21N;
				initonly ProjectionInfo ^SIRGASUTMZone21S;
				initonly ProjectionInfo ^SIRGASUTMZone22N;
				initonly ProjectionInfo ^SIRGASUTMZone22S;
				initonly ProjectionInfo ^SIRGASUTMZone23S;
				initonly ProjectionInfo ^SIRGASUTMZone24S;
				initonly ProjectionInfo ^SIRGASUTMZone25S;
				initonly ProjectionInfo ^SouthAmerican1969UTMZone17S;
				initonly ProjectionInfo ^SouthAmerican1969UTMZone18N;
				initonly ProjectionInfo ^SouthAmerican1969UTMZone18S;
				initonly ProjectionInfo ^SouthAmerican1969UTMZone19N;
				initonly ProjectionInfo ^SouthAmerican1969UTMZone19S;
				initonly ProjectionInfo ^SouthAmerican1969UTMZone20N;
				initonly ProjectionInfo ^SouthAmerican1969UTMZone20S;
				initonly ProjectionInfo ^SouthAmerican1969UTMZone21N;
				initonly ProjectionInfo ^SouthAmerican1969UTMZone21S;
				initonly ProjectionInfo ^SouthAmerican1969UTMZone22N;
				initonly ProjectionInfo ^SouthAmerican1969UTMZone22S;
				initonly ProjectionInfo ^SouthAmerican1969UTMZone23S;
				initonly ProjectionInfo ^SouthAmerican1969UTMZone24S;
				initonly ProjectionInfo ^SouthAmerican1969UTMZone25S;
				initonly ProjectionInfo ^ST71BelepUTMZone58S;
				initonly ProjectionInfo ^ST84IledesPinsUTMZone58S;
				initonly ProjectionInfo ^ST87OuveaUTMZone58S;
				initonly ProjectionInfo ^SudanUTMZone35N;
				initonly ProjectionInfo ^SudanUTMZone36N;
				initonly ProjectionInfo ^TahaaUTMZone5S;
				initonly ProjectionInfo ^TahitiUTMZone6S;
				initonly ProjectionInfo ^Tananarive1925UTMZone38S;
				initonly ProjectionInfo ^Tananarive1925UTMZone39S;
				initonly ProjectionInfo ^TeteUTMZone36S;
				initonly ProjectionInfo ^TeteUTMZone37S;
				initonly ProjectionInfo ^Timbalai1948UTMZone49N;
				initonly ProjectionInfo ^Timbalai1948UTMZone50N;
				initonly ProjectionInfo ^TokyoUTMZone51N;
				initonly ProjectionInfo ^TokyoUTMZone52N;
				initonly ProjectionInfo ^TokyoUTMZone53N;
				initonly ProjectionInfo ^TokyoUTMZone54N;
				initonly ProjectionInfo ^TokyoUTMZone55N;
				initonly ProjectionInfo ^TokyoUTMZone56N;
				initonly ProjectionInfo ^TrucialCoast1948UTMZone39N;
				initonly ProjectionInfo ^TrucialCoast1948UTMZone40N;
				initonly ProjectionInfo ^YemenNGN1996UTMZone38N;
				initonly ProjectionInfo ^YemenNGN1996UTMZone39N;
				initonly ProjectionInfo ^Yoff1972UTMZone28N;
				initonly ProjectionInfo ^Zanderij1972UTMZone21N;


				#pragma endregion

				#pragma region Constructors

				/// <summary>
				/// Creates a new instance of UtmOther
				/// </summary>
				UtmOther();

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
