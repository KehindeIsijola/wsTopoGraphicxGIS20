#include "ObliqueStereographicAlternative.h"
#include "Gauss.h"
#include "Proj.h"
#include "../ProjectionInfo.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		ObliqueStereographicAlternative::ObliqueStereographicAlternative()
		{
			Proj4Name = "sterea";
			Name = "Oblique_Stereographic_Alternative";
		}

		void ObliqueStereographicAlternative::OnForward(array<double> ^lp, array<double> ^xy)
		{
			lp = _gauss->Forward(lp);
			double sinc = Math::Sin(lp[Phi]);
			double cosc = Math::Cos(lp[Phi]);
			double cosl = Math::Cos(lp[Lambda]);
			double k = K0 * _r2 / (1 + _sinc0 * sinc + _cosc0 * cosc * cosl);
			xy[X] = k * cosc * Math::Sin(lp[Lambda]);
			xy[Y] = k * (_cosc0 * sinc - _sinc0 * cosc * cosl);
		}

		void ObliqueStereographicAlternative::OnInverse(array<double> ^xy, array<double> ^lp)
		{
			double rho;

			xy[X] /= K0;
			xy[Y] /= K0;
			if ((rho = Proj::Hypot(xy[X], xy[Y])) > 0)
			{
				double c = 2 * Math::Atan2(rho, _r2);
				double sinc = Math::Sin(c);
				double cosc = Math::Cos(c);
				lp[Phi] = Math::Asin(cosc * _sinc0 + xy[Y] * sinc * _cosc0 / rho);
				lp[Lambda] = Math::Atan2(xy[X] * sinc, rho * _cosc0 * cosc - xy[Y] * _sinc0 * sinc);
			}
			else
			{
				lp[Phi] = _phic0;
				lp[Lambda] = 0;
			}
			array<double> ^temp = _gauss->Inverse(lp);
			lp[Phi] = temp[Phi];
			lp[Lambda] = temp[Lambda];
		}

		void ObliqueStereographicAlternative::OnInit(ProjectionInfo ^projInfo)
		{
			double r = 0;
			_gauss = gcnew Gauss(E, Phi0, _phic0, r);
			_sinc0 = Math::Sin(_phic0);
			_cosc0 = Math::Cos(_phic0);
			_r2 = 2 * r;
		}
	}
}
