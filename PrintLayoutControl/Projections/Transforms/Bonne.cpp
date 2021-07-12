#include "Bonne.h"
#include "Proj.h"
#include "../ProjectionException.h"
#include "../ProjectionInfo.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		Bonne::Bonne()
		{
			Name = "Bonne";
			Proj4Name = "bonne";
		}

		void Bonne::EllipticalForward(array<double> ^lp, array<double> ^xy)
		{
			double e, c;
			double rh = _am1 + _m1 - Proj::Mlfn(lp[Phi], e = Math::Sin(lp[Phi]), c = Math::Cos(lp[Phi]), _en);
			e = c * lp[Lambda] / (rh * Math::Sqrt(1 - Es * e * e));
			xy[X] = rh * Math::Sin(e);
			xy[Y] = _am1 - rh * Math::Cos(e);
		}

		void Bonne::SphericalForward(array<double> ^lp, array<double> ^xy)
		{
			double rh = _cphi1 + _phi1 - lp[Phi];
			if (Math::Abs(rh) > EPS10)
			{
				double e;
				xy[X] = rh * Math::Sin(e = lp[Lambda] * Math::Cos(lp[Phi]) / rh);
				xy[Y] = _cphi1 - rh * Math::Cos(e);
			}
			else
			{
				xy[X] = xy[Y] = 0;
			}
		}

		void Bonne::SphericalInverse(array<double> ^xy, array<double> ^lp)
		{
			double rh = Proj::Hypot(xy[X], xy[Y] = _cphi1 - xy[Y]);
			lp[Phi] = _cphi1 + _phi1 - rh;
			if (Math::Abs(lp[Phi]) > HalfPi)
			{
				throw gcnew ProjectionException(20);
			}
			if (Math::Abs(Math::Abs(lp[Phi]) - HalfPi) <= EPS10)
			{
				lp[Lambda] = 0;
			}
			else
			{
				lp[Lambda] = rh * Math::Atan2(xy[X], xy[Y]) / Math::Cos(lp[Phi]);
			}
		}

		void Bonne::EllipticalInverse(array<double> ^xy, array<double> ^lp)
		{
			double s;

			double rh = Proj::Hypot(xy[X], xy[Y] = _am1 - xy[Y]);
			lp[Phi] = Proj::InvMlfn(_am1 + _m1 - rh, Es, _en);
			if ((s = Math::Abs(lp[Phi])) < HalfPi)
			{
				s = Math::Sin(lp[Phi]);
				lp[Lambda] = rh * Math::Atan2(xy[X], xy[Y]) * Math::Sqrt(1 - Es * s * s) / Math::Cos(lp[Phi]);
			}
			else if (Math::Abs(s - HalfPi) <= EPS10)
			{
				lp[Lambda] = 0;
			}
			else
			{
				throw gcnew ProjectionException(20);
			}
		}

		void Bonne::OnInit(ProjectionInfo ^projInfo)
		{
			_phi1 = projInfo->GetPhi1();
			if (Math::Abs(_phi1) < EPS10)
			{
				throw gcnew ProjectionException(-23);
			}
			if (Es > 0)
			{
				_en = Proj::Enfn(Es);
				double c;
				_m1 = Proj::Mlfn(_phi1, _am1 = Math::Sin(_phi1), c = Math::Cos(_phi1), _en);
				_am1 = c / (Math::Sqrt(1 - Es * _am1 * _am1) * _am1);
			}
			else
			{
				if (Math::Abs(_phi1) + EPS10 >= HalfPi)
				{
					_cphi1 = 0;
				}
				else
				{
					_cphi1 = 1 / Math::Tan(_phi1);
				}
			}
		}
	}
}
