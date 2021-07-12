#include "ObliqueCylindricalEqualArea.h"
#include "../ProjectionInfo.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		ObliqueCylindricalEqualArea::ObliqueCylindricalEqualArea()
		{
			Proj4Name = "ocea";
			Name = "Oblique_Cylindrical_Equal_Area";
		}

		void ObliqueCylindricalEqualArea::OnForward(array<double> ^lp, array<double> ^xy)
		{
			xy[Y] = Math::Sin(lp[Lambda]);
			double t = Math::Cos(lp[Lambda]);
			xy[X] = Math::Atan((Math::Tan(lp[Phi]) * _cosphi + _sinphi * xy[Y]) / t);
			if (t < 0)
			{
				xy[X] += Math::PI;
			}
			xy[X] *= _rtk;
			xy[Y] = _rok * (_sinphi * Math::Sin(lp[Phi]) - _cosphi * Math::Cos(lp[Phi]) * xy[Y]);
		}

		void ObliqueCylindricalEqualArea::OnInverse(array<double> ^xy, array<double> ^lp)
		{
			double s;
			xy[Y] /= _rok;
			xy[X] /= _rtk;
			double t = Math::Sqrt(1 - xy[Y] * xy[Y]);
			lp[Phi] = Math::Asin(xy[Y] * _sinphi + t * _cosphi * (s = Math::Sin(xy[X])));
			lp[Lambda] = Math::Atan2(t * _sinphi * s - xy[Y] * _cosphi, t * Math::Cos(xy[X]));
		}

		void ObliqueCylindricalEqualArea::OnInit(ProjectionInfo ^projInfo)
		{
			constexpr double phi_0 = 0.0;

			_rok = A / K0;
			_rtk = A * K0;
			if (projInfo->Parameters->ContainsKey("alpha"))
			{
				double alpha = projInfo->ParamR("alpha");
				double lonz = projInfo->ParamR("lonc");
				_singam = Math::Atan(-Math::Cos(alpha) / (-Math::Sin(phi_0) * Math::Sin(alpha))) + lonz;
				_sinphi = Math::Asin(Math::Cos(phi_0) * Math::Sin(alpha));
			}
			else
			{
				double phi_1 = projInfo->GetPhi1();
				double phi_2 = projInfo->GetPhi2();
				double lam_1 = projInfo->ParamR("lon_1");
				double lam_2 = projInfo->ParamR("lon_2");
				_singam = Math::Atan2(Math::Cos(phi_1) * Math::Sin(phi_2) * Math::Cos(lam_1) - Math::Sin(phi_1) * Math::Cos(phi_2) * Math::Cos(lam_2), Math::Sin(phi_1) * Math::Cos(phi_2) * Math::Sin(lam_2) - Math::Cos(phi_1) * Math::Sin(phi_2) * Math::Sin(lam_1));
				_sinphi = Math::Atan(-Math::Cos(_singam - lam_1) / Math::Tan(phi_1));
			}
			Lam0 = _singam + HalfPi;
			_cosphi = Math::Cos(_sinphi);
			_sinphi = Math::Sin(_sinphi);
			_singam = Math::Sin(_singam);
		}
	}
}
