using namespace System;

#include "StatePlaneOther.h"
#include "../ProjectionInfo.h"

namespace TopoGraphicxGIS
{
	namespace Projections
	{
		namespace ProjectedCategories
		{

			StatePlaneOther::StatePlaneOther()
			{
				AmericanSamoa1962StatePlaneAmericanSamoaFIPS5300 = gcnew ProjectionInfo("+proj=lcc +lat_1=-14.26666666666667 +lat_0=-14.26666666666667 +lon_0=-170 +k_0=1 +x_0=152400.3048006096 +y_0=0 +ellps=clrk66 +to_meter=0.3048006096012192 +no_defs ");
				NAD1983HARNGuamMapGrid = gcnew ProjectionInfo("+proj=tmerc +lat_0=13.5 +lon_0=144.75 +k=1.000000 +x_0=100000 +y_0=200000 +ellps=GRS80 +units=m +no_defs ");
				NAD1983HARNUTMZone2S = gcnew ProjectionInfo("+proj=utm +zone=2 +south +ellps=GRS80 +units=m +no_defs ");
				NADMichiganStatePlaneMichiganCentralFIPS2112 = gcnew ProjectionInfo("+proj=lcc +lat_1=44.18333333333333 +lat_2=45.7 +lat_0=43.31666666666667 +lon_0=-84.33333333333333 +x_0=609601.2192024385 +y_0=0 +a=6378450.047 +b=6356826.620025999 +to_meter=0.3048006096012192 +no_defs ");
				NADMichiganStatePlaneMichiganCentralOldFIPS2102 = gcnew ProjectionInfo("+proj=tmerc +lat_0=41.5 +lon_0=-85.75 +k=0.999909 +x_0=152400.3048006096 +y_0=0 +a=6378450.047 +b=6356826.620025999 +to_meter=0.3048006096012192 +no_defs ");
				NADMichiganStatePlaneMichiganEastOldFIPS2101 = gcnew ProjectionInfo("+proj=tmerc +lat_0=41.5 +lon_0=-83.66666666666667 +k=0.999943 +x_0=152400.3048006096 +y_0=0 +a=6378450.047 +b=6356826.620025999 +to_meter=0.3048006096012192 +no_defs ");
				NADMichiganStatePlaneMichiganNorthFIPS2111 = gcnew ProjectionInfo("+proj=lcc +lat_1=45.48333333333333 +lat_2=47.08333333333334 +lat_0=44.78333333333333 +lon_0=-87 +x_0=609601.2192024385 +y_0=0 +a=6378450.047 +b=6356826.620025999 +to_meter=0.3048006096012192 +no_defs ");
				NADMichiganStatePlaneMichiganSouthFIPS2113 = gcnew ProjectionInfo("+proj=lcc +lat_1=42.1 +lat_2=43.66666666666666 +lat_0=41.5 +lon_0=-84.33333333333333 +x_0=609601.2192024385 +y_0=0 +a=6378450.047 +b=6356826.620025999 +to_meter=0.3048006096012192 +no_defs ");
				NADMichiganStatePlaneMichiganWestOldFIPS2103 = gcnew ProjectionInfo("+proj=tmerc +lat_0=41.5 +lon_0=-88.75 +k=0.999909 +x_0=152400.3048006096 +y_0=0 +a=6378450.047 +b=6356826.620025999 +to_meter=0.3048006096012192 +no_defs ");
				OldHawaiianStatePlaneHawaii1FIPS5101 = gcnew ProjectionInfo("+proj=tmerc +lat_0=18.83333333333333 +lon_0=-155.5 +k=0.999967 +x_0=152400.3048006096 +y_0=0 +ellps=clrk66 +to_meter=0.3048006096012192 +no_defs ");
				OldHawaiianStatePlaneHawaii2FIPS5102 = gcnew ProjectionInfo("+proj=tmerc +lat_0=20.33333333333333 +lon_0=-156.6666666666667 +k=0.999967 +x_0=152400.3048006096 +y_0=0 +ellps=clrk66 +to_meter=0.3048006096012192 +no_defs ");
				OldHawaiianStatePlaneHawaii3FIPS5103 = gcnew ProjectionInfo("+proj=tmerc +lat_0=21.16666666666667 +lon_0=-158 +k=0.999990 +x_0=152400.3048006096 +y_0=0 +ellps=clrk66 +to_meter=0.3048006096012192 +no_defs ");
				OldHawaiianStatePlaneHawaii4FIPS5104 = gcnew ProjectionInfo("+proj=tmerc +lat_0=21.83333333333333 +lon_0=-159.5 +k=0.999990 +x_0=152400.3048006096 +y_0=0 +ellps=clrk66 +to_meter=0.3048006096012192 +no_defs ");
				OldHawaiianStatePlaneHawaii5FIPS5105 = gcnew ProjectionInfo("+proj=tmerc +lat_0=21.66666666666667 +lon_0=-160.1666666666667 +k=1.000000 +x_0=152400.3048006096 +y_0=0 +ellps=clrk66 +to_meter=0.3048006096012192 +no_defs ");
				PuertoRicoStatePlanePuertoRicoFIPS5201 = gcnew ProjectionInfo("+proj=lcc +lat_1=18.03333333333333 +lat_2=18.43333333333333 +lat_0=17.83333333333333 +lon_0=-66.43333333333334 +x_0=152400.3048006096 +y_0=0 +ellps=clrk66 +to_meter=0.3048006096012192 +no_defs ");
				PuertoRicoStatePlaneVirginIslandsStCroixFIPS5202 = gcnew ProjectionInfo("+proj=lcc +lat_1=18.03333333333333 +lat_2=18.43333333333333 +lat_0=17.83333333333333 +lon_0=-66.43333333333334 +x_0=152400.3048006096 +y_0=30480.06096012193 +ellps=clrk66 +to_meter=0.3048006096012192 +no_defs ");

			}
		}
	}
}
