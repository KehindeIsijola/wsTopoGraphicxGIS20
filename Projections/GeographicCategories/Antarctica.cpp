using namespace System;

#include "Antarctica.h"
#include "../ProjectionInfo.h"

namespace TopoGraphicxGIS
{
	namespace Projections
	{
		namespace GeographicCategories
		{

			Antarctica::Antarctica()
			{
				AustralianAntarctic1998 = gcnew ProjectionInfo("+proj=longlat +ellps=GRS80 +no_defs ");
				CampAreaAstro = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				DeceptionIsland = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				Petrels1972 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				PointeGeologiePerroud1950 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");


			}
		}
	}
}
