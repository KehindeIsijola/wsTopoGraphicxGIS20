#include "LambertEqualAreaConic.h"
#include "../ProjectionInfo.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		LambertEqualAreaConic::LambertEqualAreaConic()
		{
			Name = "Lambert_Equal_Area_Conic";
			Proj4Name = "leac";
		}

		void LambertEqualAreaConic::OnInit(ProjectionInfo ^projInfo)
		{
			Phi1 = projInfo->GetPhi1();
			Phi2 = (Phi1 < 0) ? - HalfPi : HalfPi;
			Setup();

		}
	}
}
