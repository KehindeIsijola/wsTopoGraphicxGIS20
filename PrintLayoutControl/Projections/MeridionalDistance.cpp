#include "MeridionalDistance.h"
#include "ProjectionException.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		array<double> ^MeridionalDistance::GetEN(double es)
		{
			double t;
			array<double> ^en = gcnew array<double>(EN_SIZE);
			en[0] = C00 - es * (C02 + es * (C04 + es * (C06 + es * C08)));
			en[1] = es * (C22 - es * (C04 + es * (C06 + es * C08)));
			en[2] = (t = es * es) * (C44 - es * (C46 + es * C48));
			en[3] = (t *= es) * (C66 - es * C68);
			en[4] = t * es * C88;
			return en;
		}

		double MeridionalDistance::MeridionalLength(double phi, double sphi, double cphi, array<double> ^en)
		{
			cphi *= sphi;
			sphi *= sphi;
			return (en[0] * phi - cphi * (en[1] + sphi * (en[2] + sphi * (en[3] + sphi * en[4]))));
		}

		double MeridionalDistance::AngularDistance(double arg, double es, array<double> ^en)
		{
			double k = 1 / (1 - es);
			double phi = arg;
			for (int i = MAX_ITER; i > 0 ; --i)
			{ // rarely goes over 2 iterations
				double s = Math::Sin(phi);
				double t = 1 - es * s * s;
				phi -= t = (MeridionalLength(phi, s, Math::Cos(phi), en) - arg) * (t * Math::Sqrt(t)) * k;
				if (Math::Abs(t) < EPS)
				{
				return phi;
				}
			}
			throw gcnew ProjectionException(17);
		}
	}
}
