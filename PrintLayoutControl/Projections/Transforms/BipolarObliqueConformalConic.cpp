#include "BipolarObliqueConformalConic.h"
#include "../ProjectionException.h"
#include "Proj.h"
#include "../ProjectionInfo.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		BipolarObliqueConformalConic::BipolarObliqueConformalConic()
		{
			Proj4Name = "bipc";
			Name = "Bipolar_Oblique_Conformal_Conic";
		}

		void BipolarObliqueConformalConic::OnForward(array<double> ^lp, array<double> ^xy)
		{
			double tphi, t, al, az, z, av, sdlam;

			double cphi = Math::Cos(lp[Phi]);
			double sphi = Math::Sin(lp[Phi]);
			double cdlam = Math::Cos(sdlam = lamB - lp[Lambda]);
			sdlam = Math::Sin(sdlam);
			if (Math::Abs(Math::Abs(lp[Phi]) - HalfPi) < EPS10)
			{
				az = lp[Phi] < 0 ? Math::PI : 0;
				tphi = double::MaxValue;
			}
			else
			{
				tphi = sphi / cphi;
				az = Math::Atan2(sdlam, C45 * (tphi - cdlam));
			}
			bool tag = az > Azba;
			if (tag)
			{
				cdlam = Math::Cos(sdlam = lp[Lambda] + R110);
				sdlam = Math::Sin(sdlam);
				z = S20 * sphi + C20 * cphi * cdlam;
				if (Math::Abs(z) > 1)
				{
					if (Math::Abs(z) > ONEEPS)
					{
						throw gcnew ProjectionException(20);
					}
					z = z < 0 ? -1 : 1;
				}
				else
				{
					z = Math::Acos(z);
				}
				if (tphi != double::MaxValue)
				{
					az = Math::Atan2(sdlam, (C20 * tphi - S20 * cdlam));
				}
				av = Azab;
				xy[Y] = rhoc;
			}
			else
			{
				z = S45 * (sphi + cphi * cdlam);
				if (Math::Abs(z) > 1)
				{
					if (Math::Abs(z) > ONEEPS)
					{
						throw gcnew ProjectionException(20);
					}
					z = z < 0 ? -1 : 1;
				}
				else
				{
					z = Math::Acos(z);
				}
				av = Azba;
				xy[Y] = -rhoc;
			}
			if (z < 0)
			{
				throw gcnew ProjectionException(20);
			}
			double r = F * (t = Math::Pow(Math::Tan(.5 * z), n));
			if ((al = .5 * (R104 - z)) < 0)
			{
				throw gcnew ProjectionException(20);
			}
			al = (t + Math::Pow(al, n)) / T;
			if (Math::Abs(al) > 1)
			{
				if (Math::Abs(al) > ONEEPS)
				{
					throw gcnew ProjectionException(20);
				}
				al = al < 0 ? -1 : 1;
			}
			else
			{
				al = Math::Acos(al);
			}
			if (Math::Abs(t = n * (av - az)) < al)
			{
				r /= Math::Cos(al + (tag ? t : -t));
			}
			xy[X] = r * Math::Sin(t);
			xy[Y] += (tag ? -r : r) * Math::Cos(t);
			if (_noskew)
			{
				t = xy[X];
				xy[X] = -xy[X] * cAzc - xy[Y] * sAzc;
				xy[Y] = -xy[Y] * cAzc + t * sAzc;
			}
		}

		void BipolarObliqueConformalConic::OnInverse(array<double> ^xy, array<double> ^lp)
		{
			double r, rp;
			double z = 0, az, s, c, av;
			int i;

			if (_noskew)
			{
				double t = xy[X];
				xy[X] = -xy[X] * cAzc + xy[Y] * sAzc;
				xy[Y] = -xy[Y] * cAzc - t * sAzc;
			}
			bool neg = (xy[X] < 0);
			if (neg)
			{
				xy[Y] = rhoc - xy[Y];
				s = S20;
				c = C20;
				av = Azab;
			}
			else
			{
				xy[Y] += rhoc;
				s = S45;
				c = C45;
				av = Azba;
			}
			double rl = rp = r = Proj::Hypot(xy[X], xy[Y]);
			double fAz = Math::Abs(az = Math::Atan2(xy[X], xy[Y]));
			for (i = NITER; i > 0; --i)
			{
				z = 2 * Math::Atan(Math::Pow(r / F, 1 / n));
				double al = Math::Acos((Math::Pow(Math::Tan(.5 * z), n) + Math::Pow(Math::Tan(.5 * (R104 - z)), n)) / T);
				if (fAz < al)
				{
					r = rp * Math::Cos(al + (neg ? az : -az));
				}
				if (Math::Abs(rl - r) < EPS)
				{
					break;
				}
				rl = r;
			}
			if (i == 0)
			{
				throw gcnew ProjectionException(20);
			}
			az = av - az / n;
			lp[Phi] = Math::Asin(s * Math::Cos(z) + c * Math::Sin(z) * Math::Cos(az));
			lp[Lambda] = Math::Atan2(Math::Sin(az), c / Math::Tan(z) - s * Math::Cos(az));
			if (neg)
			{
				lp[Lambda] -= R110;
			}
			else
			{
				lp[Lambda] = lamB - lp[Lambda];
			}
		}

		void BipolarObliqueConformalConic::OnInit(ProjectionInfo ^projInfo)
		{
			if (!projInfo->Parameters->ContainsKey("bns"))
			{
				return;
			}
			if (projInfo->ParamI("bns") != 0)
			{
				_noskew = true;
			}
		}
	}
}
