#include "Eckert2.h"
#include "../ProjectionException.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		Eckert2::Eckert2()
		{
			Proj4Name = "eck2";
			Name = "Eckert_II";
		}

		void Eckert2::OnForward(array<double> ^lp, array<double> ^xy)
		{
			xy[X] = FXC * lp[Lambda] * (xy[Y] = Math::Sqrt(4 - 3 * Math::Sin(Math::Abs(lp[Phi]))));
			xy[Y] = FYC * (2 - xy[Y]);
			if (lp[Phi] < 0)
			{
				xy[Y] = -xy[Y];
			}
		}

		void Eckert2::OnInverse(array<double> ^xy, array<double> ^lp)
		{
			lp[Lambda] = xy[X] / (FXC * (lp[Phi] = 2 - Math::Abs(xy[Y]) / FYC));
			lp[Phi] = (4 - lp[Phi] * lp[Phi]) * C13;
			if (Math::Abs(lp[Phi]) >= 1)
			{
				if (Math::Abs(lp[Phi]) > ONEEPS)
				{
					throw gcnew ProjectionException(20);
				}
				lp[Phi] = lp[Phi] < 0 ? -HalfPi : HalfPi;
			}
			else
			{
				lp[Phi] = Math::Asin(lp[Phi]);
			}
			if (xy[Y] < 0)
			{
				lp[Phi] = -lp[Phi];
			}
		}
	}
}
