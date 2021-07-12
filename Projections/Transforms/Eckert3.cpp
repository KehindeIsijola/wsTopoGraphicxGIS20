#include "Eckert3.h"
#include "Proj.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		Eckert3::Eckert3()
		{
			Proj4Name = "eck3";
			Name = "Eckert_III";
		}

		void Eckert3::OnForward(array<double> ^lp, array<double> ^xy)
		{
			xy[Y] = Cy * lp[Phi];
			xy[X] = Cx * lp[Lambda] * (Ca + Proj::Asqrt(1 - Cb * lp[Phi] * lp[Phi]));
		}

		void Eckert3::OnInverse(array<double> ^xy, array<double> ^lp)
		{
			lp[Phi] = xy[Y] / Cy;
			lp[Lambda] = xy[X] / (Cx * (Ca + Proj::Asqrt(1 - Cb * lp[Phi] * lp[Phi])));
		}
	}
}
