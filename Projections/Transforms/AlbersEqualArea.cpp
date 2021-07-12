#include "AlbersEqualArea.h"
#include "Proj.h"
#include "../ProjectionException.h"
#include "../ProjectionInfo.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		AlbersEqualArea::AlbersEqualArea()
		{
			Name = "Albers";
			Proj4Name = "aea";
		}

		void AlbersEqualArea::OnForward(array<double> ^lp, array<double> ^xy)
		{
			if ((_rho = _c - (IsElliptical ? _n * Proj::Qsfn(Math::Sin(lp[Phi]), E, OneEs) : _n2 * Math::Sin(lp[Phi]))) < 0)
			{
				throw gcnew ProjectionException(20);
			}
			_rho = _dd * Math::Sqrt(_rho);
			xy[X] = _rho * Math::Sin(lp[Lambda] *= _n);
			xy[Y] = _rho0 - _rho * Math::Cos(lp[Lambda]);
		}

		double AlbersEqualArea::PhiFn(double qs, double te, double toneEs)
		{
			double dphi;
			double myPhi = Math::Asin(.5 * qs);
			if (te < EPSILON)
			{
				return (myPhi);
			}
			int i = NIter;
			do
			{
				double sinpi = Math::Sin(myPhi);
				double cospi = Math::Cos(myPhi);
				double con = te * sinpi;
				double com = 1 - con * con;
				dphi = .5 * com * com / cospi * (qs / toneEs - sinpi / com + .5 / te * Math::Log((1 - con) / (1 + con)));
				myPhi += dphi;
			} while (Math.Abs(dphi) > TOL && --i > 0);
			return (i != 0 ? myPhi : double::MaxValue);
		}

		void AlbersEqualArea::OnInverse(array<double> ^xy, array<double> ^lp)
		{
			if ((_rho = Proj::Hypot(xy[X], xy[Y] = _rho0 - xy[Y])) != 0.0)
			{
				if (_n < 0)
				{
					_rho = -_rho;
					xy[X] = -xy[X];
					xy[Y] = -xy[Y];
				}
				lp[Phi] = _rho / _dd;
				if (IsElliptical)
				{
					lp[Phi] = (_c - lp[Phi] * lp[Phi]) / _n;
					if (Math::Abs(_ec - Math::Abs(lp[Phi])) > TOL7)
					{
						if ((lp[Phi] = PhiFn(lp[Phi], E, OneEs)) == double::MaxValue)
						{
							throw gcnew ProjectionException(20);
						}
					}
					else
					{
						lp[Phi] = lp[Phi] < 0 ? -HalfPi : HalfPi;
					}
				}
				else if (Math::Abs(lp[Phi] = (_c - lp[Phi] * lp[Phi]) / _n2) <= 1)
				{
					lp[Phi] = Math::Asin(lp[Phi]);
				}
				else
				{
					lp[Phi] = lp[Phi] < 0 ? -HalfPi : HalfPi;
				}
				lp[Lambda] = Math::Atan2(xy[X], xy[Y]) / _n;
			}
			else
			{
				lp[Lambda] = 0;
				lp[Phi] = _n > 0? HalfPi : - HalfPi;
			}
		}

		void AlbersEqualArea::OnInit(ProjectionInfo ^projInfo)
		{
			_phi1 = projInfo->GetPhi1();
			_phi2 = projInfo->GetPhi2();
			Setup();
		}

		void AlbersEqualArea::Setup()
		{
			double sinphi;
			if (Math::Abs(_phi1 + _phi2) < EPS10)
			{
				throw gcnew ProjectionException(-21);
			}
			_n = sinphi = Math::Sin(_phi1);
			double cosphi = Math::Cos(_phi1);
			bool secant = Math::Abs(_phi1 - _phi2) >= EPS10;
			if (IsElliptical)
			{
				double m1 = Proj::Msfn(sinphi, cosphi, Es);
				double ml1 = Proj::Qsfn(sinphi, E, OneEs);
				if (secant)
				{ // secant cone
					sinphi = Math::Sin(_phi2);
					cosphi = Math::Cos(_phi2);
					double m2 = Proj::Msfn(sinphi, cosphi, Es);
					double ml2 = Proj::Qsfn(sinphi, E, OneEs);
					_n = (m1 * m1 - m2 * m2) / (ml2 - ml1);
				}
				_ec = 1 - .5 * OneEs * Math::Log((1 - E) / (1 + E)) / E;
				_c = m1 * m1 + _n * ml1;
				_dd = 1 / _n;
				_rho0 = _dd * Math::Sqrt(_c - _n * Proj::Qsfn(Math::Sin(Phi0), E, OneEs));
			}
			else
			{
				if (secant)
				{
					_n = .5 * (_n + Math::Sin(_phi2));
				}
				_n2 = _n + _n;
				_c = cosphi * cosphi + _n2 * sinphi;
				_dd = 1 / _n;
				_rho0 = _dd * Math::Sqrt(_c - _n2 * Math::Sin(Phi0));
			}

		}

		double AlbersEqualArea::Phi1::get()
		{
			return _phi1;
		}

		void AlbersEqualArea::Phi1::set(double value)
		{
			_phi1 = value;
		}

		double AlbersEqualArea::Phi2::get()
		{
			return _phi2;
		}

		void AlbersEqualArea::Phi2::set(double value)
		{
			_phi2 = value;
		}
	}
}
