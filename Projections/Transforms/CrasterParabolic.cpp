#include "CrasterParabolic.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		CrasterParabolic::CrasterParabolic()
		{
			Proj4Name = "crast";
			Name = "Craster_Parabolic";

		}

		void CrasterParabolic::OnForward(array<double> ^lp, array<double> ^xy)
		{
			lp[Phi] *= Third;
			xy[X] = Xm * lp[Lambda] * (2 * Math::Cos(lp[Phi] + lp[Phi]) - 1);
			xy[Y] = Ym * Math::Sin(lp[Phi]);
		}

		void CrasterParabolic::OnInverse(array<double> ^xy, array<double> ^lp)
		{
			lp[Phi] = 3 * Math::Asin(xy[Y] * Rym);
			lp[Lambda] = xy[X] * Rxm / (2 * Math::Cos((lp[Phi] + lp[Phi]) * Third) - 1);
		}
	}
}
