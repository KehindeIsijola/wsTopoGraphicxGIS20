using namespace System;

#include "Asia.h"
#include "../ProjectionInfo.h"

namespace TopoGraphicxGIS
{
	namespace Projections
	{
		namespace GeographicCategories
		{

			Asia::Asia()
			{
				AinelAbd1970 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				Batavia = gcnew ProjectionInfo("+proj=longlat +ellps=bessel +no_defs ");
				BataviaJakarta = gcnew ProjectionInfo("+proj=longlat +ellps=bessel +pm=106.8077194444444 +no_defs ");
				Beijing1954 = gcnew ProjectionInfo("+proj=longlat +ellps=krass +no_defs ");
				BukitRimpah = gcnew ProjectionInfo("+proj=longlat +ellps=bessel +no_defs ");
				DeirezZor = gcnew ProjectionInfo("+proj=longlat +a=6378249.2 +b=6356514.999904194 +no_defs ");
				European1950ED77 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				EuropeanDatum1950 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				EverestBangladesh = gcnew ProjectionInfo("+proj=longlat +a=6377276.345 +b=6356075.41314024 +no_defs ");
				EverestIndiaandNepal = gcnew ProjectionInfo("+proj=longlat +a=6377301.243 +b=6356100.230165384 +no_defs ");
				Everestdef1962 = gcnew ProjectionInfo("+proj=longlat +a=6377301.243 +b=6356100.230165384 +no_defs ");
				Everestdef1967 = gcnew ProjectionInfo("+proj=longlat +ellps=evrstSS +no_defs ");
				Everestdef1975 = gcnew ProjectionInfo("+proj=longlat +a=6377299.151 +b=6356098.145120132 +no_defs ");
				Everest1830 = gcnew ProjectionInfo("+proj=longlat +a=6377299.36 +b=6356098.35162804 +no_defs ");
				EverestModified = gcnew ProjectionInfo("+proj=longlat +a=6377304.063 +b=6356103.041812424 +no_defs ");
				Fahud = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				FD1958 = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				Gandajika1970 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				GunungSegara = gcnew ProjectionInfo("+proj=longlat +ellps=bessel +no_defs ");
				GunungSegaraJakarta = gcnew ProjectionInfo("+proj=longlat +ellps=bessel +pm=106.8077194444444 +no_defs ");
				Hanoi1972 = gcnew ProjectionInfo("+proj=longlat +ellps=krass +no_defs ");
				HeratNorth = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				HongKong1963 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				HongKong1980 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				HuTzuShan = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				IGM1995 = gcnew ProjectionInfo("+proj=longlat +ellps=WGS84 +no_defs ");
				IKBD1992 = gcnew ProjectionInfo("+proj=longlat +ellps=WGS84 +no_defs ");
				Indian1954 = gcnew ProjectionInfo("+proj=longlat +a=6377276.345 +b=6356075.41314024 +no_defs ");
				Indian1960 = gcnew ProjectionInfo("+proj=longlat +a=6377276.345 +b=6356075.41314024 +no_defs ");
				Indian1975 = gcnew ProjectionInfo("+proj=longlat +a=6377276.345 +b=6356075.41314024 +no_defs ");
				IndonesianDatum1974 = gcnew ProjectionInfo("+proj=longlat +a=6378160 +b=6356774.50408554 +no_defs ");
				Israel = gcnew ProjectionInfo("+proj=longlat +ellps=GRS80 +no_defs ");
				JGD2000 = gcnew ProjectionInfo("+proj=longlat +ellps=GRS80 +no_defs ");
				Jordan = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				Kalianpur1880 = gcnew ProjectionInfo("+proj=longlat +a=6377299.36 +b=6356098.35162804 +no_defs ");
				Kalianpur1937 = gcnew ProjectionInfo("+proj=longlat +a=6377276.345 +b=6356075.41314024 +no_defs ");
				Kalianpur1962 = gcnew ProjectionInfo("+proj=longlat +a=6377301.243 +b=6356100.230165384 +no_defs ");
				Kalianpur1975 = gcnew ProjectionInfo("+proj=longlat +a=6377299.151 +b=6356098.145120132 +no_defs ");
				Kandawala = gcnew ProjectionInfo("+proj=longlat +a=6377276.345 +b=6356075.41314024 +no_defs ");
				Kertau = gcnew ProjectionInfo("+proj=longlat +a=6377304.063 +b=6356103.038993155 +no_defs ");
				KoreanDatum1985 = gcnew ProjectionInfo("+proj=longlat +ellps=bessel +no_defs ");
				KoreanDatum1995 = gcnew ProjectionInfo("+proj=longlat +ellps=WGS84 +no_defs ");
				KuwaitOilCompany = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				KuwaitUtility = gcnew ProjectionInfo("+proj=longlat +ellps=GRS80 +no_defs ");
				Luzon1911 = gcnew ProjectionInfo("+proj=longlat +ellps=clrk66 +no_defs ");
				Makassar = gcnew ProjectionInfo("+proj=longlat +ellps=bessel +no_defs ");
				MakassarJakarta = gcnew ProjectionInfo("+proj=longlat +ellps=bessel +pm=106.8077194444444 +no_defs ");
				Nahrwan1967 = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				NationalGeodeticNetworkKuwait = gcnew ProjectionInfo("+proj=longlat +ellps=WGS84 +no_defs ");
				ObservatorioMeteorologico1965 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				Oman = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				Padang1884 = gcnew ProjectionInfo("+proj=longlat +ellps=bessel +no_defs ");
				Padang1884Jakarta = gcnew ProjectionInfo("+proj=longlat +ellps=bessel +pm=106.8077194444444 +no_defs ");
				Palestine1923 = gcnew ProjectionInfo("+proj=longlat +a=6378300.79 +b=6356566.430000036 +no_defs ");
				Pulkovo1942 = gcnew ProjectionInfo("+proj=longlat +ellps=krass +no_defs ");
				Pulkovo1995 = gcnew ProjectionInfo("+proj=longlat +ellps=krass +no_defs ");
				Qatar = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				Qatar1948 = gcnew ProjectionInfo("+proj=longlat +ellps=helmert +no_defs ");
				QND1995 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				Rassadiran = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				Samboja = gcnew ProjectionInfo("+proj=longlat +ellps=bessel +no_defs ");
				Segora = gcnew ProjectionInfo("+proj=longlat +ellps=bessel +no_defs ");
				Serindung = gcnew ProjectionInfo("+proj=longlat +ellps=bessel +no_defs ");
				SouthAsiaSingapore = gcnew ProjectionInfo("+proj=longlat +ellps=fschr60m +no_defs ");
				Timbalai1948 = gcnew ProjectionInfo("+proj=longlat +ellps=evrstSS +no_defs ");
				Tokyo = gcnew ProjectionInfo("+proj=longlat +ellps=bessel +no_defs ");
				TrucialCoast1948 = gcnew ProjectionInfo("+proj=longlat +ellps=helmert +no_defs ");
				Xian1980 = gcnew ProjectionInfo("+proj=longlat +a=6378140 +b=6356755.288157528 +no_defs ");

			}
		}
	}
}
