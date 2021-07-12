using namespace System;

#include "StateSystems.h"
#include "../ProjectionInfo.h"

namespace TopoGraphicxGIS
{
	namespace Projections
	{
		namespace ProjectedCategories
		{

			StateSystems::StateSystems()
			{
				NAD1927AlaskaAlbersFeet = gcnew ProjectionInfo("+proj=aea +lat_1=55 +lat_2=65 +lat_0=50 +lon_0=-154 +x_0=0 +y_0=0 +ellps=clrk66 +datum=NAD27 +to_meter=0.3048006096012192 +no_defs ");
				NAD1927AlaskaAlbersMeters = gcnew ProjectionInfo("+proj=aea +lat_1=55 +lat_2=65 +lat_0=50 +lon_0=-154 +x_0=0 +y_0=0 +ellps=clrk66 +datum=NAD27 +units=m +no_defs ");
				NAD1927CaliforniaTealeAlbers = gcnew ProjectionInfo("+proj=aea +lat_1=34 +lat_2=40.5 +lat_0=0 +lon_0=-120 +x_0=0 +y_0=-4000000 +ellps=clrk66 +datum=NAD27 +units=m +no_defs ");
				NAD1927GeorgiaStatewideAlbers = gcnew ProjectionInfo("+proj=aea +lat_1=29.5 +lat_2=45.5 +lat_0=23 +lon_0=-83.5 +x_0=0 +y_0=0 +ellps=clrk66 +datum=NAD27 +to_meter=0.3048006096012192 +no_defs ");
				NAD1927TexasStatewideMappingSystem = gcnew ProjectionInfo("+proj=lcc +lat_1=27.41666666666667 +lat_2=34.91666666666666 +lat_0=31.16666666666667 +lon_0=-100 +x_0=914400 +y_0=914400 +ellps=clrk66 +datum=NAD27 +to_meter=0.3048 +no_defs ");
				NAD1983CaliforniaTealeAlbers = gcnew ProjectionInfo("+proj=aea +lat_1=34 +lat_2=40.5 +lat_0=0 +lon_0=-120 +x_0=0 +y_0=-4000000 +ellps=GRS80 +datum=NAD83 +units=m +no_defs ");
				NAD1983GeorgiaStatewideLambert = gcnew ProjectionInfo("+proj=lcc +lat_1=31.41666666666667 +lat_2=34.28333333333333 +lat_0=0 +lon_0=-83.5 +x_0=0 +y_0=0 +ellps=GRS80 +datum=NAD83 +to_meter=0.3048006096012192 +no_defs ");
				NAD1983HARNOregonStatewideLambert = gcnew ProjectionInfo("+proj=lcc +lat_1=43 +lat_2=45.5 +lat_0=41.75 +lon_0=-120.5 +x_0=400000 +y_0=0 +ellps=GRS80 +units=m +no_defs ");
				NAD1983HARNOregonStatewideLambertFeetIntl = gcnew ProjectionInfo("+proj=lcc +lat_1=43 +lat_2=45.5 +lat_0=41.75 +lon_0=-120.5 +x_0=399999.9999999999 +y_0=0 +ellps=GRS80 +to_meter=0.3048 +no_defs ");
				NAD1983IdahoTM = gcnew ProjectionInfo("+proj=tmerc +lat_0=42 +lon_0=-114 +k=0.999600 +x_0=2000000 +y_0=3000000 +ellps=GRS80 +datum=NAD83 +units=m +no_defs ");
				NAD1983OregonStatewideLambert = gcnew ProjectionInfo("+proj=lcc +lat_1=43 +lat_2=45.5 +lat_0=41.75 +lon_0=-120.5 +x_0=400000 +y_0=0 +ellps=GRS80 +datum=NAD83 +units=m +no_defs ");
				NAD1983OregonStatewideLambertFeetIntl = gcnew ProjectionInfo("+proj=lcc +lat_1=43 +lat_2=45.5 +lat_0=41.75 +lon_0=-120.5 +x_0=399999.9999999999 +y_0=0 +ellps=GRS80 +datum=NAD83 +to_meter=0.3048 +no_defs ");
				NAD1983TexasCentricMappingSystemAlbers = gcnew ProjectionInfo("+proj=aea +lat_1=27.5 +lat_2=35 +lat_0=18 +lon_0=-100 +x_0=1500000 +y_0=6000000 +ellps=GRS80 +datum=NAD83 +units=m +no_defs ");
				NAD1983TexasCentricMappingSystemLambert = gcnew ProjectionInfo("+proj=lcc +lat_1=27.5 +lat_2=35 +lat_0=18 +lon_0=-100 +x_0=1500000 +y_0=5000000 +ellps=GRS80 +datum=NAD83 +units=m +no_defs ");
				NAD1983TexasStatewideMappingSystem = gcnew ProjectionInfo("+proj=lcc +lat_1=27.41666666666667 +lat_2=34.91666666666666 +lat_0=31.16666666666667 +lon_0=-100 +x_0=1000000 +y_0=1000000 +ellps=GRS80 +datum=NAD83 +units=m +no_defs ");

			}
		}
	}
}
