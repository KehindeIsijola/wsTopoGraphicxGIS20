using namespace System;

#include "Europe.h"
#include "../ProjectionInfo.h"

namespace TopoGraphicxGIS
{
	namespace Projections
	{
		namespace ProjectedCategories
		{

			Europe::Europe()
			{
				EMEP150KilometerGrid = gcnew ProjectionInfo("+a=6370000 +b=6370000 +to_meter=150000 +no_defs ");
				EMEP50KilometerGrid = gcnew ProjectionInfo("+a=6370000 +b=6370000 +to_meter=50000 +no_defs ");
				ETRS1989LAEA = gcnew ProjectionInfo("+proj=laea +lat_0=52 +lon_0=10 +x_0=4321000 +y_0=3210000 +ellps=GRS80 +units=m +no_defs ");
				ETRS1989LCC = gcnew ProjectionInfo("+proj=lcc +lat_1=35 +lat_2=65 +lat_0=52 +lon_0=10 +x_0=4000000 +y_0=2800000 +ellps=GRS80 +units=m +no_defs ");
				EuropeAlbersEqualAreaConic = gcnew ProjectionInfo("+proj=aea +lat_1=43 +lat_2=62 +lat_0=30 +lon_0=10 +x_0=0 +y_0=0 +ellps=intl +units=m +no_defs ");
				EuropeEquidistantConic = gcnew ProjectionInfo("+proj=eqdc +lat_0=0 +lon_0=0 +lat_1=43 +lat_2=62 +x_0=0 +y_0=0 +ellps=intl +units=m +no_defs ");
				EuropeLambertConformalConic = gcnew ProjectionInfo("+proj=lcc +lat_1=43 +lat_2=62 +lat_0=30 +lon_0=10 +x_0=0 +y_0=0 +ellps=intl +units=m +no_defs ");

			}
		}
	}
}
