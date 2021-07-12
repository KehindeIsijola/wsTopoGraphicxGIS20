#include "Orthographic.h"
#include "../ProjectionException.h"
#include "Proj.h"
#include "../ProjectionInfo.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		Orthographic::Orthographic()
		{
			Name = "Orthographic";
			Proj4Name = "ortho";
		}

		void Orthographic::OnForward(array<double> ^lp, array<double> ^xy)
		{
			double cosphi = Math::Cos(lp[Phi]);
			double coslam = Math::Cos(lp[Lambda]);
			switch (_mode)
			{
				case Modes::Equitorial:
					if (cosphi * coslam < -EPS10)
					{
						throw gcnew ProjectionException(20);
					}
					xy[Y] = Math::Sin(lp[Phi]);
					break;
				case Modes::Oblique:
				{
					double sinphi;
					if (_sinph0 * (sinphi = Math::Sin(lp[Phi])) + _cosph0 * cosphi * coslam < -EPS10)
					{
						throw gcnew ProjectionException(20);
					}
					xy[Y] = _cosph0 * sinphi - _sinph0 * cosphi * coslam;
					break;
				}
				default:
					if (_mode == Modes::NorthPole)
					{
						coslam = -coslam;
					}
					if (Math::Abs(lp[Phi] - Phi0) - EPS10 > HalfPi)
					{
						throw gcnew ProjectionException(20);
					}
					xy[Y] = cosphi * coslam;
					break;
			}
			xy[X] = cosphi * Math::Sin(lp[Lambda]);

		}

		void Orthographic::OnInverse(array<double> ^xy, array<double> ^lp)
		{
			double rh, sinc;
			double x = xy[X];
			double y = xy[Y];
			if ((sinc = (rh = Proj::Hypot(x, y))) > 1)
			{
				if ((sinc - 1) > EPS10)
				{
					throw gcnew ProjectionException(20);
				}
				sinc = 1;
			}
			double cosc = Math::Sqrt(1 - sinc * sinc);
			if (Math::Abs(rh) <= EPS10)
			{
				lp[Phi] = Phi0;
				lp[Lambda] = 0;
			}
			else
			{
				switch (_mode)
				{
					case Modes::NorthPole:
						y = -y;
						lp[Phi] = Math::Acos(sinc);
						break;
					case Modes::SouthPole:
						lp[Phi] = -Math::Acos(sinc);
						break;
					case Modes::Equitorial:
						lp[Phi] = y * sinc / rh;
						x *= sinc;
						y = cosc * rh;
						if (Math::Abs(lp[Phi]) >= 1)
						{
							lp[Phi] = lp[Phi] < 0 ? -HalfPi : HalfPi;
						}
						else
						{
							lp[Phi] = Math::Asin(lp[Phi]);
						}
						break;
					case Modes::Oblique:
						lp[Phi] = cosc * _sinph0 + y * sinc * _cosph0 / rh;
						y = (cosc - _sinph0 * lp[Phi]) * rh;
						x *= sinc * _cosph0;
						if (Math::Abs(lp[Phi]) >= 1)
						{
							lp[Phi] = lp[Phi] < 0 ? -HalfPi : HalfPi;
						}
						else
						{
							lp[Phi] = Math::Asin(lp[Phi]);
						}
						break;

				}
				lp[Lambda] = (y == 0 && (_mode == Modes::Oblique || _mode == Modes::Equitorial)) ? (x == 0 ? 0 : x < 0 ? -HalfPi : HalfPi) : Math::Atan2(x, y);
			}
		}

		void Orthographic::OnInit(ProjectionInfo ^projInfo)
		{
			if (Math::Abs(Math::Abs(Phi0) - HalfPi) <= EPS10)
			{
				_mode = Phi0 < 0 ? Modes::SouthPole : Modes::NorthPole;
			}
			else if (Math::Abs(Phi0) > EPS10)
			{
				_mode = Modes::Oblique;
				_sinph0 = Math::Sin(Phi0);
				_cosph0 = Math::Cos(Phi0);
			}
			else
			{
				_mode = Modes::Equitorial;
			}
		}
	}
}
