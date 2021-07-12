#include "Loximuthal.h"
#include "../ProjectionInfo.h"
#include "../ProjectionException.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		Loximuthal::Loximuthal()
		{
			Proj4Name = "loxim";
			Name = "Loximuthal";

		}

		void Loximuthal::OnForward(array<double> ^lp, array<double> ^xy)
		{
			xy[Y] = lp[Phi] - _phi1;
			if (Math::Abs(xy[Y]) < EPS)
			{
				xy[X] = lp[Lambda] * _cosphi1;
			}
			else
			{
				xy[X] = FortPi + 0.5 * lp[Phi];
				if (Math::Abs(xy[X]) < EPS || Math::Abs(Math::Abs(xy[X]) - HalfPi) < EPS)
				{
					xy[X] = 0;
				}
				else
				{
					xy[X] = lp[Lambda] * xy[Y] / Math::Log(Math::Tan(xy[X]) / _tanphi1);
				}
			}
		}

		void Loximuthal::OnInverse(array<double> ^xy, array<double> ^lp)
		{
			lp[Phi] = xy[Y] + _phi1;
			if (Math::Abs(xy[Y]) < EPS)
			{
				lp[Lambda] = xy[X] / _cosphi1;
			}
			else if (Math::Abs(lp[Lambda] = FortPi + 0.5 * lp[Phi]) < EPS || Math::Abs(Math::Abs(lp[Lambda]) - HalfPi) < EPS)
			{
				lp[Lambda] = 0;
			}
			else
			{
				lp[Lambda] = xy[X] * Math::Log(Math::Tan(lp[Lambda]) / _tanphi1) / xy[Y];
			}
		}

		void Loximuthal::OnInit(ProjectionInfo ^projInfo)
		{
			if (projInfo->StandardParallel1.HasValue)
			{
				_phi1 = projInfo->GetPhi1();
				_cosphi1 = Math::Cos(_phi1);
				if (_cosphi1 < EPS)
				{
					throw gcnew ProjectionException(22);
				}

			}
			_tanphi1 = Math::Tan(FortPi + 0.5 * _phi1);
		}
	}
}
