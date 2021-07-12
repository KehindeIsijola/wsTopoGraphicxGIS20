using namespace System;

#include "World.h"
#include "../ProjectionInfo.h"

namespace TopoGraphicxGIS
{
	namespace Projections
	{
		namespace ProjectedCategories
		{

			World::World()
			{
				Aitoffworld = gcnew ProjectionInfo("+ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				Behrmannworld = gcnew ProjectionInfo("+ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				Bonneworld = gcnew ProjectionInfo("+proj=bonne +lon_0=0 +lat_1=60 +x_0=0 +y_0=0 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				CrasterParabolicworld = gcnew ProjectionInfo("+ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				Cubeworld = gcnew ProjectionInfo("+ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				CylindricalEqualAreaworld = gcnew ProjectionInfo("+proj=cea +lon_0=0 +lat_ts=0 +x_0=0 +y_0=0 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				EckertIIIworld = gcnew ProjectionInfo("+ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				EckertIIworld = gcnew ProjectionInfo("+ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				EckertIVworld = gcnew ProjectionInfo("+proj=eck4 +lon_0=0 +x_0=0 +y_0=0 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				EckertIworld = gcnew ProjectionInfo("+ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				EckertVIworld = gcnew ProjectionInfo("+proj=eck6 +lon_0=0 +x_0=0 +y_0=0 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				EckertVworld = gcnew ProjectionInfo("+ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				EquidistantConicworld = gcnew ProjectionInfo("+proj=eqdc +lat_0=0 +lon_0=0 +lat_1=60 +lat_2=60 +x_0=0 +y_0=0 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				EquidistantCylindricalworld = gcnew ProjectionInfo("+proj=eqc +lat_ts=0 +lon_0=0 +x_0=0 +y_0=0 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				FlatPolarQuarticworld = gcnew ProjectionInfo("+ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				Fullerworld = gcnew ProjectionInfo("+ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				GallStereographicworld = gcnew ProjectionInfo("+proj=gall +lon_0=0 +x_0=0 +y_0=0 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				HammerAitoffworld = gcnew ProjectionInfo("+ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				Loximuthalworld = gcnew ProjectionInfo("+ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				Mercatorworld = gcnew ProjectionInfo("+proj=merc +lat_ts=0 +lon_0=0 +k=1.000000 +x_0=0 +y_0=0 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				MillerCylindricalworld = gcnew ProjectionInfo("+proj=mill +lat_0=0 +lon_0=0 +x_0=0 +y_0=0 +R_A +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				Mollweideworld = gcnew ProjectionInfo("+proj=moll +lon_0=0 +x_0=0 +y_0=0 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				PlateCarreeworld = gcnew ProjectionInfo("+ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				Polyconicworld = gcnew ProjectionInfo("+proj=poly +lat_0=0 +lon_0=0 +x_0=0 +y_0=0 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				QuarticAuthalicworld = gcnew ProjectionInfo("+ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				Robinsonworld = gcnew ProjectionInfo("+proj=robin +lon_0=0 +x_0=0 +y_0=0 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				Sinusoidalworld = gcnew ProjectionInfo("+proj=sinu +lon_0=0 +x_0=0 +y_0=0 +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				TheWorldfromSpace = gcnew ProjectionInfo("+proj=ortho +lat_0=42.5333333333 +lon_0=-72.5333333334 +x_0=0 +y_0=0 +a=6370997 +b=6370997 +units=m +no_defs ");
				Timesworld = gcnew ProjectionInfo("+ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				VanderGrintenIworld = gcnew ProjectionInfo("+proj=vandg +lon_0=0 +x_0=0 +y_0=0 +R_A +ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				VerticalPerspectiveworld = gcnew ProjectionInfo("+ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WinkelIIworld = gcnew ProjectionInfo("+ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WinkelIworld = gcnew ProjectionInfo("+ellps=WGS84 +datum=WGS84 +units=m +no_defs ");
				WinkelTripelNGSworld = gcnew ProjectionInfo("+ellps=WGS84 +datum=WGS84 +units=m +no_defs ");

			}
		}
	}
}
