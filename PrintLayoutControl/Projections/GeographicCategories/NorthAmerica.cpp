using namespace System;

#include "NorthAmerica.h"
#include "../ProjectionInfo.h"

namespace TopoGraphicxGIS
{
	namespace Projections
	{
		namespace GeographicCategories
		{

			NorthAmerica::NorthAmerica()
			{
				AlaskanIslands = gcnew ProjectionInfo("+proj=longlat +ellps=clrk66 +no_defs ");
				AmericanSamoa1962 = gcnew ProjectionInfo("+proj=longlat +ellps=clrk66 +no_defs ");
				Ammassalik1958 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				ATS1977 = gcnew ProjectionInfo("+proj=longlat +a=6378135 +b=6356750.304921594 +no_defs ");
				Barbados = gcnew ProjectionInfo("+proj=longlat +ellps=clrk80 +no_defs ");
				Bermuda1957 = gcnew ProjectionInfo("+proj=longlat +ellps=clrk66 +no_defs ");
				Bermuda2000 = gcnew ProjectionInfo("+proj=longlat +ellps=WGS84 +no_defs ");
				CapeCanaveral = gcnew ProjectionInfo("+proj=longlat +ellps=clrk66 +no_defs ");
				Guam1963 = gcnew ProjectionInfo("+proj=longlat +ellps=clrk66 +no_defs ");
				Helle1954 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				Jamaica1875 = gcnew ProjectionInfo("+proj=longlat +a=6378249.138 +b=6356514.959419348 +no_defs ");
				Jamaica1969 = gcnew ProjectionInfo("+proj=longlat +ellps=clrk66 +no_defs ");
				NAD1927CGQ77 = gcnew ProjectionInfo("+proj=longlat +ellps=clrk66 +no_defs ");
				NAD1927Definition1976 = gcnew ProjectionInfo("+proj=longlat +ellps=clrk66 +no_defs ");
				NADMichigan = gcnew ProjectionInfo("+proj=longlat +a=6378450.047 +b=6356826.620025999 +no_defs ");
				NorthAmerican1983CSRS98 = gcnew ProjectionInfo("+proj=longlat +ellps=GRS80 +no_defs ");
				NorthAmerican1983HARN = gcnew ProjectionInfo("+proj=longlat +ellps=GRS80 +no_defs ");
				NorthAmericanDatum1927 = gcnew ProjectionInfo("+proj=longlat +ellps=clrk66 +datum=NAD27 +no_defs ");
				NorthAmericanDatum1983 = gcnew ProjectionInfo("+proj=longlat +ellps=GRS80 +datum=NAD83 +no_defs ");
				OldHawaiian = gcnew ProjectionInfo("+proj=longlat +ellps=clrk66 +no_defs ");
				PuertoRico = gcnew ProjectionInfo("+proj=longlat +ellps=clrk66 +no_defs ");
				Qornoq = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				Qornoq1927 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				Scoresbysund1952 = gcnew ProjectionInfo("+proj=longlat +ellps=intl +no_defs ");
				StGeorgeIsland = gcnew ProjectionInfo("+proj=longlat +ellps=clrk66 +no_defs ");
				StLawrenceIsland = gcnew ProjectionInfo("+proj=longlat +ellps=clrk66 +no_defs ");
				StPaulIsland = gcnew ProjectionInfo("+proj=longlat +ellps=clrk66 +no_defs ");


			}
		}
	}
}
