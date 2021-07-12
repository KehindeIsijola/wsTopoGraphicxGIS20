#include "MillerCylindrical.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		MillerCylindrical::MillerCylindrical()
		{
			Proj4Name = "mill";
			Name = "MillerCylindrical";
		}

		void MillerCylindrical::OnForward(array<double> ^lp, array<double> ^xy)
		{
			xy[X] = lp[Lambda];
			xy[Y] = Math::Log(Math::Tan(FortPi + lp[Phi] * .4)) * 1.25;
		}

		void MillerCylindrical::OnInverse(array<double> ^xy, array<double> ^lp)
		{
			lp[Lambda] = xy[X];
			lp[Phi] = 2.5 * (Math::Atan(Math::Exp(.8 * xy[Y])) - FortPi);
		}
	}
}
