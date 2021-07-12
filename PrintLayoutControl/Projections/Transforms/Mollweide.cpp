#include "Mollweide.h"
#include "Proj.h"
#include "../ProjectionInfo.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		Mollweide::Mollweide()
		{
			Proj4Name = "moll";
			Name = "Mollweide";
		}

		void Mollweide::OnForward(array<double> ^lp, array<double> ^xy)
		{
			int i;

			double k = _cP * Math::Sin(lp[Phi]);
			for (i = MaxIter; i > 0; --i)
			{
				double v;
				lp[Phi] -= v = (lp[Phi] + Math::Sin(lp[Phi]) - k) / (1 + Math::Cos(lp[Phi]));
				if (Math::Abs(v) < LoopTOL)
				{
					break;
				}
			}
			if (i == 0)
			{
				lp[Phi] = (lp[Phi] < 0) ? -HalfPi : HalfPi;
			}
			else
			{
				lp[Phi] *= 0.5;
			}
			xy[X] = _cX * lp[Lambda] * Math::Cos(lp[Phi]);
			xy[Y] = _cY * Math::Sin(lp[Phi]);
		}

		void Mollweide::OnInverse(array<double> ^xy, array<double> ^lp)
		{
			lp[Phi] = Proj::Aasin(xy[Y] / _cY);
			lp[Lambda] = xy[X] / (_cX * Math::Cos(lp[Phi]));
			lp[Phi] += lp[Phi];
			lp[Phi] = Proj::Aasin((lp[Phi] + Math::Sin(lp[Phi])) / _cP);
		}

		void Mollweide::OnInit(ProjectionInfo ^projInfo)
		{
			Setup(HalfPi);
		}

		void Mollweide::Setup(double p)
		{
			double p2 = p + p;
			Es = 0;
			double sp = Math::Sin(p);
			double r = Math::Sqrt(TwoPi * sp / (p2 + Math::Sin(p2)));
			_cX = 2 * r / Math::PI;
			_cY = r / sp;
			_cP = p2 + Math::Sin(p2);
		}

		double Mollweide::Cx::get()
		{
			return _cX;
		}

		void Mollweide::Cx::set(double value)
		{
			_cX = value;
		}

		double Mollweide::Cy::get()
		{
			return _cY;
		}

		void Mollweide::Cy::set(double value)
		{
			_cY = value;
		}

		double Mollweide::Cp::get()
		{
			return _cP;
		}

		void Mollweide::Cp::set(double value)
		{
			_cP = value;
		}
	}
}
