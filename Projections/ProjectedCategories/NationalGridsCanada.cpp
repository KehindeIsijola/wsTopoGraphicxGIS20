using namespace System;

#include "NationalGridsCanada.h"
#include "../ProjectionInfo.h"

namespace TopoGraphicxGIS
{
	namespace Projections
	{
		namespace ProjectedCategories
		{

			NationalGridsCanada::NationalGridsCanada()
			{
				ATS1977MTM4NovaScotia = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-61.5 +k=0.999900 +x_0=4500000 +y_0=0 +a=6378135 +b=6356750.304921594 +units=m +no_defs ");
				ATS1977MTM5NovaScotia = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-64.5 +k=0.999900 +x_0=5500000 +y_0=0 +a=6378135 +b=6356750.304921594 +units=m +no_defs ");
				ATS1977NewBrunswickStereographic = gcnew ProjectionInfo("+a=6378135 +b=6356750.304921594 +units=m +no_defs ");
				NAD192710TMAEPForest = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-115 +k=0.999200 +x_0=500000 +y_0=0 +ellps=clrk66 +datum=NAD27 +units=m +no_defs ");
				NAD192710TMAEPResource = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-115 +k=0.999200 +x_0=0 +y_0=0 +ellps=clrk66 +datum=NAD27 +units=m +no_defs ");
				NAD19273TM111 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-111 +k=0.999900 +x_0=0 +y_0=0 +ellps=clrk66 +datum=NAD27 +units=m +no_defs ");
				NAD19273TM114 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-114 +k=0.999900 +x_0=0 +y_0=0 +ellps=clrk66 +datum=NAD27 +units=m +no_defs ");
				NAD19273TM117 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-117 +k=0.999900 +x_0=0 +y_0=0 +ellps=clrk66 +datum=NAD27 +units=m +no_defs ");
				NAD19273TM120 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-120 +k=0.999900 +x_0=0 +y_0=0 +ellps=clrk66 +datum=NAD27 +units=m +no_defs ");
				NAD1927CGQ77MTM10SCoPQ = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-79.5 +k=0.999900 +x_0=304800 +y_0=0 +ellps=clrk66 +units=m +no_defs ");
				NAD1927CGQ77MTM2SCoPQ = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-55.5 +k=0.999900 +x_0=304800 +y_0=0 +ellps=clrk66 +units=m +no_defs ");
				NAD1927CGQ77MTM3SCoPQ = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-58.5 +k=0.999900 +x_0=304800 +y_0=0 +ellps=clrk66 +units=m +no_defs ");
				NAD1927CGQ77MTM4SCoPQ = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-61.5 +k=0.999900 +x_0=304800 +y_0=0 +ellps=clrk66 +units=m +no_defs ");
				NAD1927CGQ77MTM5SCoPQ = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-64.5 +k=0.999900 +x_0=304800 +y_0=0 +ellps=clrk66 +units=m +no_defs ");
				NAD1927CGQ77MTM6SCoPQ = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-67.5 +k=0.999900 +x_0=304800 +y_0=0 +ellps=clrk66 +units=m +no_defs ");
				NAD1927CGQ77MTM7SCoPQ = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-70.5 +k=0.999900 +x_0=304800 +y_0=0 +ellps=clrk66 +units=m +no_defs ");
				NAD1927CGQ77MTM8SCoPQ = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-73.5 +k=0.999900 +x_0=304800 +y_0=0 +ellps=clrk66 +units=m +no_defs ");
				NAD1927CGQ77MTM9SCoPQ = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-76.5 +k=0.999900 +x_0=304800 +y_0=0 +ellps=clrk66 +units=m +no_defs ");
				NAD1927CGQ77QuebecLambert = gcnew ProjectionInfo("+proj=lcc +lat_1=46 +lat_2=60 +lat_0=44 +lon_0=-68.5 +x_0=0 +y_0=0 +ellps=clrk66 +units=m +no_defs ");
				NAD1927CGQ77UTMZone17N = gcnew ProjectionInfo("+proj=utm +zone=17 +ellps=clrk66 +units=m +no_defs ");
				NAD1927CGQ77UTMZone18N = gcnew ProjectionInfo("+proj=utm +zone=18 +ellps=clrk66 +units=m +no_defs ");
				NAD1927CGQ77UTMZone19N = gcnew ProjectionInfo("+proj=utm +zone=19 +ellps=clrk66 +units=m +no_defs ");
				NAD1927CGQ77UTMZone20N = gcnew ProjectionInfo("+proj=utm +zone=20 +ellps=clrk66 +units=m +no_defs ");
				NAD1927CGQ77UTMZone21N = gcnew ProjectionInfo("+proj=utm +zone=21 +ellps=clrk66 +units=m +no_defs ");
				NAD1927DEF1976MTM10 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-79.5 +k=0.999900 +x_0=304800 +y_0=0 +ellps=clrk66 +units=m +no_defs ");
				NAD1927DEF1976MTM11 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-82.5 +k=0.999900 +x_0=304800 +y_0=0 +ellps=clrk66 +units=m +no_defs ");
				NAD1927DEF1976MTM12 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-81 +k=0.999900 +x_0=304800 +y_0=0 +ellps=clrk66 +units=m +no_defs ");
				NAD1927DEF1976MTM13 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-84 +k=0.999900 +x_0=304800 +y_0=0 +ellps=clrk66 +units=m +no_defs ");
				NAD1927DEF1976MTM14 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-87 +k=0.999900 +x_0=304800 +y_0=0 +ellps=clrk66 +units=m +no_defs ");
				NAD1927DEF1976MTM15 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-90 +k=0.999900 +x_0=304800 +y_0=0 +ellps=clrk66 +units=m +no_defs ");
				NAD1927DEF1976MTM16 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-93 +k=0.999900 +x_0=304800 +y_0=0 +ellps=clrk66 +units=m +no_defs ");
				NAD1927DEF1976MTM17 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-96 +k=0.999900 +x_0=304800 +y_0=0 +ellps=clrk66 +units=m +no_defs ");
				NAD1927DEF1976MTM8 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-73.5 +k=0.999900 +x_0=304800 +y_0=0 +ellps=clrk66 +units=m +no_defs ");
				NAD1927DEF1976MTM9 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-76.5 +k=0.999900 +x_0=304800 +y_0=0 +ellps=clrk66 +units=m +no_defs ");
				NAD1927DEF1976UTMZone15N = gcnew ProjectionInfo("+proj=utm +zone=15 +ellps=clrk66 +units=m +no_defs ");
				NAD1927DEF1976UTMZone16N = gcnew ProjectionInfo("+proj=utm +zone=16 +ellps=clrk66 +units=m +no_defs ");
				NAD1927DEF1976UTMZone17N = gcnew ProjectionInfo("+proj=utm +zone=17 +ellps=clrk66 +units=m +no_defs ");
				NAD1927DEF1976UTMZone18N = gcnew ProjectionInfo("+proj=utm +zone=18 +ellps=clrk66 +units=m +no_defs ");
				NAD1927MTM1 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-53 +k=0.999900 +x_0=304800 +y_0=0 +ellps=clrk66 +datum=NAD27 +units=m +no_defs ");
				NAD1927MTM2 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-56 +k=0.999900 +x_0=304800 +y_0=0 +ellps=clrk66 +datum=NAD27 +units=m +no_defs ");
				NAD1927MTM3 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-58.5 +k=0.999900 +x_0=304800 +y_0=0 +ellps=clrk66 +datum=NAD27 +units=m +no_defs ");
				NAD1927MTM4 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-61.5 +k=0.999900 +x_0=304800 +y_0=0 +ellps=clrk66 +datum=NAD27 +units=m +no_defs ");
				NAD1927MTM5 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-64.5 +k=0.999900 +x_0=304800 +y_0=0 +ellps=clrk66 +datum=NAD27 +units=m +no_defs ");
				NAD1927MTM6 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-67.5 +k=0.999900 +x_0=304800 +y_0=0 +ellps=clrk66 +datum=NAD27 +units=m +no_defs ");
				NAD1927QuebecLambert = gcnew ProjectionInfo("+proj=lcc +lat_1=46 +lat_2=60 +lat_0=44 +lon_0=-68.5 +x_0=0 +y_0=0 +ellps=clrk66 +datum=NAD27 +units=m +no_defs ");
				NAD198310TMAEPForest = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-115 +k=0.999200 +x_0=500000 +y_0=0 +ellps=GRS80 +datum=NAD83 +units=m +no_defs ");
				NAD198310TMAEPResource = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-115 +k=0.999200 +x_0=0 +y_0=0 +ellps=GRS80 +datum=NAD83 +units=m +no_defs ");
				NAD19833TM111 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-111 +k=0.999900 +x_0=0 +y_0=0 +ellps=GRS80 +datum=NAD83 +units=m +no_defs ");
				NAD19833TM114 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-114 +k=0.999900 +x_0=0 +y_0=0 +ellps=GRS80 +datum=NAD83 +units=m +no_defs ");
				NAD19833TM117 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-117 +k=0.999900 +x_0=0 +y_0=0 +ellps=GRS80 +datum=NAD83 +units=m +no_defs ");
				NAD19833TM120 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-120 +k=0.999900 +x_0=0 +y_0=0 +ellps=GRS80 +datum=NAD83 +units=m +no_defs ");
				NAD1983BCEnvironmentAlbers = gcnew ProjectionInfo("+proj=aea +lat_1=50 +lat_2=58.5 +lat_0=45 +lon_0=-126 +x_0=1000000 +y_0=0 +ellps=GRS80 +datum=NAD83 +units=m +no_defs ");
				NAD1983CSRS98MTM10 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-79.5 +k=0.999900 +x_0=304800 +y_0=0 +ellps=GRS80 +units=m +no_defs ");
				NAD1983CSRS98MTM2SCoPQ = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-55.5 +k=0.999900 +x_0=304800 +y_0=0 +ellps=GRS80 +units=m +no_defs ");
				NAD1983CSRS98MTM3 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-58.5 +k=0.999900 +x_0=304800 +y_0=0 +ellps=GRS80 +units=m +no_defs ");
				NAD1983CSRS98MTM4 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-61.5 +k=0.999900 +x_0=304800 +y_0=0 +ellps=GRS80 +units=m +no_defs ");
				NAD1983CSRS98MTM5 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-64.5 +k=0.999900 +x_0=304800 +y_0=0 +ellps=GRS80 +units=m +no_defs ");
				NAD1983CSRS98MTM6 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-67.5 +k=0.999900 +x_0=304800 +y_0=0 +ellps=GRS80 +units=m +no_defs ");
				NAD1983CSRS98MTM7 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-70.5 +k=0.999900 +x_0=304800 +y_0=0 +ellps=GRS80 +units=m +no_defs ");
				NAD1983CSRS98MTM8 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-73.5 +k=0.999900 +x_0=304800 +y_0=0 +ellps=GRS80 +units=m +no_defs ");
				NAD1983CSRS98MTM9 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-76.5 +k=0.999900 +x_0=304800 +y_0=0 +ellps=GRS80 +units=m +no_defs ");
				NAD1983CSRS98NewBrunswickStereographic = gcnew ProjectionInfo("+ellps=GRS80 +units=m +no_defs ");
				NAD1983CSRS98PrinceEdwardIsland = gcnew ProjectionInfo("+ellps=GRS80 +units=m +no_defs ");
				NAD1983CSRS98UTMZone11N = gcnew ProjectionInfo("+proj=utm +zone=11 +ellps=GRS80 +units=m +no_defs ");
				NAD1983CSRS98UTMZone12N = gcnew ProjectionInfo("+proj=utm +zone=12 +ellps=GRS80 +units=m +no_defs ");
				NAD1983CSRS98UTMZone13N = gcnew ProjectionInfo("+proj=utm +zone=13 +ellps=GRS80 +units=m +no_defs ");
				NAD1983CSRS98UTMZone17N = gcnew ProjectionInfo("+proj=utm +zone=17 +ellps=GRS80 +units=m +no_defs ");
				NAD1983CSRS98UTMZone18N = gcnew ProjectionInfo("+proj=utm +zone=18 +ellps=GRS80 +units=m +no_defs ");
				NAD1983CSRS98UTMZone19N = gcnew ProjectionInfo("+proj=utm +zone=19 +ellps=GRS80 +units=m +no_defs ");
				NAD1983CSRS98UTMZone20N = gcnew ProjectionInfo("+proj=utm +zone=20 +ellps=GRS80 +units=m +no_defs ");
				NAD1983CSRS98UTMZone21N = gcnew ProjectionInfo("+proj=utm +zone=21 +ellps=GRS80 +units=m +no_defs ");
				NAD1983MTM1 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-53 +k=0.999900 +x_0=304800 +y_0=0 +ellps=GRS80 +datum=NAD83 +units=m +no_defs ");
				NAD1983MTM10 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-79.5 +k=0.999900 +x_0=304800 +y_0=0 +ellps=GRS80 +datum=NAD83 +units=m +no_defs ");
				NAD1983MTM11 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-82.5 +k=0.999900 +x_0=304800 +y_0=0 +ellps=GRS80 +datum=NAD83 +units=m +no_defs ");
				NAD1983MTM12 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-81 +k=0.999900 +x_0=304800 +y_0=0 +ellps=GRS80 +datum=NAD83 +units=m +no_defs ");
				NAD1983MTM13 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-84 +k=0.999900 +x_0=304800 +y_0=0 +ellps=GRS80 +datum=NAD83 +units=m +no_defs ");
				NAD1983MTM14 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-87 +k=0.999900 +x_0=304800 +y_0=0 +ellps=GRS80 +datum=NAD83 +units=m +no_defs ");
				NAD1983MTM15 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-90 +k=0.999900 +x_0=304800 +y_0=0 +ellps=GRS80 +datum=NAD83 +units=m +no_defs ");
				NAD1983MTM16 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-93 +k=0.999900 +x_0=304800 +y_0=0 +ellps=GRS80 +datum=NAD83 +units=m +no_defs ");
				NAD1983MTM17 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-96 +k=0.999900 +x_0=304800 +y_0=0 +ellps=GRS80 +datum=NAD83 +units=m +no_defs ");
				NAD1983MTM2 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-56 +k=0.999900 +x_0=304800 +y_0=0 +ellps=GRS80 +datum=NAD83 +units=m +no_defs ");
				NAD1983MTM2SCoPQ = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-55.5 +k=0.999900 +x_0=304800 +y_0=0 +ellps=GRS80 +datum=NAD83 +units=m +no_defs ");
				NAD1983MTM3 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-58.5 +k=0.999900 +x_0=304800 +y_0=0 +ellps=GRS80 +datum=NAD83 +units=m +no_defs ");
				NAD1983MTM4 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-61.5 +k=0.999900 +x_0=304800 +y_0=0 +ellps=GRS80 +datum=NAD83 +units=m +no_defs ");
				NAD1983MTM5 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-64.5 +k=0.999900 +x_0=304800 +y_0=0 +ellps=GRS80 +datum=NAD83 +units=m +no_defs ");
				NAD1983MTM6 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-67.5 +k=0.999900 +x_0=304800 +y_0=0 +ellps=GRS80 +datum=NAD83 +units=m +no_defs ");
				NAD1983MTM7 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-70.5 +k=0.999900 +x_0=304800 +y_0=0 +ellps=GRS80 +datum=NAD83 +units=m +no_defs ");
				NAD1983MTM8 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-73.5 +k=0.999900 +x_0=304800 +y_0=0 +ellps=GRS80 +datum=NAD83 +units=m +no_defs ");
				NAD1983MTM9 = gcnew ProjectionInfo("+proj=tmerc +lat_0=0 +lon_0=-76.5 +k=0.999900 +x_0=304800 +y_0=0 +ellps=GRS80 +datum=NAD83 +units=m +no_defs ");
				NAD1983QuebecLambert = gcnew ProjectionInfo("+proj=lcc +lat_1=46 +lat_2=60 +lat_0=44 +lon_0=-68.5 +x_0=0 +y_0=0 +ellps=GRS80 +datum=NAD83 +units=m +no_defs ");
				PrinceEdwardIslandStereographic = gcnew ProjectionInfo("+a=6378135 +b=6356750.304921594 +units=m +no_defs ");


			}
		}
	}
}
