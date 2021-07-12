using namespace System;

#include "EllipticalTransform.h"

namespace TopoGraphicxGIS
{
	namespace Projections
	{

		void EllipticalTransform::OnForward(array<double> ^lp, array<double> ^xy)
		{
			if (IsElliptical)
			{
				EllipticalForward(lp, xy);
			}
			else
			{
				SphericalForward(lp, xy);
			}
		}

		void EllipticalTransform::EllipticalForward(array<double> ^lp, array<double> ^xy)
		{

		}

		void EllipticalTransform::SphericalForward(array<double> ^lp, array<double> ^xy)
		{

		}

		void EllipticalTransform::OnInverse(array<double> ^xy, array<double> ^lp)
		{
			if (IsElliptical)
			{
				EllipticalInverse(xy, lp);
			}
			else
			{
				SphericalInverse(xy, lp);
			}
		}

		void EllipticalTransform::EllipticalInverse(array<double> ^xy, array<double> ^lp)
		{

		}

		void EllipticalTransform::SphericalInverse(array<double> ^xy, array<double> ^lp)
		{

		}
	}
}
