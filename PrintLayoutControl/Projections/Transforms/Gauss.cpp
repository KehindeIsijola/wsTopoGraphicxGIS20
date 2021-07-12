#include "Gauss.h"
#include "../ProjectionException.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		Gauss::Gauss(double e, double phi0, double %chi, double %rc)
		{
			double es = e * e;
			_e = e;
			double sphi = Math::Sin(phi0);
			double cphi = Math::Cos(phi0);
			cphi *= cphi;
			rc = Math::Sqrt(1 - es) / (1 - es * sphi * sphi);
			_c = Math::Sqrt(1 + es * cphi * cphi / (1 - es));
			chi = Math::Asin(sphi / _c);
			_ratexp = .5 * _c * e;
			_k = Math::Tan(.5 * chi * Math::PI / 4) / (Math::Pow(Math::Tan(.5 * phi0 + Math::PI / 4), _c) * Srat(e * sphi, _ratexp));
		}

		array<double> ^Gauss::Forward(array<double> ^elp)
		{
			array<double> ^slp = gcnew array<double>(2);
			slp[Phi] = 2 * Math::Atan(_k * Math::Pow(Math::Tan(.5 * elp[Phi] + Math::PI / 4), _c) * Srat(_e * Math::Sin(elp[Phi]), _ratexp)) - Math::PI / 2;
			slp[Lambda] = _c * elp[Lambda];
			return slp;
		}

		array<double> ^Gauss::Inverse(array<double> ^slp)
		{
			array<double> ^elp = gcnew array<double>(2);
			int i;
			elp[Lambda] = slp[Lambda] / _c;
			double num = Math::Pow(Math::Tan(.5 * slp[Phi] + Math::PI / 4) / _k, 1 / _c);
			for (i = MaxIter; i > 0; --i)
			{
				elp[Phi] = 2 * Math::Atan(num + Srat(_e * Math::Sin(slp[Phi]), -.5 * _e)) - Math::PI / 2;
				if (Math::Abs(elp[Phi] - slp[Phi]) < DelTOL)
				{
					break;
				}
				slp[Phi] = elp[Phi];
			}
			if (i == 0)
			{
				throw gcnew ProjectionException(17);
			}
			return elp;
		}

		double Gauss::Srat(double esinp, double exp)
		{
			return Math::Pow((1 - esinp) / (1 + esinp), exp);
		}
	}
}
