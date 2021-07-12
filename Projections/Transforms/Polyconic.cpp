#include "Polyconic.h"
#include "../ProjectionInfo.h"
#include "Proj.h"
#include "../ProjectionException.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		Polyconic::Polyconic()
		{
			Proj4Name = "poly";
			Name = "Polyconic";
		}

		void Polyconic::OnInit(ProjectionInfo ^projInfo)
		{
			if (IsElliptical)
			{
				_en = Proj::Enfn(Es);
				_ml0 = Proj::Mlfn(Phi0, Math::Sin(Phi0), Math::Cos(Phi0), _en);
			}
			else
			{
				_ml0 = -Phi0;
			}
		}

		void Polyconic::EllipticalForward(array<double> ^lp, array<double> ^xy)
		{
			if (Math::Abs(lp[Phi]) <= TOL)
			{
				xy[X] = lp[Lambda];
				xy[Y] = -_ml0;
			}
			else
			{
				double sp = Math::Sin(lp[Phi]);
				double cp;
				double ms = Math::Abs(cp = Math::Cos(lp[Phi])) > TOL ? Proj::Msfn(sp, cp, Es) / sp : 0;
				xy[X] = ms * Math::Sin(lp[Lambda] *= sp);
				xy[Y] = (Proj::Mlfn(lp[Phi], sp, cp, _en) - _ml0) + ms * (1 - Math::Cos(lp[Lambda]));
			}
		}

		void Polyconic::SphericalForward(array<double> ^lp, array<double> ^xy)
		{
			if (Math::Abs(lp[Phi]) <= TOL)
			{
				xy[X] = lp[Lambda];
				xy[Y] = _ml0;
			}
			else
			{
				double cot = 1 / Math::Tan(lp[Phi]);
				double e;
				xy[X] = Math::Sin(e = lp[Lambda] * Math::Sin(lp[Phi])) * cot;
				xy[Y] = lp[Phi] - Phi0 + cot * (1 - Math::Cos(e));
			}
		}

		void Polyconic::EllipticalInverse(array<double> ^xy, array<double> ^lp)
		{
			xy[Y] += _ml0;
			if (Math::Abs(xy[Y]) <= TOL)
			{
				lp[Lambda] = xy[X];
				lp[Phi] = 0;
			}
			else
			{
				double c;
				int i;
				double r = xy[Y] * xy[Y] + xy[X] * xy[X];
				for (lp[Phi] = xy[Y], i = I_ITER; i > 0; --i)
				{
					double sp = Math::Sin(lp[Phi]);
					double cp;
					double s2ph = sp * (cp = Math::Cos(lp[Phi]));
					if (Math::Abs(cp) < ITOL)
					{
						throw gcnew ProjectionException(20);
					}
					double mlp;
					c = sp * (mlp = Math::Sqrt(1 - Es * sp * sp)) / cp;
					double ml = Proj::Mlfn(lp[Phi], sp, cp, _en);
					double mlb = ml * ml + r;
					mlp = OneEs / (mlp * mlp * mlp);
					double dPhi;
					lp[Phi] += (dPhi = (ml + ml + c * mlb - 2 * xy[Y] * (c * ml + 1)) / (Es * s2ph * (mlb - 2 * xy[Y] * ml) / c + 2 * (xy[Y] - ml) * (c * mlp - 1 / s2ph) - mlp - mlp));
					if (Math::Abs(dPhi) <= ITOL)
					{
						break;
					}
				}
				if (i == 0)
				{
					throw gcnew ProjectionException(20);
				}
				c = Math::Sin(lp[Phi]);
				lp[Lambda] = Math::Asin(xy[X] * Math::Tan(lp[Phi]) * Math::Sqrt(1 - Es * c * c)) / Math::Sin(lp[Phi]);
			}
		}

		void Polyconic::SphericalInverse(array<double> ^xy, array<double> ^lp)
		{
			if (Math::Abs(xy[Y] = Phi0 + xy[Y]) <= TOL)
			{
				lp[Lambda] = xy[X];
				lp[Phi] = 0;
			}
			else
			{
				lp[Phi] = xy[Y];
				double b = xy[X] * xy[X] + xy[Y] * xy[Y];
				int i = N_ITER;
				double dphi;
				do
				{
					double tp = Math::Tan(lp[Phi]);
					lp[Phi] -= (dphi = (xy[Y] * (lp[Phi] * tp + 1) - lp[Phi] - .5 * (lp[Phi] * lp[Phi] + b) * tp) / ((lp[Phi] - xy[Y]) / tp - 1));
				} while (Math.Abs(dphi) > CONV && --i > 0);
				if (i == 0)
				{
					throw gcnew ProjectionException(20);
				}
				lp[Lambda] = Math::Asin(xy[X] * Math::Tan(lp[Phi])) / Math::Sin(lp[Phi]);
			}
		}
	}
}
