#include "Cassini.h"
#include "Proj.h"
#include "../ProjectionInfo.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		Cassini::Cassini()
		{
			Proj4Name = "cass";
			Name = "Cassini";
		}

		void Cassini::SphericalForward(array<double> ^lp, array<double> ^xy)
		{
			xy[X] = Math::Asin(Math::Cos(lp[Phi]) * Math::Sin(lp[Lambda]));
			xy[Y] = Math::Atan2(Math::Tan(lp[Phi]), Math::Cos(lp[Lambda])) - Phi0;
		}

		void Cassini::EllipticalForward(array<double> ^lp, array<double> ^xy)
		{
			xy[Y] = Proj::Mlfn(lp[Phi], _n = Math::Sin(lp[Phi]), _c = Math::Cos(lp[Phi]), _en);
			_n = 1 / Math::Sqrt(1 - Es * _n * _n);
			_tn = Math::Tan(lp[Phi]);
			_t = _tn * _tn;
			_a1 = lp[Lambda] * _c;
			_c *= Es * _c / (1 - Es);
			_a2 = _a1 * _a1;
			xy[X] = _n * _a1 * (1 - _a2 * _t * (C1 - (8 - _t + 8 * _c) * _a2 * C2));
			xy[Y] -= _m0 - _n * _tn * _a2 * (.5 + (5 - _t + 6 * _c) * _a2 * C3);
		}

		void Cassini::EllipticalInverse(array<double> ^xy, array<double> ^lp)
		{
			double ph1 = Proj::InvMlfn(_m0 + xy[Y], Es, _en);
			_tn = Math::Tan(ph1);
			_t = _tn * _tn;
			_n = Math::Sin(ph1);
			_r = 1 / (1 - Es * _n * _n);
			_n = Math::Sqrt(_r);
			_r *= (1 - Es) * _n;
			_dd = xy[X] / _n;
			_d2 = _dd * _dd;
			lp[Phi] = ph1 - (_n * _tn / _r) * _d2 * (.5 - (1 + 3 * _t) * _d2 * C3);
			lp[Lambda] = _dd * (1 + _t * _d2 * (-C4 + (1 + 3 * _t) * _d2 * C5)) / Math::Cos(ph1);
		}

		void Cassini::SphericalInverse(array<double> ^xy, array<double> ^lp)
		{
			lp[Phi] = Math::Asin(Math::Sin(_dd = xy[Y] + Phi0) * Math::Cos(xy[X]));
			lp[Lambda] = Math::Atan2(Math::Tan(xy[X]), Math::Cos(_dd));
		}

		void Cassini::OnInit(ProjectionInfo ^projInfo)
		{
			if (IsElliptical)
			{
				_en = Proj::Enfn(Es);
				_m0 = Proj::Mlfn(Phi0, Math::Sin(Phi0), Math::Cos(Phi0), _en);
			}

		}
	}
}
