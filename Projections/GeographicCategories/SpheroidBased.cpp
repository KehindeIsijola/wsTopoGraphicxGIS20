using namespace System;

#include "SpheroidBased.h"
#include "../ProjectionInfo.h"

namespace TopoGraphicxGIS
{
	namespace Projections
	{
		namespace GeographicCategories
		{

			SpheroidBased::SpheroidBased()
			{

				Airy1830 = gcnew ProjectionInfo("+proj=longlat +ellps=airy +no_defs ");
				Airymodified = gcnew ProjectionInfo("+proj=longlat +a=6377340.189 +b=6356034.447938534 +no_defs ");
				AustralianNational = gcnew ProjectionInfo("+proj=longlat +ellps=aust_SA +no_defs ");
				Authalicsphere = gcnew ProjectionInfo("+proj=longlat +a=6371000 +b=6371000 +no_defs ");
				AuthalicsphereARCINFO = gcnew ProjectionInfo("+proj=longlat +a=6370997 +b=6370997 +no_defs ");
				AverageTerrestrialSystem1977 = gcnew ProjectionInfo("+proj=longlat +a=6378135 +b=6356750.304921594 +no_defs ");
				Bessel1841 = gcnew ProjectionInfo("+proj=longlat +ellps=bessel +no_defs ");
				Besselmodified = gcnew ProjectionInfo("+proj=longlat +a=6377492.018 +b=6356173.508712696 +no_defs ");
				BesselNamibia = gcnew ProjectionInfo("+proj=longlat +ellps=bess_nam +no_defs ");
				Clarke1858 = gcnew ProjectionInfo("+proj=longlat +a=6378293.639 +b=6356617.98149216 +no_defs ");
				Clarke1866 = gcnew ProjectionInfo("+proj=longlat +ellps=clrk66 +no_defs ");
				Clarke1866Michigan = gcnew ProjectionInfo("+proj=longlat +a=6378450.047 +b=6356826.620025999 +no_defs ");
				Clarke1880 = gcnew ProjectionInfo("+proj=longlat +a=6378249.138 +b=6356514.959419348 +no_defs ");
				Clarke1880Arc = gcnew ProjectionInfo("+proj=longlat +a=6378249.145 +b=6356514.966395495 +no_defs ");
				Clarke1880Benoit = gcnew ProjectionInfo("+proj=longlat +a=6378300.79 +b=6356566.430000036 +no_defs ");
				Clarke1880IGN = gcnew ProjectionInfo("+proj=longlat +a=6378249.2 +b=6356514.999904194 +no_defs ");
				Clarke1880RGS = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				Clarke1880SGA = gcnew ProjectionInfo("+proj=longlat +a=6378249.2 +b=6356514.996941779 +no_defs ");
				Everestdefinition1967 = gcnew ProjectionInfo("+proj=longlat +ellps=evrstSS +no_defs ");
				Everestdefinition1975 = gcnew ProjectionInfo("+proj=longlat +a=6377301.243 +b=6356100.228368102 +no_defs ");
				Everest1830 = gcnew ProjectionInfo("+proj=longlat +a=6377276.345 +b=6356075.41314024 +no_defs ");
				Everestmodified = gcnew ProjectionInfo("+proj=longlat +a=6377304.063 +b=6356103.041812424 +no_defs ");
				Everestmodified1969 = gcnew ProjectionInfo("+proj=longlat +a=6377295.664 +b=6356094.667915204 +no_defs ");
				Fischer1960 = gcnew ProjectionInfo("+proj=longlat +a=6378166 +b=6356784.283607107 +no_defs ");
				Fischer1968 = gcnew ProjectionInfo("+proj=longlat +a=6378150 +b=6356768.337244385 +no_defs ");
				Fischermodified = gcnew ProjectionInfo("+proj=longlat +ellps=fschr60m +no_defs ");
				GRS1967 = gcnew ProjectionInfo("+proj=longlat +ellps=GRS67 +no_defs ");
				GRS1980 = gcnew ProjectionInfo("+proj=longlat +ellps=GRS80 +no_defs ");
				Helmert1906 = gcnew ProjectionInfo("+proj=longlat +ellps=helmert +no_defs ");
				Hough1960 = gcnew ProjectionInfo("+proj=longlat +a=6378270 +b=6356794.343434343 +no_defs ");
				IndonesianNational = gcnew ProjectionInfo("+proj=longlat +a=6378160 +b=6356774.50408554 +no_defs ");
				International1924 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				International1967 = gcnew ProjectionInfo("+proj=longlat +ellps=aust_SA +no_defs ");
				Krasovsky1940 = gcnew ProjectionInfo("+proj=longlat +ellps=krass +no_defs ");
				OSU1986geoidalmodel = gcnew ProjectionInfo("+proj=longlat +a=6378136.2 +b=6356751.516671965 +no_defs ");
				OSU1991geoidalmodel = gcnew ProjectionInfo("+proj=longlat +a=6378136.3 +b=6356751.616336684 +no_defs ");
				Plessis1817 = gcnew ProjectionInfo("+proj=longlat +a=6376523 +b=6355862.933255573 +no_defs ");
				SphereEMEP = gcnew ProjectionInfo("+proj=longlat +a=6370000 +b=6370000 +no_defs ");
				Struve1860 = gcnew ProjectionInfo("+proj=longlat +a=6378297 +b=6356655.847080379 +no_defs ");
				Transitpreciseephemeris = gcnew ProjectionInfo("+proj=longlat +ellps=WGS66 +no_defs ");
				Walbeck = gcnew ProjectionInfo("+proj=longlat +a=6376896 +b=6355834.846687364 +no_defs ");
				WarOffice = gcnew ProjectionInfo("+proj=longlat +a=6378300.583 +b=6356752.270219594 +no_defs ");
				WGS1966 = gcnew ProjectionInfo("+proj=longlat +ellps=WGS66 +no_defs ");


			}
		}
	}
}
