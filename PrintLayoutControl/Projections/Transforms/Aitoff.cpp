#include "Aitoff.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		Aitoff::Aitoff()
		{
			Proj4Name = "aitoff";
			Name = "Aitoff";
		}

		void Aitoff::OnForward(array<double> ^lp, array<double> ^xy)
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
		}
	}
}
