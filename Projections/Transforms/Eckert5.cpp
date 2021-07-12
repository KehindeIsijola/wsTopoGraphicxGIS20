#include "Eckert5.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		Eckert5::Eckert5()
		{
			Proj4Name = "eck5";
			Name = "Eckert_V";
		}

		void Eckert5::OnForward(array<double> ^lp, array<double> ^xy)
		{
			xy[X] = Xf * (1 + Math::Cos(lp[Phi])) * lp[Lambda];
			xy[Y] = Yf * lp[Phi];
		}

		void Eckert5::OnInverse(array<double> ^xy, array<double> ^lp)
		{
			lp[Lambda] = Rxf * xy[X] / (1 + Math::Cos(lp[Phi] = Ryf * xy[Y]));
		}
	}
}
