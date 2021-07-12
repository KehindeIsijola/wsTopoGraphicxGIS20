using namespace System;

#include "Nad1983IntlFeet.h"
#include "../ProjectionInfo.h"

namespace TopoGraphicxGIS
{
	namespace Projections
	{
		namespace ProjectedCategories
		{

			Nad1983IntlFeet::Nad1983IntlFeet()
			{
				NAD1983StatePlaneArizonaCentralFIPS0202FeetIntl = gcnew ProjectionInfo("+proj=tmerc +lat_0=31 +lon_0=-111.9166666666667 +k=0.999900 +x_0=213360 +y_0=0 +ellps=GRS80 +datum=NAD83 +to_meter=0.3048 +no_defs ");
				NAD1983StatePlaneArizonaEastFIPS0201FeetIntl = gcnew ProjectionInfo("+proj=tmerc +lat_0=31 +lon_0=-110.1666666666667 +k=0.999900 +x_0=213360 +y_0=0 +ellps=GRS80 +datum=NAD83 +to_meter=0.3048 +no_defs ");
				NAD1983StatePlaneArizonaWestFIPS0203FeetIntl = gcnew ProjectionInfo("+proj=tmerc +lat_0=31 +lon_0=-113.75 +k=0.999933 +x_0=213360 +y_0=0 +ellps=GRS80 +datum=NAD83 +to_meter=0.3048 +no_defs ");
				NAD1983StatePlaneMichiganCentralFIPS2112FeetIntl = gcnew ProjectionInfo("+proj=lcc +lat_1=44.18333333333333 +lat_2=45.7 +lat_0=43.31666666666667 +lon_0=-84.36666666666666 +x_0=6000000 +y_0=0 +ellps=GRS80 +datum=NAD83 +to_meter=0.3048 +no_defs ");
				NAD1983StatePlaneMichiganNorthFIPS2111FeetIntl = gcnew ProjectionInfo("+proj=lcc +lat_1=45.48333333333333 +lat_2=47.08333333333334 +lat_0=44.78333333333333 +lon_0=-87 +x_0=7999999.999999998 +y_0=0 +ellps=GRS80 +datum=NAD83 +to_meter=0.3048 +no_defs ");
				NAD1983StatePlaneMichiganSouthFIPS2113FeetIntl = gcnew ProjectionInfo("+proj=lcc +lat_1=42.1 +lat_2=43.66666666666666 +lat_0=41.5 +lon_0=-84.36666666666666 +x_0=3999999.999999999 +y_0=0 +ellps=GRS80 +datum=NAD83 +to_meter=0.3048 +no_defs ");
				NAD1983StatePlaneMontanaFIPS2500FeetIntl = gcnew ProjectionInfo("+proj=lcc +lat_1=45 +lat_2=49 +lat_0=44.25 +lon_0=-109.5 +x_0=600000 +y_0=0 +ellps=GRS80 +datum=NAD83 +to_meter=0.3048 +no_defs ");
				NAD1983StatePlaneNorthDakotaNorthFIPS3301FeetIntl = gcnew ProjectionInfo("+proj=lcc +lat_1=47.43333333333333 +lat_2=48.73333333333333 +lat_0=47 +lon_0=-100.5 +x_0=600000 +y_0=0 +ellps=GRS80 +datum=NAD83 +to_meter=0.3048 +no_defs ");
				NAD1983StatePlaneNorthDakotaSouthFIPS3302FeetIntl = gcnew ProjectionInfo("+proj=lcc +lat_1=46.18333333333333 +lat_2=47.48333333333333 +lat_0=45.66666666666666 +lon_0=-100.5 +x_0=600000 +y_0=0 +ellps=GRS80 +datum=NAD83 +to_meter=0.3048 +no_defs ");
				NAD1983StatePlaneOregonNorthFIPS3601FeetIntl = gcnew ProjectionInfo("+proj=lcc +lat_1=44.33333333333334 +lat_2=46 +lat_0=43.66666666666666 +lon_0=-120.5 +x_0=2500000 +y_0=0 +ellps=GRS80 +datum=NAD83 +to_meter=0.3048 +no_defs ");
				NAD1983StatePlaneOregonSouthFIPS3602FeetIntl = gcnew ProjectionInfo("+proj=lcc +lat_1=42.33333333333334 +lat_2=44 +lat_0=41.66666666666666 +lon_0=-120.5 +x_0=1500000 +y_0=0 +ellps=GRS80 +datum=NAD83 +to_meter=0.3048 +no_defs ");
				NAD1983StatePlaneSouthCarolinaFIPS3900FeetIntl = gcnew ProjectionInfo("+proj=lcc +lat_1=32.5 +lat_2=34.83333333333334 +lat_0=31.83333333333333 +lon_0=-81 +x_0=609600 +y_0=0 +ellps=GRS80 +datum=NAD83 +to_meter=0.3048 +no_defs ");
				NAD1983StatePlaneUtahCentralFIPS4302FeetIntl = gcnew ProjectionInfo("+proj=lcc +lat_1=39.01666666666667 +lat_2=40.65 +lat_0=38.33333333333334 +lon_0=-111.5 +x_0=499999.9999999998 +y_0=2000000 +ellps=GRS80 +datum=NAD83 +to_meter=0.3048 +no_defs ");
				NAD1983StatePlaneUtahNorthFIPS4301FeetIntl = gcnew ProjectionInfo("+proj=lcc +lat_1=40.71666666666667 +lat_2=41.78333333333333 +lat_0=40.33333333333334 +lon_0=-111.5 +x_0=499999.9999999998 +y_0=999999.9999999999 +ellps=GRS80 +datum=NAD83 +to_meter=0.3048 +no_defs ");
				NAD1983StatePlaneUtahSouthFIPS4303FeetIntl = gcnew ProjectionInfo("+proj=lcc +lat_1=37.21666666666667 +lat_2=38.35 +lat_0=36.66666666666666 +lon_0=-111.5 +x_0=499999.9999999998 +y_0=3000000 +ellps=GRS80 +datum=NAD83 +to_meter=0.3048 +no_defs ");


			}
		}
	}
}
