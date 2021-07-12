#include "CylindricalEqualArea.h"
#include "Proj.h"
#include "../ProjectionException.h"
#include "../ProjectionInfo.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		CylindricalEqualArea::CylindricalEqualArea()
		{
			Name = "Cylindrical_Equal_Area";
			Proj4Name = "cea";
		}

		void CylindricalEqualArea::EllipticalForward(array<double> ^lp, array<double> ^xy)
		{
			xy[X] = K0 * lp[Lambda];
			xy[Y] = .5 * Proj::Qsfn(Math::Sin(lp[Phi]), E, OneEs) / K0;
		}

		void CylindricalEqualArea::SphericalForward(array<double> ^lp, array<double> ^xy)
		{
			xy[X] = K0 * lp[Lambda];
			xy[Y] = Math::Sin(lp[Phi]) / K0;
		}

		void CylindricalEqualArea::EllipticalInverse(array<double> ^xy, array<double> ^lp)
		{
			lp[Phi] = Proj::AuthLat(Math::Asin(2 * xy[Y] * K0 / _qp), _apa);
			lp[Lambda] = xy[X] / K0;
		}

		void CylindricalEqualArea::SphericalInverse(array<double> ^xy, array<double> ^lp)
		{
			double t;

			if ((t = Math::Abs(xy[Y] *= K0)) - EPS <= 1)
			{
				if (t >= 1)
				{
					lp[Phi] = xy[Y] < 0 ? -HalfPi : HalfPi;
				}
				else
				{
					lp[Phi] = Math::Asin(xy[Y]);
				}
				lp[Lambda] = xy[X] / K0;
			}
			else
			{
				throw gcnew ProjectionException(20);
			}
		}

		void CylindricalEqualArea::OnInit(ProjectionInfo ^projInfo)
		{
			double t = 0;
			if (projInfo->StandardParallel1.HasValue)
			{
				t = projInfo->StandardParallel1.Value * Math::PI / 180;
			}
			t = projInfo->ParamD("lat_ts") * Math::PI / 180;
			if ((K0 = Math::Cos(t)) < 0)
			{
				throw gcnew ProjectionException(-24);
			}
			if (!IsElliptical)
			{
				return;
			}
			t = Math::Sin(t);
			K0 /= Math::Sqrt(1 - Es * t * t);
			E = Math::Sqrt(Es);
			_apa = Proj::Authset(Es);
			_qp = Proj::Qsfn(1, E, OneEs);
		}
	}
}
