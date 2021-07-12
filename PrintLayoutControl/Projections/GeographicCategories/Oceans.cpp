using namespace System;

#include "Oceans.h"
#include "../ProjectionInfo.h"

namespace TopoGraphicxGIS
{
	namespace Projections
	{
		namespace GeographicCategories
		{

			Oceans::Oceans()
			{
				AlaskanIslands = gcnew ProjectionInfo("+proj=longlat +ellps=clrk66 +no_defs ");
				AmericanSamoa1962 = gcnew ProjectionInfo("+proj=longlat +ellps=clrk66 +no_defs ");
				Anguilla1957 = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				Anna1Astro1965 = gcnew ProjectionInfo("+proj=longlat +ellps=aust_SA +no_defs ");
				Antigua1943 = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				AscensionIsland1958 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				AstroBeaconE1945 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				AstroDOS714 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				AstronomicalStation1952 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				AzoresCentral1948 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				AzoresCentral1995 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				AzoresOccidental1939 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				AzoresOriental1940 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				AzoresOriental1995 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				BabSouth = gcnew ProjectionInfo("+proj=longlat +ellps=clrk66 +no_defs ");
				Barbados = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				Barbados1938 = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				BellevueIGN = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				Bermuda1957 = gcnew ProjectionInfo("+proj=longlat +ellps=clrk66 +no_defs ");
				Bermuda2000 = gcnew ProjectionInfo("+proj=longlat +ellps=WGS84 +no_defs ");
				CantonAstro1966 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				ChathamIslandAstro1971 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				Combani1950 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				CSG1967 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				Dominica1945 = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				DOS1968 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				EasterIsland1967 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				FortDesaix = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				FortMarigot = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				FortThomas1955 = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				Gan1970 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				GraciosaBaseSW1948 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				GrandComoros = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				Grenada1953 = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				Guam1963 = gcnew ProjectionInfo("+proj=longlat +ellps=clrk66 +no_defs ");
				GUX1Astro = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				Hjorsey1955 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				IGN53Mare = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				IGN56Lifou = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				IGN72GrandeTerre = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				IGN72NukuHiva = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				ISTS061Astro1968 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				ISTS073Astro1969 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				Jamaica1875 = gcnew ProjectionInfo("+proj=longlat +a=6378249.138 +b=6356514.959419348 +no_defs ");
				Jamaica1969 = gcnew ProjectionInfo("+proj=longlat +ellps=clrk66 +no_defs ");
				JohnstonIsland1961 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				K01949 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				KerguelenIsland1949 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				KusaieAstro1951 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				LC5Astro1961 = gcnew ProjectionInfo("+proj=longlat +ellps=clrk66 +no_defs ");
				Madeira1936 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				Mahe1971 = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				Majuro = gcnew ProjectionInfo("+proj=longlat +ellps=clrk66 +no_defs ");
				MidwayAstro1961 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				Montserrat1958 = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				MOP78 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				NEA74Noumea = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				ObservMeteorologico1939 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				OldHawaiian = gcnew ProjectionInfo("+proj=longlat +ellps=clrk66 +no_defs ");
				PicodeLasNieves = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				PitcairnAstro1967 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				PitondesNeiges = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				Pohnpei = gcnew ProjectionInfo("+proj=longlat +ellps=clrk66 +no_defs ");
				PortoSanto1936 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				PortoSanto1995 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				PuertoRico = gcnew ProjectionInfo("+proj=longlat +ellps=clrk66 +no_defs ");
				Reunion = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				RGFG1995 = gcnew ProjectionInfo("+proj=longlat +ellps=GRS80 +no_defs ");
				RGNC1991 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				RGR1992 = gcnew ProjectionInfo("+proj=longlat +ellps=GRS80 +no_defs ");
				RRAF1991 = gcnew ProjectionInfo("+proj=longlat +ellps=WGS84 +no_defs ");
				SaintPierreetMiquelon1950 = gcnew ProjectionInfo("+proj=longlat +ellps=clrk66 +no_defs ");
				SainteAnne = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				SantoDOS1965 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				SaoBraz = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				SapperHill1943 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				SelvagemGrande1938 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				StKitts1955 = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				StLucia1955 = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				StVincent1945 = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				ST71Belep = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				ST84IledesPins = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				ST87Ouvea = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				Tahaa = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				Tahiti = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				TernIslandAstro1961 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				TristanAstro1968 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				VitiLevu1916 = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				WakeIslandAstro1952 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				WakeEniwetok1960 = gcnew ProjectionInfo("+proj=longlat +a=6378270 +b=6356794.343434343 +no_defs ");

			}
		}
	}
}
