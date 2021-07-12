#include "HammerAitoff.h"
#include "../ProjectionInfo.h"
#include "../ProjectionException.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		HammerAitoff::HammerAitoff()
		{
			Proj4Name = "hammer";
			Name = "Hammer_Aitoff";

		}

		void HammerAitoff::OnForward(array<double> ^lp, array<double> ^xy)
		{
			double cosphi;
			double d = Math::Sqrt(2 / (1 + (cosphi = Math::Cos(lp[Phi])) * Math::Cos(lp[Lambda] *= _w)));
			xy[X] = _m * d * cosphi * Math::Sin(lp[Lambda]);
			xy[Y] = _rm * d * Math::Sin(lp[Phi]);
		}

		void HammerAitoff::OnInit(ProjectionInfo ^projInfo)
		{
			if (projInfo->Parameters->ContainsKey("W"))
			{
				_w = projInfo->ParamD("W");
				if (_w <= 0)
				{
					throw gcnew ProjectionException(27);
				}
			}
			else
			{
				_w = .5;
			}
			if (projInfo->Parameters->ContainsKey("M"))
			{
				_m = projInfo->ParamD("M");
				if (_m <= 0)
				{
					throw gcnew ProjectionException(27);
				}
			}
			else
			{
				_m = 1;
			}
			_rm = 1 / _m;
			_m /= _w;


		}
	}
}
