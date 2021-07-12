#include "LambertConformalConic.h"
#include "../ProjectionException.h"
#include "Proj.h"
#include "../ProjectionInfo.h"
#include "Factors.h"
#include "AnalyticModes.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		LambertConformalConic::LambertConformalConic()
		{
			Name = "Lambert_Conformal_Conic";
			Proj4Name = "lcc";
		}

		void LambertConformalConic::OnForward(array<double> ^lp, array<double> ^xy)
		{
			if (Math::Abs(Math::Abs(lp[Phi]) - HalfPi) < EPS10)
			{
				if (lp[Phi] * _n <= 0)
				{
					throw gcnew ProjectionException(20);
				}
				_rho = 0;
			}
			else
			{
				double x;
				if (_ellipse)
				{
					x = Math::Pow(Proj::Tsfn(lp[Phi], Math::Sin(lp[Phi]), E), _n);
				}
				else
				{
					x = Math::Pow(Math::Tan(Math::PI / 4 + .5 * lp[Phi]), -_n);
				}
				_rho = _c * x;
			}
			double nLam = lp[Lambda] * _n;
			xy[X] = K0 * (_rho * Math::Sin(nLam));
			xy[Y] = K0 * (_rho0 - _rho * Math::Cos(nLam));
		}

		void LambertConformalConic::OnInverse(array<double> ^xy, array<double> ^lp)
		{
			double x = xy[X] / K0;
			double y = _rho0 - xy[Y] / K0;

			_rho = Math::Sqrt(x * x + y * y);

			if (_rho != 0.0)
			{
				if (_n < 0)
				{
					_rho = -_rho;
					x = -x;
					y = -y;
				}
				if (_ellipse)
				{
					lp[Phi] = Proj::Phi2(Math::Pow(_rho / _c, 1 / _n), E);
					if (lp[Phi] == double::MaxValue)
					{
						throw gcnew ProjectionException(20);
					}
				}
				else
				{
					lp[Phi] = 2 * Math::Atan(Math::Pow(_c / _rho, 1 / _n)) - HalfPi;
				}
				lp[Lambda] = Math::Atan2(x, y) / _n;
			}
			else
			{
				lp[Lambda] = 0;
				lp[Phi] = _n > 0 ? HalfPi : -HalfPi;
			}
		}

		void LambertConformalConic::OnInit(ProjectionInfo ^projInfo)
		{
			double sinphi;
			double degreesToRadians = projInfo->GeographicInfo->Unit->Radians;
			_phi1 = projInfo->GetPhi1();
			if (projInfo->StandardParallel2.HasValue)
			{
				_phi2 = projInfo->GetPhi1();
			}
			else
			{
				_phi2 = _phi1;
				_phi1 = projInfo->GetPhi0();
			}
			if (Math::Abs(_phi1 + _phi2) < EPS10)
			{
				throw gcnew ProjectionException(21);
			}
			_n = sinphi = Math::Sin(_phi1);
			double cosphi = Math::Cos(_phi1);
			bool secant = Math::Abs(_phi1 - _phi2) >= EPS10;
			_ellipse = projInfo->GeographicInfo->Datum->Spheroid->IsOblate();
			if (_ellipse)
			{
				double m1 = Proj::Msfn(sinphi, cosphi, Es);
				double ml1 = Proj::Tsfn(_phi1, sinphi, E);
				if (secant)
				{
					sinphi = Math::Sin(_phi2);
					_n = Math::Log(m1 / Proj::Msfn(sinphi, Math::Cos(_phi2), Es));
					_n = _n / Math::Log(ml1 / Proj::Tsfn(_phi2, sinphi, E));
				}
				_rho0 = m1 * Math::Pow(ml1, -_n) / _n;
				_c = _rho0;
				if (Math::Abs(Math::Abs(Phi0) - HalfPi) < EPS10)
				{
					_rho0 = 0;
				}
				else
				{
					_rho0 *= Math::Pow(Proj::Tsfn(Phi0, Math::Sin(Phi0), E), _n);
				}
			}
			else
			{
				if (secant)
				{
					_n = Math::Log(cosphi / Math::Cos(_phi2)) / Math::Log(Math::Tan(Math::PI / 4 + .5 * _phi2) / Math::Tan(Math::PI / 4 + .5 * _phi1));
					_c = cosphi * Math::Pow(Math::Tan(Math::PI / 4 + .5 * _phi1), _n) / _n;
				}
				if (Math::Abs(Math::Abs(Phi0) - HalfPi) < EPS10)
				{
					_rho0 = 0;
				}
				else
				{
					_rho0 = _c * Math::Pow(Math::Tan(Math::PI / 4 + .5 * Phi0), -_n);
				}
			}

		}

		void LambertConformalConic::OnSpecial(array<double> ^lp, ProjectionInfo ^p, Factors ^fac)
		{
			if (Math::Abs(Math::Abs(lp[Phi]) - HalfPi) < EPS10)
			{
				if ((lp[Phi] * _n) <= 0)
				{
					return;
				}
				_rho = 0;
			}
			else
			{
				_rho = _c * (_ellipse ? Math::Pow(Proj::Tsfn(lp[Phi], Math::Sin(lp[Phi]), p->GeographicInfo->Datum->Spheroid->Eccentricity()), _n) : Math::Pow(Math::Tan(Math::PI / 4 + .5 * lp[Phi]), -_n));
			}
			fac->code = AnalyticModes::IsAnalHK | AnalyticModes::IsAnalConv;
			fac->k = fac->h = p->ScaleFactor * _n * _rho / Proj::Msfn(Math::Sin(lp[Phi]), Math::Cos(lp[Phi]), p->GeographicInfo->Datum->Spheroid->EccentricitySquared());
			fac->conv = - _n * lp[Lambda];
		}
	}
}
