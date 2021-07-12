using namespace System;

#include "Kavraisky7.h"
#include "Proj.h"

namespace TopoGraphicxGIS
{
	namespace Projections
	{

		Kavraisky7::Kavraisky7()
		{
			Proj4Name = "kav7";
			Name = "Kavraisky_VII";
		}

		void Kavraisky7::OnForward(array<double> ^lp, array<double> ^xy)
		{
			xy[Y] = Cy * lp[Phi];
			xy[X] = Cx * lp[Lambda] * (Ca + Proj::Asqrt(1 - Cb * lp[Phi] * lp[Phi]));
		}

		void Kavraisky7::OnInverse(array<double> ^xy, array<double> ^lp)
		{
			lp[Phi] = xy[Y] / Cy;
			lp[Lambda] = xy[X] / (Cx * (Ca + Proj::Asqrt(1 - Cb * lp[Phi] * lp[Phi])));
		}
	}
}
