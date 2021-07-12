using namespace System;

#include "Africa.h"
#include "../ProjectionInfo.h"

namespace TopoGraphicxGIS
{
	namespace Projections
	{
		namespace GeographicCategories
		{

			Africa::Africa()
			{
				Abidjan1987 = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				Accra = gcnew ProjectionInfo("+proj=longlat +a=6378300 +b=6356751.689189189 +no_defs ");
				Adindan = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				Afgooye = gcnew ProjectionInfo("+proj=longlat +ellps=krass +no_defs ");
				Agadez = gcnew ProjectionInfo("+proj=longlat +a=6378249.2 +b=6356514.999904194 +no_defs ");
				AinelAbd1970 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				Arc1950 = gcnew ProjectionInfo("+proj=longlat +a=6378249.145 +b=6356514.966395495 +no_defs ");
				Arc1960 = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				AyabelleLighthouse = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				Beduaram = gcnew ProjectionInfo("+proj=longlat +a=6378249.2 +b=6356514.999904194 +no_defs ");
				Bissau = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				Camacupa = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				Cape = gcnew ProjectionInfo("+proj=longlat +a=6378249.145 +b=6356514.966395495 +no_defs ");
				Carthage = gcnew ProjectionInfo("+proj=longlat +a=6378249.2 +b=6356514.999904194 +no_defs ");
				Carthagedegrees = gcnew ProjectionInfo("+proj=longlat +a=6378249.2 +b=6356514.999904194 +no_defs ");
				CarthageParis = gcnew ProjectionInfo("+proj=longlat +a=6378249.2 +b=6356514.999904194 +pm=2.337229166666667 +no_defs ");
				Conakry1905 = gcnew ProjectionInfo("+proj=longlat +a=6378249.2 +b=6356514.999904194 +no_defs ");
				CotedIvoire = gcnew ProjectionInfo("+proj=longlat +a=6378249.2 +b=6356514.999904194 +no_defs ");
				Dabola = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				Douala = gcnew ProjectionInfo("+proj=longlat +a=6378249.2 +b=6356514.999904194 +no_defs ");
				Douala1948 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				Egypt1907 = gcnew ProjectionInfo("+proj=longlat +ellps=helmert +no_defs ");
				Egypt1930 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				EuropeanDatum1950 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				EuropeanLibyanDatum1979 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				Garoua = gcnew ProjectionInfo("+proj=longlat +a=6378249.2 +b=6356514.999904194 +no_defs ");
				Hartebeesthoek1994 = gcnew ProjectionInfo("+proj=longlat +ellps=WGS84 +no_defs ");
				Kousseri = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				KuwaitOilCompany = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				KuwaitUtility = gcnew ProjectionInfo("+proj=longlat +ellps=GRS80 +no_defs ");
				Leigon = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				Liberia1964 = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				Locodjo1965 = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				Lome = gcnew ProjectionInfo("+proj=longlat +a=6378249.2 +b=6356514.999904194 +no_defs ");
				Madzansua = gcnew ProjectionInfo("+proj=longlat +ellps=clrk66 +no_defs ");
				Mahe1971 = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				Malongo1987 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				Manoca = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				Manoca1962 = gcnew ProjectionInfo("+proj=longlat +a=6378249.2 +b=6356514.999904194 +no_defs ");
				Massawa = gcnew ProjectionInfo("+proj=longlat +ellps=bessel +no_defs ");
				Merchich = gcnew ProjectionInfo("+proj=longlat +a=6378249.2 +b=6356514.999904194 +no_defs ");
				Merchichdegrees = gcnew ProjectionInfo("+proj=longlat +a=6378249.2 +b=6356514.999904194 +no_defs ");
				Mhast = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				Minna = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				Moznet = gcnew ProjectionInfo("+proj=longlat +ellps=WGS84 +no_defs ");
				Mporaloko = gcnew ProjectionInfo("+proj=longlat +a=6378249.2 +b=6356514.999904194 +no_defs ");
				Nahrwan1967 = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				NationalGeodeticNetworkKuwait = gcnew ProjectionInfo("+proj=longlat +ellps=WGS84 +no_defs ");
				NordSahara1959 = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				NordSahara1959Paris = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +pm=2.337229166666667 +no_defs ");
				Observatario = gcnew ProjectionInfo("+proj=longlat +ellps=clrk66 +no_defs ");
				Oman = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				Palestine1923 = gcnew ProjectionInfo("+proj=longlat +a=6378300.79 +b=6356566.430000036 +no_defs ");
				PDO1993 = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				Point58 = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				PointeNoire = gcnew ProjectionInfo("+proj=longlat +a=6378249.2 +b=6356514.999904194 +no_defs ");
				Qatar = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				Qatar1948 = gcnew ProjectionInfo("+proj=longlat +ellps=helmert +no_defs ");
				Schwarzeck = gcnew ProjectionInfo("+proj=longlat +ellps=bess_nam +no_defs ");
				SierraLeone1924 = gcnew ProjectionInfo("+proj=longlat +a=6378300 +b=6356751.689189189 +no_defs ");
				SierraLeone1960 = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				SierraLeone1968 = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				SouthYemen = gcnew ProjectionInfo("+proj=longlat +ellps=krass +no_defs ");
				Sudan = gcnew ProjectionInfo("+proj=longlat +a=6378249.2 +b=6356514.999904194 +no_defs ");
				Tananarive1925 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				Tananarive1925Paris = gcnew ProjectionInfo("+proj=longlat +ellps=intl +pm=2.337229166666667 +no_defs ");
				Tete = gcnew ProjectionInfo("+proj=longlat +ellps=clrk66 +no_defs ");
				TrucialCoast1948 = gcnew ProjectionInfo("+proj=longlat +ellps=helmert +no_defs ");
				Voirol1875 = gcnew ProjectionInfo("+proj=longlat +a=6378249.2 +b=6356514.999904194 +no_defs ");
				Voirol1875degrees = gcnew ProjectionInfo("+proj=longlat +a=6378249.2 +b=6356514.999904194 +no_defs ");
				Voirol1875Paris = gcnew ProjectionInfo("+proj=longlat +a=6378249.2 +b=6356514.999904194 +pm=2.337229166666667 +no_defs ");
				VoirolUnifie1960 = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				VoirolUnifie1960degrees = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				VoirolUnifie1960Paris = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +pm=2.337229166666667 +no_defs ");
				YemenNGN1996 = gcnew ProjectionInfo("+proj=longlat +ellps=WGS84 +no_defs ");
				Yoff = gcnew ProjectionInfo("+proj=longlat +a=6378249.2 +b=6356514.999904194 +no_defs ");

			}
		}
	}
}
