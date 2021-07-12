using namespace System;

#include "Polar.h"
#include "../ProjectionInfo.h"

namespace TopoGraphicxGIS
{
	namespace Projections
	{
		namespace ProjectedCategories
		{

			Polar::Polar()
			{
				NorthPoleAzimuthalEquidistant = gcnew ProjectionInfo("+proj=aeqd +lat_0=90 +lon_0=0 +x_0=0 +y_0=0 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				NorthPoleGnomonic = gcnew ProjectionInfo("+proj=gnom +lat_0=90 +lon_0=0 +x_0=0 +y_0=0 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				NorthPoleLambertAzimuthalEqualArea = gcnew ProjectionInfo("+proj=laea +lat_0=90 +lon_0=0 +x_0=0 +y_0=0 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				NorthPoleOrthographic = gcnew ProjectionInfo("+proj=ortho +lat_0=90 +lon_0=0 +x_0=0 +y_0=0 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				NorthPoleStereographic = gcnew ProjectionInfo("+proj=stere +lat_0=90 +lon_0=0 +x_0=0 +y_0=0 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				Perroud1950TerreAdeliePolarStereographic = gcnew ProjectionInfo("+ellps=intl +units=m +no_defs ");
				Petrels1972TerreAdeliePolarStereographic = gcnew ProjectionInfo("+ellps=intl +units=m +no_defs ");
				SouthPoleAzimuthalEquidistant = gcnew ProjectionInfo("+proj=aeqd +lat_0=-90 +lon_0=0 +x_0=0 +y_0=0 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				SouthPoleGnomonic = gcnew ProjectionInfo("+proj=gnom +lat_0=-90 +lon_0=0 +x_0=0 +y_0=0 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				SouthPoleLambertAzimuthalEqualArea = gcnew ProjectionInfo("+proj=laea +lat_0=-90 +lon_0=0 +x_0=0 +y_0=0 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				SouthPoleOrthographic = gcnew ProjectionInfo("+proj=ortho +lat_0=-90 +lon_0=0 +x_0=0 +y_0=0 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				SouthPoleStereographic = gcnew ProjectionInfo("+proj=stere +lat_0=-90 +lon_0=0 +x_0=0 +y_0=0 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				UPSNorth = gcnew ProjectionInfo("+proj=stere +lat_0=90 +lon_0=0 +x_0=2000000 +y_0=2000000 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				UPSSouth = gcnew ProjectionInfo("+proj=stere +lat_0=-90 +lon_0=0 +x_0=2000000 +y_0=2000000 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984AntarcticPolarStereographic = gcnew ProjectionInfo("+ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984AustralianAntarcticLambert = gcnew ProjectionInfo("+proj=lcc +lat_1=-68.5 +lat_2=-74.5 +lat_0=-50 +lon_0=70 +x_0=6000000 +y_0=6000000 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984AustralianAntarcticPolarStereographic = gcnew ProjectionInfo("+ellps=WGS84 +datum=WGS84 +units=m +no_defs ");

			}
		}
	}
}
