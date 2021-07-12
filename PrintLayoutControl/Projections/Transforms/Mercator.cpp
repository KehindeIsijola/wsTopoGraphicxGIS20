#include "Mercator.h"
#include "../ProjectionException.h"
#include "Proj.h"
#include "../ProjectionInfo.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		Mercator::Mercator()
		{
			Proj4Name = "merc";
			Name = "Mercator";
		}

		void Mercator::EllipticalForward(array<double> ^lp, array<double> ^xy)
		{
			if (Math::Abs(Math::Abs(lp[Phi]) - HalfPi) <= EPS10)
			{
				throw gcnew ProjectionException(20);
			}
			xy[X] = K0 * lp[Lambda];
			xy[Y] = -K0 * Math::Log(Proj::Tsfn(lp[Phi], Math::Sin(lp[Phi]), E));
		}

		void Mercator::SphericalForward(array<double> ^lp, array<double> ^xy)
		{
			if (Math::Abs(Math::Abs(lp[Phi]) - HalfPi) <= EPS10)
			{
				throw gcnew ProjectionException(20);
			}
			xy[X] = K0 * lp[Lambda];
			xy[Y] = K0 * Math::Log(Math::Tan(FortPi + .5 * lp[Phi]));
		}

		void Mercator::EllipticalInverse(array<double> ^xy, array<double> ^lp)
		{
			if ((lp[Phi] = Proj::Phi2(Math::Exp(-xy[Y] / K0), E)) == double::MaxValue)
			{
				throw gcnew ProjectionException(20);
			}
			lp[Lambda] = xy[X] / K0;
		}

		void Mercator::SphericalInverse(array<double> ^xy, array<double> ^lp)
		{
			lp[Phi] = HalfPi - 2 * Math::Atan(Math::Exp(-xy[Y] / K0));
			lp[Lambda] = xy[X] / K0;
		}

		void Mercator::OnInit(ProjectionInfo ^projInfo)
		{
			double phits = 0.0;
			bool isPhits = false;
			if (projInfo->StandardParallel1.HasValue)
			{
				isPhits = true;
				phits = projInfo->GetPhi1();
				if (phits >= HalfPi)
				{
					throw gcnew ProjectionException(-24);
				}
			}


			if (IsElliptical)
			{ // ellipsoid
				if (isPhits)
				{
					K0 = Proj::Msfn(Math::Sin(phits), Math::Cos(phits), Es);
				}
			}
			else
			{ // sphere
				if (isPhits)
				{
					K0 = Math::Cos(phits);
				}
			}
		}
	}
}
