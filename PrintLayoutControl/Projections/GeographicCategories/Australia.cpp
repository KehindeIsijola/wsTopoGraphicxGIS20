using namespace System;

#include "Australia.h"
#include "../ProjectionInfo.h"

namespace TopoGraphicxGIS
{
	namespace Projections
	{
		namespace GeographicCategories
		{

			Australia::Australia()
			{
				AustralianGeodeticDatum1966 = gcnew ProjectionInfo("+proj=longlat +ellps=aust_SA +no_defs ");
				AustralianGeodeticDatum1984 = gcnew ProjectionInfo("+proj=longlat +ellps=aust_SA +no_defs ");
				ChathamIslands1979 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				GeocentricDatumofAustralia1994 = gcnew ProjectionInfo("+proj=longlat +ellps=GRS80 +no_defs ");
				NewZealandGeodeticDatum1949 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				NZGD2000 = gcnew ProjectionInfo("+proj=longlat +ellps=GRS80 +no_defs ");

			}
		}
	}
}
