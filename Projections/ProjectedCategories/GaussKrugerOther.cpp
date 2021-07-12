using namespace System;

#include "GaussKrugerOther.h"
#include "../ProjectionInfo.h"

namespace TopoGraphicxGIS
{
	namespace Projections
	{
		namespace ProjectedCategories
		{

			GaussKrugerOther::GaussKrugerOther()
			{
				Albanian1987GKZone4 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=21 +k=1.000000 +x_0=4500000 +y_0=0 +ellps=krass +units=m +no_defs ");
				ED19503DegreeGKZone10 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=30 +k=1.000000 +x_0=10500000 +y_0=0 +ellps=intl +units=m +no_defs ");
				ED19503DegreeGKZone11 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=33 +k=1.000000 +x_0=11500000 +y_0=0 +ellps=intl +units=m +no_defs ");
				ED19503DegreeGKZone12 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=36 +k=1.000000 +x_0=12500000 +y_0=0 +ellps=intl +units=m +no_defs ");
				ED19503DegreeGKZone13 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=39 +k=1.000000 +x_0=13500000 +y_0=0 +ellps=intl +units=m +no_defs ");
				ED19503DegreeGKZone14 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=42 +k=1.000000 +x_0=14500000 +y_0=0 +ellps=intl +units=m +no_defs ");
				ED19503DegreeGKZone15 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=45 +k=1.000000 +x_0=15500000 +y_0=0 +ellps=intl +units=m +no_defs ");
				ED19503DegreeGKZone9 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=27 +k=1.000000 +x_0=9500000 +y_0=0 +ellps=intl +units=m +no_defs ");
				Hanoi1972GKZone18 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=105 +k=1.000000 +x_0=18500000 +y_0=0 +ellps=krass +units=m +no_defs ");
				Hanoi1972GKZone19 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=111 +k=1.000000 +x_0=19500000 +y_0=0 +ellps=krass +units=m +no_defs ");
				Pulkovo1942Adj19833DegreeGKZone3 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=9 +k=1.000000 +x_0=3500000 +y_0=0 +ellps=krass +units=m +no_defs ");
				Pulkovo1942Adj19833DegreeGKZone4 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=12 +k=1.000000 +x_0=4500000 +y_0=0 +ellps=krass +units=m +no_defs ");
				Pulkovo1942Adj19833DegreeGKZone5 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=15 +k=1.000000 +x_0=5500000 +y_0=0 +ellps=krass +units=m +no_defs ");
				SouthYemenGKZone8 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=45 +k=1.000000 +x_0=8500000 +y_0=0 +ellps=krass +units=m +no_defs ");
				SouthYemenGKZone9 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=51 +k=1.000000 +x_0=9500000 +y_0=0 +ellps=krass +units=m +no_defs ");

			}
		}
	}
}
