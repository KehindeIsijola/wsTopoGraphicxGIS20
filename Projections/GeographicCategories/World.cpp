using namespace System;

#include "World.h"
#include "../ProjectionInfo.h"

namespace TopoGraphicxGIS
{
	namespace Projections
	{
		namespace GeographicCategories
		{

			World::World()
			{
				GRS1980 = gcnew ProjectionInfo("+proj=longlat +ellps=WGS84 +datum=GRS80 +no_defs ");
				ITRF1988 = gcnew ProjectionInfo("+proj=longlat +ellps=GRS80 +no_defs ");
				ITRF1989 = gcnew ProjectionInfo("+proj=longlat +ellps=GRS80 +no_defs ");
				ITRF1990 = gcnew ProjectionInfo("+proj=longlat +ellps=GRS80 +no_defs ");
				ITRF1991 = gcnew ProjectionInfo("+proj=longlat +ellps=GRS80 +no_defs ");
				ITRF1992 = gcnew ProjectionInfo("+proj=longlat +ellps=GRS80 +no_defs ");
				ITRF1993 = gcnew ProjectionInfo("+proj=longlat +ellps=GRS80 +no_defs ");
				ITRF1994 = gcnew ProjectionInfo("+proj=longlat +ellps=GRS80 +no_defs ");
				ITRF1996 = gcnew ProjectionInfo("+proj=longlat +ellps=GRS80 +no_defs ");
				ITRF1997 = gcnew ProjectionInfo("+proj=longlat +ellps=GRS80 +no_defs ");
				ITRF2000 = gcnew ProjectionInfo("+proj=longlat +ellps=GRS80 +no_defs ");
				NSWC9Z2 = gcnew ProjectionInfo("+proj=longlat +ellps=WGS66 +no_defs ");
				WGS1966 = gcnew ProjectionInfo("+proj=longlat +ellps=WGS66 +no_defs ");
				WGS1972 = gcnew ProjectionInfo("+proj=longlat +ellps=WGS72 +no_defs ");
				WGS1972TBE = gcnew ProjectionInfo("+proj=longlat +ellps=WGS72 +no_defs ");
				WGS1984 = gcnew ProjectionInfo("+proj=longlat +ellps=WGS84 +datum=WGS84 +no_defs ");


			}
		}
	}
}
