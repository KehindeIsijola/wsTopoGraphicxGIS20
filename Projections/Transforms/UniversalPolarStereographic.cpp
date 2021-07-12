using namespace System;

#include "UniversalPolarStereographic.h"
#include "../ProjectionInfo.h"
#include "../ProjectionException.h"

namespace TopoGraphicxGIS
{
	namespace Projections
	{

		UniversalPolarStereographic::UniversalPolarStereographic()
		{
			Name = "Universal_Polar_Stereographic";
			Proj4Name = "ups";
		}

		void UniversalPolarStereographic::OnInit(ProjectionInfo ^projInfo)
		{
			Phi0 = projInfo->IsSouth ? -HalfPi : HalfPi;
			if (Es == 0)
			{
				throw gcnew ProjectionException(34);
			}
			K0 = .994;
			X0 = 2000000;
			Y0 = 2000000;
			Lam0 = 0;
			Stereographic::OnInit(projInfo);
		}
	}
}
