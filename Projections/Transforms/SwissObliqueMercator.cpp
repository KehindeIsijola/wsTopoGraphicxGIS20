#include "SwissObliqueMercator.h"
#include "../ProjectionInfo.h"
#include "Proj.h"
#include "../ProjectionException.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		SwissObliqueMercator::SwissObliqueMercator()
		{
			Proj4Name = "somerc";
			Name = "Swiss_Oblique_Mercator";

		}

		void SwissObliqueMercator::OnInit(ProjectionInfo ^projInfo)
		{
			double phip0;

			_hlfE = 0.5 * E;
			double cp = Math::Cos(Phi0);
			cp *= cp;
			_c = Math::Sqrt(1 + Es * cp * cp * ROneEs);
			double sp = Math::Sin(Phi0);
			_cosp0 = Math::Cos(phip0 = Proj::Aasin(_sinp0 = sp / _c));
			sp *= E;
			_k = Math::Log(Math::Tan(FortPi + 0.5 * phip0)) - _c * (Math::Log(Math::Tan(FortPi + 0.5 * Phi0)) - _hlfE * Math::Log((1 + sp) / (1 - sp)));
			_kR = K0 * Math::Sqrt(OneEs) / (1 - sp * sp);
		}

		void SwissObliqueMercator::OnForward(array<double> ^lp, array<double> ^xy)
		{
			double sp = E * Math::Sin(lp[Phi]);
			double phip = 2 * Math::Atan(Math::Exp(_c * (Math::Log(Math::Tan(FortPi + 0.5 * lp[Phi])) - _hlfE * Math::Log((1 + sp) / (1 - sp))) + _k)) - HalfPi;
			double lamp = _c * lp[Lambda];
			double cp = Math::Cos(phip);
			double phipp = Proj::Aasin(_cosp0 * Math::Sin(phip) - _sinp0 * cp * Math::Cos(lamp));
			double lampp = Proj::Aasin(cp * Math::Sin(lamp) / Math::Cos(phipp));
			xy[X] = _kR * lampp;
			xy[Y] = _kR * Math::Log(Math::Tan(FortPi + 0.5 * phipp));
		}

		void SwissObliqueMercator::OnInverse(array<double> ^xy, array<double> ^lp)
		{
			int i;

			double phipp = 2 * (Math::Atan(Math::Exp(xy[Y] / _kR)) - FortPi);
			double lampp = xy[X] / _kR;
			double cp = Math::Cos(phipp);
			double phip = Proj::Aasin(_cosp0 * Math::Sin(phipp) + _sinp0 * cp * Math::Cos(lampp));
			double lamp = Proj::Aasin(cp * Math::Sin(lampp) / Math::Cos(phip));
			double con = (_k - Math::Log(Math::Tan(FortPi + 0.5 * phip))) / _c;
			for (i = Niter; i > 0 ; --i)
			{
				double esp = E * Math::Sin(phip);
				double delp = (con + Math::Log(Math::Tan(FortPi + 0.5 * phip)) - _hlfE * Math::Log((1 + esp) / (1 - esp))) * (1 - esp * esp) * Math::Cos(phip) * ROneEs;
				phip -= delp;
				if (Math::Abs(delp) < EPS)
				{
					break;
				}
			}
			if (i <= 0)
			{
				throw gcnew ProjectionException(20);
			}
			lp[Phi] = phip;
			lp[Lambda] = lamp / _c;

		}
	}
}
