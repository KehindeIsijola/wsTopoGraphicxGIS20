using namespace System;

#include "GeneralSinusoidal.h"
#include "../ProjectionInfo.h"
#include "../ProjectionException.h"

namespace TopoGraphicxGIS
{
	namespace Projections
	{

		GeneralSinusoidal::GeneralSinusoidal()
		{
			Proj4Name = "gn_sinu";
			Name = "General_Sinusoidal";
		}

		void GeneralSinusoidal::OnInit(ProjectionInfo ^projInfo)
		{
			if (projInfo->Parameters->ContainsKey("n") && projInfo->Parameters->ContainsKey("m"))
			{
				N = projInfo->ParamD("n");
				M = projInfo->ParamD("m");
			}
			else
			{
				throw gcnew ProjectionException(99);
			}
		}
	}
}
