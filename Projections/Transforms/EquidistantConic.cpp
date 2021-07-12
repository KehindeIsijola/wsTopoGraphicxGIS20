#include "EquidistantConic.h"
#include "Proj.h"
#include "../ProjectionInfo.h"
#include "Factors.h"
#include "AnalyticModes.h"
#include "../ProjectionException.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		EquidistantConic::EquidistantConic()
		{
			Proj4Name = "eqdc";
			Name = "Equidistant_Conic";
		}

		void EquidistantConic::OnForward(array<double> ^lp, array<double> ^xy)
		{
			_rho = _c - (IsElliptical ? Proj::Mlfn(lp[Phi], Math::Sin(lp[Phi]), Math::Cos(lp[Phi]), _en) : lp[Phi]);
			xy[X] = _rho * Math::Sin(lp[Lambda] *= _n);
			xy[Y] = _rho0 - _rho * Math::Cos(lp[Lambda]);
		}

		void EquidistantConic::OnInverse(array<double> ^xy, array<double> ^lp)
		{
			if ((_rho = Proj::Hypot(xy[X], xy[Y] = _rho0 - xy[Y])) != 0.0)
			{
				if (_n < 0)
				{
					_rho = -_rho;
					xy[X] = -xy[X];
					xy[Y] = -xy[Y];
				}
				lp[Phi] = _c - _rho;
				if (IsElliptical)
				{
					lp[Phi] = Proj::InvMlfn(lp[Phi], Es, _en);
				}
				lp[Lambda] = Math::Atan2(xy[X], xy[Y]) / _n;
			}
			else
			{
				lp[Lambda] = 0;
				lp[Phi] = _n > 0 ? HalfPi : - HalfPi;
			}
		}

		void EquidistantConic::OnSpecial(array<double> ^lp, ProjectionInfo ^p, Factors ^fac)
		{
			double sinphi = Math::Sin(lp[Phi]);
			double cosphi = Math::Cos(lp[Phi]);
			fac->code = fac->code | AnalyticModes::IsAnalHK;
			fac->h = 1;
			fac->k = _n * (_c - (IsElliptical ? Proj::Mlfn(lp[Phi], sinphi, cosphi, _en) : lp[Phi])) / Proj::Msfn(sinphi, cosphi, Es);
		}

		void EquidistantConic::OnInit(ProjectionInfo ^projInfo)
		{
			double sinphi;

			if (projInfo->StandardParallel1.HasValue)
			{
				_phi1 = projInfo->StandardParallel1.Value * Math::PI / 180;
			}
			if (projInfo->StandardParallel2.HasValue)
			{
				_phi2 = projInfo->StandardParallel2.Value * Math::PI / 180;
			}

			if (Math::Abs(_phi1 + _phi2) < EPS10)
			{
				throw gcnew ProjectionException(-21);
			}
			_en = Proj::Enfn(Es);
			_n = sinphi = Math::Sin(_phi1);
			double cosphi = Math::Cos(_phi1);
			bool secant = Math::Abs(_phi1 - _phi2) >= EPS10;
			if (IsElliptical)
			{
				double m1 = Proj::Msfn(sinphi, cosphi, Es);
				double ml1 = Proj::Mlfn(_phi1, sinphi, cosphi, _en);
				if (secant)
				{
					/* secant cone */
					sinphi = Math::Sin(_phi2);
					cosphi = Math::Cos(_phi2);
					_n = (m1 - Proj::Msfn(sinphi, cosphi, Es)) / (Proj::Mlfn(_phi2, sinphi, cosphi, _en) - ml1);
				}
				_c = ml1 + m1 / _n;
				_rho0 = _c - Proj::Mlfn(Phi0, Math::Sin(Phi0), Math::Cos(Phi0), _en);
			}
			else
			{
				if (secant)
				{
					_n = (cosphi - Math::Cos(_phi2)) / (_phi2 - _phi1);
				}
				_c = _phi1 + Math::Cos(_phi1) / _n;
				_rho0 = _c - Phi0;
			}
		}
	}
}
