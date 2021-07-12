using namespace System;

#include "PutinsP1.h"
#include "Proj.h"

namespace TopoGraphicxGIS
{
	namespace Projections
	{

		PutinsP1::PutinsP1()
		{
			Proj4Name = "putp1";
			Name = "Putins_P1";
		}

		void PutinsP1::OnForward(array<double> ^lp, array<double> ^xy)
		{
			xy[Y] = Cy * lp[Phi];
			xy[X] = Cx * lp[Lambda] * (Ca + Proj::Asqrt(1 - Cb * lp[Phi] * lp[Phi]));
		}

		void PutinsP1::OnInverse(array<double> ^xy, array<double> ^lp)
		{
			lp[Phi] = xy[Y] / Cy;
			lp[Lambda] = xy[X] / (Cx * (Ca + Proj::Asqrt(1 - Cb * lp[Phi] * lp[Phi])));
		}
	}
}
