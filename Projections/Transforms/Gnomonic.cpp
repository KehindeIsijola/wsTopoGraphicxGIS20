#include "Gnomonic.h"
#include "../ProjectionException.h"
#include "Proj.h"
#include "../ProjectionInfo.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		Gnomonic::Gnomonic()
		{
			Proj4Name = "gnom";
			Name = "Gnomonic";
		}

		void Gnomonic::OnForward(array<double> ^lp, array<double> ^xy)
		{
			double sinphi = Math::Sin(lp[Phi]);
			double cosphi = Math::Cos(lp[Phi]);
			double coslam = Math::Cos(lp[Lambda]);
			switch (_mode)
			{
				case Modes::Equitorial:
					xy[Y] = cosphi * coslam;
					break;
				case Modes::Oblique:
					xy[Y] = _sinph0 * sinphi + _cosph0 * cosphi * coslam;
					break;
				case Modes::SouthPole:
					xy[Y] = - sinphi;
					break;
				case Modes::NorthPole:
					xy[Y] = sinphi;
					break;
			}
			if (xy[Y] <= EPS10)
			{
				throw gcnew ProjectionException(20);
			}
			xy[X] = (xy[Y] = 1 / xy[Y]) * cosphi * Math::Sin(lp[Lambda]);
			switch (_mode)
			{
				case Modes::Equitorial:
					xy[Y] *= sinphi;
					break;
				case Modes::Oblique:
					xy[Y] *= _cosph0 * sinphi - _sinph0 * cosphi * coslam;
					break;
				case Modes::NorthPole:
				case Modes::SouthPole:
					if (_mode == Modes::NorthPole)
					{
						coslam = -coslam;
					}
					xy[Y] *= cosphi * coslam;
					break;
			}
		}

		void Gnomonic::OnInverse(array<double> ^xy, array<double> ^lp)
		{
			double rh = Proj::Hypot(xy[X], xy[Y]);
			double sinz = Math::Sin(lp[Phi] = Math::Atan(rh));
			double cosz = Math::Sqrt(1 - sinz * sinz);
			if (Math::Abs(rh) <= EPS10)
			{
				lp[Phi] = Phi0;
				lp[Lambda] = 0;
			}
			else
			{
				switch (_mode)
				{
					case Modes::Oblique:
						lp[Phi] = cosz * _sinph0 + xy[Y] * sinz * _cosph0 / rh;
						if (Math::Abs(lp[Phi]) >= 1)
						{
							lp[Phi] = lp[Phi] > 0 ? HalfPi : - HalfPi;
						}
						else
						{
							lp[Phi] = Math::Asin(lp[Phi]);
						}
						xy[Y] = (cosz - _sinph0 * Math::Sin(lp[Phi])) * rh;
						xy[X] *= sinz * _cosph0;
						break;
					case Modes::Equitorial:
						lp[Phi] = xy[Y] * sinz / rh;
						if (Math::Abs(lp[Phi]) >= 1)
						{
							lp[Phi] = lp[Phi] > 0 ? HalfPi : - HalfPi;
						}
						else
						{
							lp[Phi] = Math::Asin(lp[Phi]);
						}
						xy[Y] = cosz * rh;
						xy[X] *= sinz;
						break;
					case Modes::SouthPole:
						lp[Phi] -= HalfPi;
						break;
					case Modes::NorthPole:
						lp[Phi] = HalfPi - lp[Phi];
						xy[Y] = -xy[Y];
						break;
				}
				lp[Lambda] = Math::Atan2(xy[X], xy[Y]);
			}
		}

		void Gnomonic::OnInit(ProjectionInfo ^projInfo)
		{
			if (Math::Abs(Math::Abs(Phi0) - HalfPi) < EPS10)
			{
				_mode = Phi0 < 0? Modes::SouthPole : Modes::NorthPole;
			}
			else if (Math::Abs(Phi0) < EPS10)
			{
				_mode = Modes::Equitorial;
			}
			else
			{
				_mode = Modes::Oblique;
				_sinph0 = Math::Sin(Phi0);
				_cosph0 = Math::Cos(Phi0);
			}
		}
	}
}
