using namespace System;

#include "UtmWgs1984.h"
#include "../ProjectionInfo.h"

namespace TopoGraphicxGIS
{
	namespace Projections
	{
		namespace ProjectedCategories
		{

			UtmWgs1984::UtmWgs1984()
			{
				WGS1984ComplexUTMZone20N = gcnew ProjectionInfo("+ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984ComplexUTMZone21N = gcnew ProjectionInfo("+ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984ComplexUTMZone22N = gcnew ProjectionInfo("+ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984ComplexUTMZone23N = gcnew ProjectionInfo("+ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984ComplexUTMZone24N = gcnew ProjectionInfo("+ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984ComplexUTMZone25N = gcnew ProjectionInfo("+ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984ComplexUTMZone26N = gcnew ProjectionInfo("+ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984ComplexUTMZone27N = gcnew ProjectionInfo("+ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984ComplexUTMZone28N = gcnew ProjectionInfo("+ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984ComplexUTMZone29N = gcnew ProjectionInfo("+ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984ComplexUTMZone30N = gcnew ProjectionInfo("+ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone10N = gcnew ProjectionInfo("+proj=utm +zone=10 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone10S = gcnew ProjectionInfo("+proj=utm +zone=10 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone11N = gcnew ProjectionInfo("+proj=utm +zone=11 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone11S = gcnew ProjectionInfo("+proj=utm +zone=11 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone12N = gcnew ProjectionInfo("+proj=utm +zone=12 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone12S = gcnew ProjectionInfo("+proj=utm +zone=12 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone13N = gcnew ProjectionInfo("+proj=utm +zone=13 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone13S = gcnew ProjectionInfo("+proj=utm +zone=13 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone14N = gcnew ProjectionInfo("+proj=utm +zone=14 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone14S = gcnew ProjectionInfo("+proj=utm +zone=14 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone15N = gcnew ProjectionInfo("+proj=utm +zone=15 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone15S = gcnew ProjectionInfo("+proj=utm +zone=15 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone16N = gcnew ProjectionInfo("+proj=utm +zone=16 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone16S = gcnew ProjectionInfo("+proj=utm +zone=16 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone17N = gcnew ProjectionInfo("+proj=utm +zone=17 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone17S = gcnew ProjectionInfo("+proj=utm +zone=17 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone18N = gcnew ProjectionInfo("+proj=utm +zone=18 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone18S = gcnew ProjectionInfo("+proj=utm +zone=18 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone19N = gcnew ProjectionInfo("+proj=utm +zone=19 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone19S = gcnew ProjectionInfo("+proj=utm +zone=19 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone1N = gcnew ProjectionInfo("+proj=utm +zone=1 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone1S = gcnew ProjectionInfo("+proj=utm +zone=1 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone20N = gcnew ProjectionInfo("+proj=utm +zone=20 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone20S = gcnew ProjectionInfo("+proj=utm +zone=20 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone21N = gcnew ProjectionInfo("+proj=utm +zone=21 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone21S = gcnew ProjectionInfo("+proj=utm +zone=21 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone22N = gcnew ProjectionInfo("+proj=utm +zone=22 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone22S = gcnew ProjectionInfo("+proj=utm +zone=22 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone23N = gcnew ProjectionInfo("+proj=utm +zone=23 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone23S = gcnew ProjectionInfo("+proj=utm +zone=23 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone24N = gcnew ProjectionInfo("+proj=utm +zone=24 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone24S = gcnew ProjectionInfo("+proj=utm +zone=24 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone25N = gcnew ProjectionInfo("+proj=utm +zone=25 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone25S = gcnew ProjectionInfo("+proj=utm +zone=25 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone26N = gcnew ProjectionInfo("+proj=utm +zone=26 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone26S = gcnew ProjectionInfo("+proj=utm +zone=26 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone27N = gcnew ProjectionInfo("+proj=utm +zone=27 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone27S = gcnew ProjectionInfo("+proj=utm +zone=27 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone28N = gcnew ProjectionInfo("+proj=utm +zone=28 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone28S = gcnew ProjectionInfo("+proj=utm +zone=28 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone29N = gcnew ProjectionInfo("+proj=utm +zone=29 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone29S = gcnew ProjectionInfo("+proj=utm +zone=29 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone2N = gcnew ProjectionInfo("+proj=utm +zone=2 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone2S = gcnew ProjectionInfo("+proj=utm +zone=2 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone30N = gcnew ProjectionInfo("+proj=utm +zone=30 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone30S = gcnew ProjectionInfo("+proj=utm +zone=30 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone31N = gcnew ProjectionInfo("+proj=utm +zone=31 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone31S = gcnew ProjectionInfo("+proj=utm +zone=31 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone32N = gcnew ProjectionInfo("+proj=utm +zone=32 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone32S = gcnew ProjectionInfo("+proj=utm +zone=32 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone33N = gcnew ProjectionInfo("+proj=utm +zone=33 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone33S = gcnew ProjectionInfo("+proj=utm +zone=33 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone34N = gcnew ProjectionInfo("+proj=utm +zone=34 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone34S = gcnew ProjectionInfo("+proj=utm +zone=34 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone35N = gcnew ProjectionInfo("+proj=utm +zone=35 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone35S = gcnew ProjectionInfo("+proj=utm +zone=35 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone36N = gcnew ProjectionInfo("+proj=utm +zone=36 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone36S = gcnew ProjectionInfo("+proj=utm +zone=36 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone37N = gcnew ProjectionInfo("+proj=utm +zone=37 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone37S = gcnew ProjectionInfo("+proj=utm +zone=37 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone38N = gcnew ProjectionInfo("+proj=utm +zone=38 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone38S = gcnew ProjectionInfo("+proj=utm +zone=38 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone39N = gcnew ProjectionInfo("+proj=utm +zone=39 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone39S = gcnew ProjectionInfo("+proj=utm +zone=39 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone3N = gcnew ProjectionInfo("+proj=utm +zone=3 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone3S = gcnew ProjectionInfo("+proj=utm +zone=3 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone40N = gcnew ProjectionInfo("+proj=utm +zone=40 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone40S = gcnew ProjectionInfo("+proj=utm +zone=40 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone41N = gcnew ProjectionInfo("+proj=utm +zone=41 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone41S = gcnew ProjectionInfo("+proj=utm +zone=41 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone42N = gcnew ProjectionInfo("+proj=utm +zone=42 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone42S = gcnew ProjectionInfo("+proj=utm +zone=42 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone43N = gcnew ProjectionInfo("+proj=utm +zone=43 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone43S = gcnew ProjectionInfo("+proj=utm +zone=43 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone44N = gcnew ProjectionInfo("+proj=utm +zone=44 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone44S = gcnew ProjectionInfo("+proj=utm +zone=44 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone45N = gcnew ProjectionInfo("+proj=utm +zone=45 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone45S = gcnew ProjectionInfo("+proj=utm +zone=45 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone46N = gcnew ProjectionInfo("+proj=utm +zone=46 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone46S = gcnew ProjectionInfo("+proj=utm +zone=46 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone47N = gcnew ProjectionInfo("+proj=utm +zone=47 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone47S = gcnew ProjectionInfo("+proj=utm +zone=47 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone48N = gcnew ProjectionInfo("+proj=utm +zone=48 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone48S = gcnew ProjectionInfo("+proj=utm +zone=48 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone49N = gcnew ProjectionInfo("+proj=utm +zone=49 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone49S = gcnew ProjectionInfo("+proj=utm +zone=49 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone4N = gcnew ProjectionInfo("+proj=utm +zone=4 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone4S = gcnew ProjectionInfo("+proj=utm +zone=4 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone50N = gcnew ProjectionInfo("+proj=utm +zone=50 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone50S = gcnew ProjectionInfo("+proj=utm +zone=50 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone51N = gcnew ProjectionInfo("+proj=utm +zone=51 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone51S = gcnew ProjectionInfo("+proj=utm +zone=51 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone52N = gcnew ProjectionInfo("+proj=utm +zone=52 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone52S = gcnew ProjectionInfo("+proj=utm +zone=52 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone53N = gcnew ProjectionInfo("+proj=utm +zone=53 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone53S = gcnew ProjectionInfo("+proj=utm +zone=53 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone54N = gcnew ProjectionInfo("+proj=utm +zone=54 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone54S = gcnew ProjectionInfo("+proj=utm +zone=54 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone55N = gcnew ProjectionInfo("+proj=utm +zone=55 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone55S = gcnew ProjectionInfo("+proj=utm +zone=55 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone56N = gcnew ProjectionInfo("+proj=utm +zone=56 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone56S = gcnew ProjectionInfo("+proj=utm +zone=56 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone57N = gcnew ProjectionInfo("+proj=utm +zone=57 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone57S = gcnew ProjectionInfo("+proj=utm +zone=57 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone58N = gcnew ProjectionInfo("+proj=utm +zone=58 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone58S = gcnew ProjectionInfo("+proj=utm +zone=58 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone59N = gcnew ProjectionInfo("+proj=utm +zone=59 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone59S = gcnew ProjectionInfo("+proj=utm +zone=59 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone5N = gcnew ProjectionInfo("+proj=utm +zone=5 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone5S = gcnew ProjectionInfo("+proj=utm +zone=5 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone60N = gcnew ProjectionInfo("+proj=utm +zone=60 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone60S = gcnew ProjectionInfo("+proj=utm +zone=60 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone6N = gcnew ProjectionInfo("+proj=utm +zone=6 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone6S = gcnew ProjectionInfo("+proj=utm +zone=6 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone7N = gcnew ProjectionInfo("+proj=utm +zone=7 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone7S = gcnew ProjectionInfo("+proj=utm +zone=7 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone8N = gcnew ProjectionInfo("+proj=utm +zone=8 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone8S = gcnew ProjectionInfo("+proj=utm +zone=8 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone9N = gcnew ProjectionInfo("+proj=utm +zone=9 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WGS1984UTMZone9S = gcnew ProjectionInfo("+proj=utm +zone=9 +south +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");

			}
		}
	}
}
