#include "McBrydeThomasFlatPolarSine.h"
#include "../ProjectionInfo.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		McBrydeThomasFlatPolarSine::McBrydeThomasFlatPolarSine()
		{
			Proj4Name = "mbt_s";
			Name = "McBryde_Thomas_Flat_Polar_Sine";
		}

		void McBrydeThomasFlatPolarSine::OnInit(ProjectionInfo ^projInfo)
		{
			Setup(1.48875, 1.36509, false);
		}
	}
}
