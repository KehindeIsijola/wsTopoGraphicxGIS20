using namespace System;

#include "UtmWgs1972.h"
#include "../ProjectionInfo.h"

namespace TopoGraphicxGIS
{
	namespace Projections
	{
		namespace ProjectedCategories
		{

			UtmWgs1972::UtmWgs1972()
			{
				WGS1972UTMZone10N = gcnew ProjectionInfo("+proj=utm +zone=10 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone10S = gcnew ProjectionInfo("+proj=utm +zone=10 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone11N = gcnew ProjectionInfo("+proj=utm +zone=11 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone11S = gcnew ProjectionInfo("+proj=utm +zone=11 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone12N = gcnew ProjectionInfo("+proj=utm +zone=12 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone12S = gcnew ProjectionInfo("+proj=utm +zone=12 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone13N = gcnew ProjectionInfo("+proj=utm +zone=13 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone13S = gcnew ProjectionInfo("+proj=utm +zone=13 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone14N = gcnew ProjectionInfo("+proj=utm +zone=14 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone14S = gcnew ProjectionInfo("+proj=utm +zone=14 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone15N = gcnew ProjectionInfo("+proj=utm +zone=15 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone15S = gcnew ProjectionInfo("+proj=utm +zone=15 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone16N = gcnew ProjectionInfo("+proj=utm +zone=16 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone16S = gcnew ProjectionInfo("+proj=utm +zone=16 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone17N = gcnew ProjectionInfo("+proj=utm +zone=17 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone17S = gcnew ProjectionInfo("+proj=utm +zone=17 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone18N = gcnew ProjectionInfo("+proj=utm +zone=18 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone18S = gcnew ProjectionInfo("+proj=utm +zone=18 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone19N = gcnew ProjectionInfo("+proj=utm +zone=19 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone19S = gcnew ProjectionInfo("+proj=utm +zone=19 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone1N = gcnew ProjectionInfo("+proj=utm +zone=1 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone1S = gcnew ProjectionInfo("+proj=utm +zone=1 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone20N = gcnew ProjectionInfo("+proj=utm +zone=20 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone20S = gcnew ProjectionInfo("+proj=utm +zone=20 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone21N = gcnew ProjectionInfo("+proj=utm +zone=21 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone21S = gcnew ProjectionInfo("+proj=utm +zone=21 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone22N = gcnew ProjectionInfo("+proj=utm +zone=22 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone22S = gcnew ProjectionInfo("+proj=utm +zone=22 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone23N = gcnew ProjectionInfo("+proj=utm +zone=23 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone23S = gcnew ProjectionInfo("+proj=utm +zone=23 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone24N = gcnew ProjectionInfo("+proj=utm +zone=24 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone24S = gcnew ProjectionInfo("+proj=utm +zone=24 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone25N = gcnew ProjectionInfo("+proj=utm +zone=25 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone25S = gcnew ProjectionInfo("+proj=utm +zone=25 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone26N = gcnew ProjectionInfo("+proj=utm +zone=26 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone26S = gcnew ProjectionInfo("+proj=utm +zone=26 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone27N = gcnew ProjectionInfo("+proj=utm +zone=27 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone27S = gcnew ProjectionInfo("+proj=utm +zone=27 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone28N = gcnew ProjectionInfo("+proj=utm +zone=28 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone28S = gcnew ProjectionInfo("+proj=utm +zone=28 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone29N = gcnew ProjectionInfo("+proj=utm +zone=29 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone29S = gcnew ProjectionInfo("+proj=utm +zone=29 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone2N = gcnew ProjectionInfo("+proj=utm +zone=2 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone2S = gcnew ProjectionInfo("+proj=utm +zone=2 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone30N = gcnew ProjectionInfo("+proj=utm +zone=30 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone30S = gcnew ProjectionInfo("+proj=utm +zone=30 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone31N = gcnew ProjectionInfo("+proj=utm +zone=31 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone31S = gcnew ProjectionInfo("+proj=utm +zone=31 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone32N = gcnew ProjectionInfo("+proj=utm +zone=32 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone32S = gcnew ProjectionInfo("+proj=utm +zone=32 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone33N = gcnew ProjectionInfo("+proj=utm +zone=33 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone33S = gcnew ProjectionInfo("+proj=utm +zone=33 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone34N = gcnew ProjectionInfo("+proj=utm +zone=34 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone34S = gcnew ProjectionInfo("+proj=utm +zone=34 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone35N = gcnew ProjectionInfo("+proj=utm +zone=35 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone35S = gcnew ProjectionInfo("+proj=utm +zone=35 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone36N = gcnew ProjectionInfo("+proj=utm +zone=36 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone36S = gcnew ProjectionInfo("+proj=utm +zone=36 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone37N = gcnew ProjectionInfo("+proj=utm +zone=37 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone37S = gcnew ProjectionInfo("+proj=utm +zone=37 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone38N = gcnew ProjectionInfo("+proj=utm +zone=38 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone38S = gcnew ProjectionInfo("+proj=utm +zone=38 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone39N = gcnew ProjectionInfo("+proj=utm +zone=39 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone39S = gcnew ProjectionInfo("+proj=utm +zone=39 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone3N = gcnew ProjectionInfo("+proj=utm +zone=3 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone3S = gcnew ProjectionInfo("+proj=utm +zone=3 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone40N = gcnew ProjectionInfo("+proj=utm +zone=40 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone40S = gcnew ProjectionInfo("+proj=utm +zone=40 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone41N = gcnew ProjectionInfo("+proj=utm +zone=41 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone41S = gcnew ProjectionInfo("+proj=utm +zone=41 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone42N = gcnew ProjectionInfo("+proj=utm +zone=42 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone42S = gcnew ProjectionInfo("+proj=utm +zone=42 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone43N = gcnew ProjectionInfo("+proj=utm +zone=43 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone43S = gcnew ProjectionInfo("+proj=utm +zone=43 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone44N = gcnew ProjectionInfo("+proj=utm +zone=44 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone44S = gcnew ProjectionInfo("+proj=utm +zone=44 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone45N = gcnew ProjectionInfo("+proj=utm +zone=45 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone45S = gcnew ProjectionInfo("+proj=utm +zone=45 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone46N = gcnew ProjectionInfo("+proj=utm +zone=46 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone46S = gcnew ProjectionInfo("+proj=utm +zone=46 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone47N = gcnew ProjectionInfo("+proj=utm +zone=47 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone47S = gcnew ProjectionInfo("+proj=utm +zone=47 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone48N = gcnew ProjectionInfo("+proj=utm +zone=48 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone48S = gcnew ProjectionInfo("+proj=utm +zone=48 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone49N = gcnew ProjectionInfo("+proj=utm +zone=49 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone49S = gcnew ProjectionInfo("+proj=utm +zone=49 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone4N = gcnew ProjectionInfo("+proj=utm +zone=4 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone4S = gcnew ProjectionInfo("+proj=utm +zone=4 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone50N = gcnew ProjectionInfo("+proj=utm +zone=50 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone50S = gcnew ProjectionInfo("+proj=utm +zone=50 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone51N = gcnew ProjectionInfo("+proj=utm +zone=51 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone51S = gcnew ProjectionInfo("+proj=utm +zone=51 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone52N = gcnew ProjectionInfo("+proj=utm +zone=52 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone52S = gcnew ProjectionInfo("+proj=utm +zone=52 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone53N = gcnew ProjectionInfo("+proj=utm +zone=53 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone53S = gcnew ProjectionInfo("+proj=utm +zone=53 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone54N = gcnew ProjectionInfo("+proj=utm +zone=54 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone54S = gcnew ProjectionInfo("+proj=utm +zone=54 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone55N = gcnew ProjectionInfo("+proj=utm +zone=55 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone55S = gcnew ProjectionInfo("+proj=utm +zone=55 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone56N = gcnew ProjectionInfo("+proj=utm +zone=56 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone56S = gcnew ProjectionInfo("+proj=utm +zone=56 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone57N = gcnew ProjectionInfo("+proj=utm +zone=57 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone57S = gcnew ProjectionInfo("+proj=utm +zone=57 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone58N = gcnew ProjectionInfo("+proj=utm +zone=58 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone58S = gcnew ProjectionInfo("+proj=utm +zone=58 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone59N = gcnew ProjectionInfo("+proj=utm +zone=59 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone59S = gcnew ProjectionInfo("+proj=utm +zone=59 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone5N = gcnew ProjectionInfo("+proj=utm +zone=5 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone5S = gcnew ProjectionInfo("+proj=utm +zone=5 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone60N = gcnew ProjectionInfo("+proj=utm +zone=60 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone60S = gcnew ProjectionInfo("+proj=utm +zone=60 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone6N = gcnew ProjectionInfo("+proj=utm +zone=6 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone6S = gcnew ProjectionInfo("+proj=utm +zone=6 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone7N = gcnew ProjectionInfo("+proj=utm +zone=7 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone7S = gcnew ProjectionInfo("+proj=utm +zone=7 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone8N = gcnew ProjectionInfo("+proj=utm +zone=8 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone8S = gcnew ProjectionInfo("+proj=utm +zone=8 +south +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone9N = gcnew ProjectionInfo("+proj=utm +zone=9 +ellps=WGS72 +units=m +no_defs ");
				WGS1972UTMZone9S = gcnew ProjectionInfo("+proj=utm +zone=9 +south +ellps=WGS72 +units=m +no_defs ");

			}
		}
	}
}
