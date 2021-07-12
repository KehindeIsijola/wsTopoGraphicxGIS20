using namespace System;

#include "WorldSpheroid.h"
#include "../ProjectionInfo.h"

namespace TopoGraphicxGIS
{
	namespace Projections
	{
		namespace ProjectedCategories
		{

			WorldSpheroid::WorldSpheroid()
			{
				Aitoffsphere = gcnew ProjectionInfo("+a=6371000 +b=6371000 +units=m +no_defs ");
				Behrmannsphere = gcnew ProjectionInfo("+a=6371000 +b=6371000 +units=m +no_defs ");
				Bonnesphere = gcnew ProjectionInfo("+proj=bonne +lon_0=0 +lat_1=60 +x_0=0 +y_0=0 +a=6371000 +b=6371000 +units=m +no_defs ");
				CrasterParabolicsphere = gcnew ProjectionInfo("+a=6371000 +b=6371000 +units=m +no_defs ");
				CylindricalEqualAreasphere = gcnew ProjectionInfo("+proj=cea +lon_0=0 +lat_ts=0 +x_0=0 +y_0=0 +a=6371000 +b=6371000 +units=m +no_defs ");
				EckertIIIsphere = gcnew ProjectionInfo("+a=6371000 +b=6371000 +units=m +no_defs ");
				EckertIIsphere = gcnew ProjectionInfo("+a=6371000 +b=6371000 +units=m +no_defs ");
				EckertIsphere = gcnew ProjectionInfo("+a=6371000 +b=6371000 +units=m +no_defs ");
				EckertIVsphere = gcnew ProjectionInfo("+proj=eck4 +lon_0=0 +x_0=0 +y_0=0 +a=6371000 +b=6371000 +units=m +no_defs ");
				EckertVIsphere = gcnew ProjectionInfo("+proj=eck6 +lon_0=0 +x_0=0 +y_0=0 +a=6371000 +b=6371000 +units=m +no_defs ");
				EckertVsphere = gcnew ProjectionInfo("+a=6371000 +b=6371000 +units=m +no_defs ");
				EquidistantConicsphere = gcnew ProjectionInfo("+proj=eqdc +lat_0=0 +lon_0=0 +lat_1=60 +lat_2=60 +x_0=0 +y_0=0 +a=6371000 +b=6371000 +units=m +no_defs ");
				EquidistantCylindricalsphere = gcnew ProjectionInfo("+proj=eqc +lat_ts=0 +lon_0=0 +x_0=0 +y_0=0 +a=6371000 +b=6371000 +units=m +no_defs ");
				FlatPolarQuarticsphere = gcnew ProjectionInfo("+a=6371000 +b=6371000 +units=m +no_defs ");
				GallStereographicsphere = gcnew ProjectionInfo("+proj=gall +lon_0=0 +x_0=0 +y_0=0 +a=6371000 +b=6371000 +units=m +no_defs ");
				HammerAitoffsphere = gcnew ProjectionInfo("+a=6371000 +b=6371000 +units=m +no_defs ");
				Loximuthalsphere = gcnew ProjectionInfo("+a=6371000 +b=6371000 +units=m +no_defs ");
				Mercatorsphere = gcnew ProjectionInfo("+proj=merc +lat_ts=0 +lon_0=0 +k=1.000000 +x_0=0 +y_0=0 +a=6371000 +b=6371000 +units=m +no_defs ");
				MillerCylindricalsphere = gcnew ProjectionInfo("+proj=mill +lat_0=0 +lon_0=0 +x_0=0 +y_0=0 +R_A +a=6371000 +b=6371000 +units=m +no_defs ");
				Mollweidesphere = gcnew ProjectionInfo("+proj=moll +lon_0=0 +x_0=0 +y_0=0 +a=6371000 +b=6371000 +units=m +no_defs ");
				PlateCarreesphere = gcnew ProjectionInfo("+a=6371000 +b=6371000 +units=m +no_defs ");
				Polyconicsphere = gcnew ProjectionInfo("+proj=poly +lat_0=0 +lon_0=0 +x_0=0 +y_0=0 +a=6371000 +b=6371000 +units=m +no_defs ");
				QuarticAuthalicsphere = gcnew ProjectionInfo("+a=6371000 +b=6371000 +units=m +no_defs ");
				Robinsonsphere = gcnew ProjectionInfo("+proj=robin +lon_0=0 +x_0=0 +y_0=0 +a=6371000 +b=6371000 +units=m +no_defs ");
				Sinusoidalsphere = gcnew ProjectionInfo("+proj=sinu +lon_0=0 +x_0=0 +y_0=0 +a=6371000 +b=6371000 +units=m +no_defs ");
				Timessphere = gcnew ProjectionInfo("+a=6371000 +b=6371000 +units=m +no_defs ");
				VanderGrintenIsphere = gcnew ProjectionInfo("+proj=vandg +lon_0=0 +x_0=0 +y_0=0 +R_A +a=6371000 +b=6371000 +units=m +no_defs ");
				VerticalPerspectivesphere = gcnew ProjectionInfo("+ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WinkelIIsphere = gcnew ProjectionInfo("+a=6371000 +b=6371000 +units=m +no_defs ");
				WinkelIsphere = gcnew ProjectionInfo("+a=6371000 +b=6371000 +units=m +no_defs ");
				WinkelTripelNGSsphere = gcnew ProjectionInfo("+a=6371000 +b=6371000 +units=m +no_defs ");

			}
		}
	}
}
