#include "VanderGrinten1.h"
#include "../ProjectionException.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		VanderGrinten1::VanderGrinten1()
		{
			Proj4Name = "vandg";
			Name = "Van_der_Grinten_I";
		}

		void VanderGrinten1::OnForward(array<double> ^lp, array<double> ^xy)
		{
			double p2 = Math::Abs(lp[Phi] / HalfPi);
			if ((p2 - TOL) > 1)
			{
				throw gcnew ProjectionException(20);
			}
			if (p2 > 1)
			{
				p2 = 1;
			}
			if (Math::Abs(lp[Phi]) <= TOL)
			{
				xy[X] = lp[Lambda];
				xy[Y] = 0;
			}
			else if (Math::Abs(lp[Lambda]) <= TOL || Math::Abs(p2 - 1) < TOL)
			{
				xy[X] = 0;
				xy[Y] = Math::PI * Math::Tan(.5 * Math::Asin(p2));
				if (lp[Phi] < 0)
				{
					xy[Y] = -xy[Y];
				}
			}
			else
			{
				double al = .5 * Math::Abs(Math::PI / lp[Lambda] - lp[Lambda] / Math::PI);
				double al2 = al * al;
				double g = Math::Sqrt(1 - p2 * p2);
				g = g / (p2 + g - 1);
				double g2 = g * g;
				p2 = g * (2 / p2 - 1);
				p2 = p2 * p2;
				xy[X] = g - p2;
				g = p2 + al2;
				xy[X] = Math::PI * (al * xy[X] + Math::Sqrt(al2 * xy[X] * xy[X] - g * (g2 - p2))) / g;
				if (lp[Lambda] < 0)
				{
					xy[X] = -xy[X];
				}
				xy[Y] = Math::Abs(xy[X] / Math::PI);
				xy[Y] = 1 - xy[Y] * (xy[Y] + 2 * al);
				if (xy[Y] < -TOL)
				{
					throw gcnew ProjectionException(20);
				}
				if (xy[Y] < 0)
				{
					xy[Y] = 0;
				}
				else
				{
					xy[Y] = Math::Sqrt(xy[Y]) * (lp[Phi] < 0 ? -Math::PI : Math::PI);
				}
			}
		}

		void VanderGrinten1::OnInverse(array<double> ^xy, array<double> ^lp)
		{
			double t, ay;

			double x2 = xy[X] * xy[X];
			if ((ay = Math::Abs(xy[Y])) < TOL)
			{
				lp[Phi] = 0;
				t = x2 * x2 + Tpisq * (x2 + Hpisq);
				lp[Lambda] = Math::Abs(xy[X]) <= TOL ? 0 : .5 * (x2 - Pisq + Math::Sqrt(t)) / xy[X];
				return;
			}
			double y2 = xy[Y] * xy[Y];
			double r = x2 + y2;
			double r2 = r * r;
			double c1 = - Math::PI * ay * (r + Pisq);
			double c3 = r2 + TwoPi * (ay * r + Math::PI * (y2 + Math::PI * (ay + HalfPi)));
			double c2 = c1 + Pisq * (r - 3 * y2);
			double c0 = Math::PI * ay;
			c2 /= c3;
			double al = c1 / c3 - THIRD * c2 * c2;
			double m = 2 * Math::Sqrt(-THIRD * al);
			double d = C227 * c2 * c2 * c2 + (c0 * c0 - THIRD * c2 * c1) / c3;
			if (((t = Math::Abs(d = 3 * d / (al * m))) - TOL) > 1)
			{
				throw gcnew ProjectionException(20);
			}
			d = t > 1 ? (d > 0 ? 0 : Math::PI) : Math::Acos(d);
			lp[Phi] = Math::PI * (m * Math::Cos(d * THIRD + Pi43) - THIRD * c2);
			if (xy[Y] < 0)
			{
				lp[Phi] = -lp[Phi];
			}
			t = r2 + Pisq * (x2 - y2 + Hpisq);
			lp[Lambda] = Math::Abs(xy[X]) <= TOL ? 0 : .5 * (r - Pisq + (t <= 0 ? 0 : Math::Sqrt(t))) / xy[X];
		}
	}
}
