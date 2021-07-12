#include "TransverseMercator.h"
#include "../ProjectionInfo.h"
#include "../MeridionalDistance.h"
#include "../ProjectionException.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		TransverseMercator::TransverseMercator()
		{
			Name = "Transverse_Mercator";
			Proj4Name = "tmerc";
		}

		void TransverseMercator::OnInit(ProjectionInfo ^projInfo)
		{
			if (Es != 0)
			{
				_en = MeridionalDistance::GetEN(Es);
				if (_en == nullptr)
				{
					throw gcnew ProjectionException(0);
				}

				_ml0 = MeridionalDistance::MeridionalLength(Phi0, Math::Sin(Phi0), Math::Cos(Phi0), _en);
				_esp = Es / (1 - Es);
			}
			else
			{
				_esp = K0;
				_ml0 = .5 * _esp;
			}
		}

		void TransverseMercator::SphericalForward(array<double> ^lp, array<double> ^xy)
		{
			double cosphi;

			/*
			 * Fail if our longitude is more than 90 degrees from the 
			 * central meridian since the results are essentially garbage. 
			 * Is error -20 really an appropriate return value?
			 * 
			 *  http://trac.osgeo.org/proj/ticket/5
			 */
			if (lp[Lambda] < -HalfPi || lp[Lambda] > HalfPi)
			{
				xy[X] = double::PositiveInfinity;
				xy[Y] = double::PositiveInfinity;
				throw gcnew ProjectionException(14);
			}

			double b = (cosphi = Math::Cos(lp[Phi])) * Math::Sin(lp[Lambda]);
			if (Math::Abs(Math::Abs(b) - 1) <= EPS10)
			{
				throw gcnew ProjectionException(20);
			}
			xy[X] = _ml0 * Math::Log((1 + b) / (1 - b));
			if ((b = Math::Abs(xy[Y] = cosphi * Math::Cos(lp[Lambda]) / Math::Sqrt(1 - b * b))) >= 1)
			{
				if ((b - 1) > EPS10)
				{
					throw gcnew ProjectionException(20);
				}
				xy[Y] = 0;
			}
			else
			{
				xy[Y] = Math::Acos(xy[Y]);
			}
			if (lp[Phi] < 0)
			{
				xy[Y] = -xy[Y];
			}
			xy[Y] = _esp * (xy[Y] - Phi0);
		}

		void TransverseMercator::EllipticalForward(array<double> ^lp, array<double> ^xy)
		{
			/*
			 * Fail if our longitude is more than 90 degrees from the 
			 * central meridian since the results are essentially garbage. 
			 * Is error -20 really an appropriate return value?
			 * 
			 *  http://trac.osgeo.org/proj/ticket/5
			 */
			if (lp[Lambda] < -HalfPi || lp[Lambda] > HalfPi)
			{
				xy[X] = double::PositiveInfinity;
				xy[Y] = double::PositiveInfinity;
				throw gcnew ProjectionException(14);
			}
			double sinphi = Math::Sin(lp[Phi]);
			double cosphi = Math::Cos(lp[Phi]);
			double t = Math::Abs(cosphi) > 1E-10 ? sinphi / cosphi : 0;
			t *= t;
			double al = cosphi * lp[Lambda];
			double als = al * al;
			al /= Math::Sqrt(1 - Es * sinphi * sinphi);
			double n = _esp * cosphi * cosphi;
			xy[X] = K0 * al * (FC1 + FC3 * als * (1 - t + n + FC5 * als * (5 + t * (t - 18) + n * (14 - 58 * t) + FC7 * als * (61 + t * (t * (179 - t) - 479)))));
			xy[Y] = K0 * (MeridionalDistance::MeridionalLength(lp[Phi], sinphi, cosphi, _en) - _ml0 + sinphi * al * lp[Lambda] * FC2 * (1 + FC4 * als * (5 - t + n * (9 + 4 * n) + FC6 * als * (61 + t * (t - 58) + n * (270 - 330 * t) + FC8 * als * (1385 + t * (t * (543 - t) - 3111))))));
		}

		void TransverseMercator::SphericalInverse(array<double> ^xy, array<double> ^lp)
		{
			double h, g;
			h = Math::Exp(xy[X] / _esp);
			g = .5 * (h - 1 / h);
			h = Math::Cos(Phi0 + xy[Y] / _esp);
			lp[Phi] = Math::Asin(Math::Sqrt((1 - h * h) / (1 + g * g)));
			if (xy[Y] < 0)
			{
				lp[Phi] = -lp[Phi];
			}
			lp[Lambda] = (g != 0 || h != 0) ? Math::Atan2(g, h) : 0;
		}

		void TransverseMercator::EllipticalInverse(array<double> ^xy, array<double> ^lp)
		{

			double arg = _ml0 + xy[Y] / K0;
			lp[Phi] = MeridionalDistance::AngularDistance(_ml0 + xy[Y] / K0, Es, _en);
			if (Math::Abs(lp[Phi]) >= HalfPi)
			{
				lp[Phi] = xy[Y] < 0 ? -HalfPi : HalfPi;
				lp[Lambda] = 0;
			}
			else
			{
				double sinphi = Math::Sin(lp[Phi]);
				double cosphi = Math::Cos(lp[Phi]);
				double t = Math::Abs(cosphi) > 1e-10 ? sinphi / cosphi : 0;
				double n = _esp * cosphi * cosphi;
				double con;
				double d = xy[X] * Math::Sqrt(con = 1 - Es * sinphi * sinphi) / K0;
				con *= t;
				t *= t;
				double ds = d * d;
				lp[Phi] -= (con * ds / (1 - Es)) * FC2 * (1 - ds * FC4 * (5 + t * (3 - 9 * n) + n * (1 - 4 * n) - ds * FC6 * (61 + t * (90 - 252 * n + 45 * t) + 46 * n - ds * FC8 * (1385 + t * (3633 + t * (4095 + 1574 * t))))));
				lp[Lambda] = d * (FC1 - ds * FC3 * (1 + 2 * t + n - ds * FC5 * (5 + t * (28 + 24 * t + 8 * n) + 6 * n - ds * FC7 * (61 + t * (662 + t * (1320 + 720 * t)))))) / cosphi;
			}
		}
	}
}
