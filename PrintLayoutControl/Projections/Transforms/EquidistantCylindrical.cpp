#include "EquidistantCylindrical.h"
#include "../ProjectionInfo.h"
#include "../ProjectionException.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		EquidistantCylindrical::EquidistantCylindrical()
		{
			Proj4Name = "eqc";
			Name = "Equidistant_Cylindrical";

		}

		void EquidistantCylindrical::OnForward(array<double> ^lp, array<double> ^xy)
		{
			xy[X] = _rc * lp[Lambda];
			xy[Y] = lp[Phi] - Phi0;
		}

		void EquidistantCylindrical::OnInverse(array<double> ^xy, array<double> ^lp)
		{
			lp[Lambda] = xy[X] / _rc;
			lp[Phi] = xy[Y] + Phi0;
		}

		void EquidistantCylindrical::OnInit(ProjectionInfo ^projInfo)
		{
			double phi = 0;
			if (projInfo->StandardParallel1.HasValue)
			{
				phi = projInfo->StandardParallel1.Value * Math::PI / 180;
			}
			_rc = Math::Cos(phi);
			if (_rc <= 0)
			{
				throw gcnew ProjectionException(24);
			}
		}
	}
}
