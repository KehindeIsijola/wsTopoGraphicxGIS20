using namespace System;

#include "NationalGridsAustralia.h"
#include "../ProjectionInfo.h"

namespace TopoGraphicxGIS
{
	namespace Projections
	{
		namespace ProjectedCategories
		{

			NationalGridsAustralia::NationalGridsAustralia()
			{
				AGD1966ACTGridAGCZone = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=149.0092948333333 +k=1.000086 +x_0=200000 +y_0=4510193.4939 +ellps=aust_SA +units=m +no_defs ");
				AGD1966AMGZone48 = gcnew ProjectionInfo("+proj=utm +zone=48 +south +ellps=aust_SA +units=m +no_defs ");
				AGD1966AMGZone49 = gcnew ProjectionInfo("+proj=utm +zone=49 +south +ellps=aust_SA +units=m +no_defs ");
				AGD1966AMGZone50 = gcnew ProjectionInfo("+proj=utm +zone=50 +south +ellps=aust_SA +units=m +no_defs ");
				AGD1966AMGZone51 = gcnew ProjectionInfo("+proj=utm +zone=51 +south +ellps=aust_SA +units=m +no_defs ");
				AGD1966AMGZone52 = gcnew ProjectionInfo("+proj=utm +zone=52 +south +ellps=aust_SA +units=m +no_defs ");
				AGD1966AMGZone53 = gcnew ProjectionInfo("+proj=utm +zone=53 +south +ellps=aust_SA +units=m +no_defs ");
				AGD1966AMGZone54 = gcnew ProjectionInfo("+proj=utm +zone=54 +south +ellps=aust_SA +units=m +no_defs ");
				AGD1966AMGZone55 = gcnew ProjectionInfo("+proj=utm +zone=55 +south +ellps=aust_SA +units=m +no_defs ");
				AGD1966AMGZone56 = gcnew ProjectionInfo("+proj=utm +zone=56 +south +ellps=aust_SA +units=m +no_defs ");
				AGD1966AMGZone57 = gcnew ProjectionInfo("+proj=utm +zone=57 +south +ellps=aust_SA +units=m +no_defs ");
				AGD1966AMGZone58 = gcnew ProjectionInfo("+proj=utm +zone=58 +south +ellps=aust_SA +units=m +no_defs ");
				AGD1966ISG542 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=141 +k=0.999940 +x_0=300000 +y_0=5000000 +ellps=aust_SA +units=m +no_defs ");
				AGD1966ISG543 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=143 +k=0.999940 +x_0=300000 +y_0=5000000 +ellps=aust_SA +units=m +no_defs ");
				AGD1966ISG551 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=145 +k=0.999940 +x_0=300000 +y_0=5000000 +ellps=aust_SA +units=m +no_defs ");
				AGD1966ISG552 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=147 +k=0.999940 +x_0=300000 +y_0=5000000 +ellps=aust_SA +units=m +no_defs ");
				AGD1966ISG553 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=149 +k=0.999940 +x_0=300000 +y_0=5000000 +ellps=aust_SA +units=m +no_defs ");
				AGD1966ISG561 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=151 +k=0.999940 +x_0=300000 +y_0=5000000 +ellps=aust_SA +units=m +no_defs ");
				AGD1966ISG562 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=153 +k=0.999940 +x_0=300000 +y_0=5000000 +ellps=aust_SA +units=m +no_defs ");
				AGD1966ISG563 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=155 +k=0.999940 +x_0=300000 +y_0=5000000 +ellps=aust_SA +units=m +no_defs ");
				AGD1966VICGRID = gcnew ProjectionInfo("+proj=lcc +lat_1=-36 +lat_2=-38 +lat_0=-37 +lon_0=145 +x_0=2500000 +y_0=4500000 +ellps=aust_SA +units=m +no_defs ");
				AGD1984AMGZone48 = gcnew ProjectionInfo("+proj=utm +zone=48 +south +ellps=aust_SA +units=m +no_defs ");
				AGD1984AMGZone49 = gcnew ProjectionInfo("+proj=utm +zone=49 +south +ellps=aust_SA +units=m +no_defs ");
				AGD1984AMGZone50 = gcnew ProjectionInfo("+proj=utm +zone=50 +south +ellps=aust_SA +units=m +no_defs ");
				AGD1984AMGZone51 = gcnew ProjectionInfo("+proj=utm +zone=51 +south +ellps=aust_SA +units=m +no_defs ");
				AGD1984AMGZone52 = gcnew ProjectionInfo("+proj=utm +zone=52 +south +ellps=aust_SA +units=m +no_defs ");
				AGD1984AMGZone53 = gcnew ProjectionInfo("+proj=utm +zone=53 +south +ellps=aust_SA +units=m +no_defs ");
				AGD1984AMGZone54 = gcnew ProjectionInfo("+proj=utm +zone=54 +south +ellps=aust_SA +units=m +no_defs ");
				AGD1984AMGZone55 = gcnew ProjectionInfo("+proj=utm +zone=55 +south +ellps=aust_SA +units=m +no_defs ");
				AGD1984AMGZone56 = gcnew ProjectionInfo("+proj=utm +zone=56 +south +ellps=aust_SA +units=m +no_defs ");
				AGD1984AMGZone57 = gcnew ProjectionInfo("+proj=utm +zone=57 +south +ellps=aust_SA +units=m +no_defs ");
				AGD1984AMGZone58 = gcnew ProjectionInfo("+proj=utm +zone=58 +south +ellps=aust_SA +units=m +no_defs ");
				GDA1994MGAZone48 = gcnew ProjectionInfo("+proj=utm +zone=48 +south +ellps=GRS80 +units=m +no_defs ");
				GDA1994MGAZone49 = gcnew ProjectionInfo("+proj=utm +zone=49 +south +ellps=GRS80 +units=m +no_defs ");
				GDA1994MGAZone50 = gcnew ProjectionInfo("+proj=utm +zone=50 +south +ellps=GRS80 +units=m +no_defs ");
				GDA1994MGAZone51 = gcnew ProjectionInfo("+proj=utm +zone=51 +south +ellps=GRS80 +units=m +no_defs ");
				GDA1994MGAZone52 = gcnew ProjectionInfo("+proj=utm +zone=52 +south +ellps=GRS80 +units=m +no_defs ");
				GDA1994MGAZone53 = gcnew ProjectionInfo("+proj=utm +zone=53 +south +ellps=GRS80 +units=m +no_defs ");
				GDA1994MGAZone54 = gcnew ProjectionInfo("+proj=utm +zone=54 +south +ellps=GRS80 +units=m +no_defs ");
				GDA1994MGAZone55 = gcnew ProjectionInfo("+proj=utm +zone=55 +south +ellps=GRS80 +units=m +no_defs ");
				GDA1994MGAZone56 = gcnew ProjectionInfo("+proj=utm +zone=56 +south +ellps=GRS80 +units=m +no_defs ");
				GDA1994MGAZone57 = gcnew ProjectionInfo("+proj=utm +zone=57 +south +ellps=GRS80 +units=m +no_defs ");
				GDA1994MGAZone58 = gcnew ProjectionInfo("+proj=utm +zone=58 +south +ellps=GRS80 +units=m +no_defs ");
				GDA1994SouthAustraliaLambert = gcnew ProjectionInfo("+proj=lcc +lat_1=-28 +lat_2=-36 +lat_0=-32 +lon_0=135 +x_0=1000000 +y_0=2000000 +ellps=GRS80 +units=m +no_defs ");
				GDA1994VICGRID94 = gcnew ProjectionInfo("+proj=lcc +lat_1=-36 +lat_2=-38 +lat_0=-37 +lon_0=145 +x_0=2500000 +y_0=2500000 +ellps=GRS80 +units=m +no_defs ");

			}
		}
	}
}
