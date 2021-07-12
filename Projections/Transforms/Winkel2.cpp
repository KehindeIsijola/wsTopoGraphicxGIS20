#include "Winkel2.h"
#include "../ProjectionInfo.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		Winkel2::Winkel2()
		{
			Proj4Name = "wink2";
			Name = "Winkel_II";
		}

		void Winkel2::OnInit(ProjectionInfo ^projInfo)
		{
			_cosphi1 = Math::Cos(projInfo->GetPhi1());
		}

		void Winkel2::OnForward(array<double> ^lp, array<double> ^xy)
		{
			int i;

			xy[Y] = lp[Phi] * TwoDPi;
			double k = Math::PI * Math::Sin(lp[Phi]);
			lp[Phi] *= 1.8;
			for (i = MaxIter; i > 0; --i)
			{
				double v;
				lp[Phi] -= v = (lp[Phi] + Math::Sin(lp[Phi]) - k) / (1 + Math::Cos(lp[Phi]));
				if (Math::Abs(v) < LoopTOL)
				{
					break;
				}
			}
			if (i == 0)
			{
				lp[Phi] = (lp[Phi] < 0) ? -HalfPi : HalfPi;
			}
			else
			{
				lp[Phi] *= 0.5;
			}
			xy[X] = 0.5 * lp[Lambda] * (Math::Cos(lp[Phi]) + _cosphi1);
			xy[Y] = FortPi * (Math::Sin(lp[Phi]) + xy[Y]);
		}
	}
}
