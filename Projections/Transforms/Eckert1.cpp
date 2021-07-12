#include "Eckert1.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		Eckert1::Eckert1()
		{
			Proj4Name = "eck1";
			Name = "Eckert_I";
		}

		void Eckert1::OnForward(array<double> ^lp, array<double> ^xy)
		{
			xy[X] = Fc * lp[Lambda] * (1 - Rp * Math::Abs(lp[Phi]));
			xy[Y] = Fc * lp[Phi];
		}

		void Eckert1::OnInverse(array<double> ^xy, array<double> ^lp)
		{
			lp[Phi] = xy[Y] / Fc;
			lp[Lambda] = xy[X] / (Fc * (1 - Rp * Math::Abs(lp[Phi])));
		}
	}
}
