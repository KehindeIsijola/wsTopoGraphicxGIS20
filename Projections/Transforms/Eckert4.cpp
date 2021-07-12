#include "Eckert4.h"
#include "Proj.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		Eckert4::Eckert4()
		{
			Proj4Name = "eck4";
			Name = "Eckert_IV";
		}

		void Eckert4::OnForward(array<double> ^lp, array<double> ^xy)
		{
			int i;

			double p = CP * Math::Sin(lp[Phi]);
			double V = lp[Phi] * lp[Phi];
			lp[Phi] *= 0.895168 + V * (0.0218849 + V * 0.00826809);
			for (i = Niter; i > 0; --i)
			{
				double c = Math::Cos(lp[Phi]);
				double s = Math::Sin(lp[Phi]);
				lp[Phi] -= V = (lp[Phi] + s * (c + 2) - p) / (1 + c * (c + 2) - s * s);
				if (Math::Abs(V) < EPS)
				{
					break;
				}
			}
			if (i == 0)
			{
				xy[X] = Cx * lp[Lambda];
				xy[Y] = lp[Phi] < 0 ? -Cy : Cy;
			}
			else
			{
				xy[X] = Cx * lp[Lambda] * (1 + Math::Cos(lp[Phi]));
				xy[Y] = Cy * Math::Sin(lp[Phi]);
			}
		}

		void Eckert4::OnInverse(array<double> ^xy, array<double> ^lp)
		{
			double c;
			lp[Phi] = Proj::Aasin(xy[Y] / Cy);
			lp[Lambda] = xy[X] / (Cx * (1 + (c = Math::Cos(lp[Phi]))));
			lp[Phi] = Proj::Aasin((lp[Phi] + Math::Sin(lp[Phi]) * (c + 2)) / CP);
		}
	}
}
