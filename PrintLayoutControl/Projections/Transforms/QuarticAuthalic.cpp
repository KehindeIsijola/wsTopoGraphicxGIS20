#include "QuarticAuthalic.h"
#include "Proj.h"
#include "../ProjectionInfo.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		QuarticAuthalic::QuarticAuthalic()
		{
			Proj4Name = "qua_aut";
			Name = "Quartic_Authalic";

		}

		void QuarticAuthalic::OnForward(array<double> ^lp, array<double> ^xy)
		{
			xy[X] = _cX * lp[Lambda] * Math::Cos(lp[Phi]);
			xy[Y] = _cY;
			lp[Phi] *= _cP;
			double c = Math::Cos(lp[Phi]);
			if (_tanMode)
			{
				xy[X] *= c * c;
				xy[Y] *= Math::Tan(lp[Phi]);
			}
			else
			{
				xy[X] /= c;
				xy[Y] *= Math::Sin(lp[Phi]);
			}
		}

		void QuarticAuthalic::OnInverse(array<double> ^xy, array<double> ^lp)
		{
			xy[Y] /= _cY;
			double c = Math::Cos(lp[Phi] = _tanMode ? Math::Atan(xy[Y]) : Proj::Aasin(xy[Y]));
			lp[Phi] /= _cP;
			lp[Lambda] = xy[X] / (_cX * Math::Cos(lp[Phi] /= _cP));
			if (_tanMode)
			{
				lp[Lambda] /= c * c;
			}
			else
			{
				lp[Lambda] *= c;
			}
		}

		void QuarticAuthalic::OnInit(ProjectionInfo ^projInfo)
		{
			Setup(2, 2, false);
		}

		void QuarticAuthalic::Setup(double p, double q, bool mode)
		{
			_cX = q / p;
			_cY = p;
			_cP = 1 / q;
			_tanMode = mode;
		}
	}
}
