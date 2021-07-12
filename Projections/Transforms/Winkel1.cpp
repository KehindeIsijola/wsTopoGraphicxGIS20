#include "Winkel1.h"
#include "../ProjectionInfo.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		Winkel1::Winkel1()
		{
			Proj4Name = "wink1";
			Name = "Winkel_I";
		}

		void Winkel1::OnInit(ProjectionInfo ^projInfo)
		{
			_cosphi1 = Math::Cos(projInfo->GetPhi1());
		}

		void Winkel1::OnForward(array<double> ^lp, array<double> ^xy)
		{
			xy[X] = .5 * lp[Lambda] * (_cosphi1 + Math::Cos(lp[Phi]));
			xy[Y] = lp[Phi];
		}

		void Winkel1::OnInverse(array<double> ^xy, array<double> ^lp)
		{
			lp[Phi] = xy[Y];
			lp[Lambda] = 2 * xy[X] / (_cosphi1 + Math::Cos(lp[Phi]));
		}
	}
}
