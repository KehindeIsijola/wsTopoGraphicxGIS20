#include "Sinusoidal.h"
#include "Proj.h"
#include "../ProjectionException.h"
#include "../ProjectionInfo.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		Sinusoidal::Sinusoidal()
		{
			Proj4Name = "sinu";
			Name = "Sinusoidal";
		}

		void Sinusoidal::SphericalForward(array<double> ^lp, array<double> ^xy)
		{
			double s, c;
			xy[Y] = Proj::Mlfn(lp[Phi], s = Math::Sin(lp[Phi]), c = Math::Cos(lp[Phi]), _en);
			xy[X] = lp[Lambda] * c / Math::Sqrt(1 - Es * s * s);
		}

		void Sinusoidal::SphericalInverse(array<double> ^xy, array<double> ^lp)
		{
			xy[Y] /= _cY;
			lp[Phi] = _m > 0 ? Proj::Aasin((_m * xy[Y] + Math::Sin(xy[Y])) / _n) : (_n != 1 ? Proj::Aasin(Math::Sin(xy[Y]) / _n) : xy[Y]);
			lp[Lambda] = xy[X] / (_cX * (_m + Math::Cos(xy[Y])));
		}

		void Sinusoidal::EllipticalForward(array<double> ^lp, array<double> ^xy)
		{
		   double s, c;
			xy[Y] = Proj::Mlfn(lp[Phi], s = Math::Sin(lp[Phi]), c = Math::Cos(lp[Phi]), _en);
			xy[X] = lp[Lambda] * c / Math::Sqrt(1 - Es * s * s);

		}

		void Sinusoidal::EllipticalInverse(array<double> ^xy, array<double> ^lp)
		{
			double s;

			if ((s = Math::Abs(lp[Phi] = Proj::InvMlfn(xy[Y], Es, _en))) < HalfPi)
			{
				s = Math::Sin(lp[Phi]);
				lp[Lambda] = xy[X] * Math::Sqrt(1 - Es * s * s) / Math::Cos(lp[Phi]);
			}
			else if ((s - EPS10) < HalfPi)
			{
				lp[Lambda] = 0;
			}
			else
			{
				throw gcnew ProjectionException(20);
			}
		}

		void Sinusoidal::Setup()
		{
			_cX = (_cY = Math::Sqrt((_m + 1) / _n)) / (_m + 1);
		}

		void Sinusoidal::OnInit(ProjectionInfo ^projInfo)
		{
			_en = Proj::Enfn(Es);
			if (IsElliptical == false)
			{
				_n = 1;
				_m = 0;
				Setup();
			}
		}

		double Sinusoidal::M::get()
		{
			return _m;
		}

		void Sinusoidal::M::set(double value)
		{
			_m = value;
		}

		double Sinusoidal::N::get()
		{
			return _n;
		}

		void Sinusoidal::N::set(double value)
		{
			_n = value;
		}
	}
}
