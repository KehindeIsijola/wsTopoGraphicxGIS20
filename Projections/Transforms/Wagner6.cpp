using namespace System;

#include "Wagner6.h"
#include "Proj.h"

namespace TopoGraphicxGIS
{
	namespace Projections
	{

		Wagner6::Wagner6()
		{
			Proj4Name = "wag6";
			Name = "Wagner_VI";
		}

		void Wagner6::OnForward(array<double> ^lp, array<double> ^xy)
		{
			xy[Y] = Cy * lp[Phi];
			xy[X] = Cx * lp[Lambda] * (Ca + Proj::Asqrt(1 - Cb * lp[Phi] * lp[Phi]));
		}

		void Wagner6::OnInverse(array<double> ^xy, array<double> ^lp)
		{
			lp[Phi] = xy[Y] / Cy;
			lp[Lambda] = xy[X] / (Cx * (Ca + Proj::Asqrt(1 - Cb * lp[Phi] * lp[Phi])));
		}
	}
}
