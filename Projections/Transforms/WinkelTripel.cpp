#include "WinkelTripel.h"
#include "../ProjectionInfo.h"
#include "../ProjectionException.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		WinkelTripel::WinkelTripel()
		{
			Name = "Winkel_Tripel";
			Proj4Name = "wintri";
		}

		void WinkelTripel::OnForward(array<double> ^lp, array<double> ^xy)
		{
			double c, d;

			if ((d = Math::Acos(Math::Cos(lp[Phi]) * Math::Cos(c = 0.5 * lp[Lambda]))) != 0)
			{
				xy[X] = 2 * d * Math::Cos(lp[Phi]) * Math::Sin(c) * (xy[Y] = 1 / Math::Sin(d));
				xy[Y] *= d * Math::Sin(lp[Phi]);
			}
			else
			{
				xy[X] = xy[Y] = 0;
			}

			xy[X] = (xy[X] + lp[Lambda] * _cosphi1) * 0.5;
			xy[Y] = (xy[Y] + lp[Phi]) * 0.5;

		}

		void WinkelTripel::OnInit(ProjectionInfo ^projInfo)
		{
			if (projInfo->StandardParallel1.HasValue)
			{
				_cosphi1 = Math::Cos(projInfo->GetPhi1());
				if (_cosphi1 == 0)
				{
					throw gcnew ProjectionException(22);
				}
			}
			else
			{
				/* 50d28' or acos(2/pi) */
				_cosphi1 = 0.636619772367581343;
			}

		}
	}
}
