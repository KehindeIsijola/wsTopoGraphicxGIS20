#include "GeostationarySatellite.h"
#include "../ProjectionException.h"
#include "Proj.h"
#include "../ProjectionInfo.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		GeostationarySatellite::GeostationarySatellite()
		{
			Name = "Geostationary_Satellite";
			Proj4Name = "geos";
		}

		void GeostationarySatellite::SphericalForward(array<double> ^lp, array<double> ^xy)
		{
			/* Calculation of the three components of the vector from satellite to
			    ** position on earth surface (lon,lat).*/
			double tmp = Math::Cos(lp[Phi]);
			double vx = Math::Cos(lp[Lambda]) * tmp;
			double vy = Math::Sin(lp[Lambda]) * tmp;
			double vz = Math::Sin(lp[Phi]);

			/* Check visibility.*/
			if (((_radiusG - vx) * vx - vy * vy - vz * vz) < 0)
			{
				throw gcnew ProjectionException(20);
			}

			/* Calculation based on view angles from satellite.*/
			tmp = _radiusG - vx;
			xy[X] = _radiusG1 * Math::Atan(vy / tmp);
			xy[Y] = _radiusG1 * Math::Atan(vz / Proj::Hypot(vy, tmp));
		}

		void GeostationarySatellite::EllipticalForward(array<double> ^lp, array<double> ^xy)
		{
			/* Calculation of geocentric latitude. */
			lp[Phi] = Math::Atan(_radiusP2 * Math::Tan(lp[Phi]));

			/* Calculation of the three components of the vector from satellite to
			    ** position on earth surface (lon,lat).*/
			double r = (_radiusP) / Proj::Hypot(_radiusP * Math::Cos(lp[Phi]), Math::Sin(lp[Phi]));
			double vx = r * Math::Cos(lp[Lambda]) * Math::Cos(lp[Phi]);
			double vy = r * Math::Sin(lp[Lambda]) * Math::Cos(lp[Phi]);
			double vz = r * Math::Sin(lp[Phi]);

			 /* Check visibility. */
			if (((_radiusG - vx) * vx - vy * vy - vz * vz * _radiusPInv2) < 0)
			{
				throw gcnew ProjectionException(20);
			}

			/* Calculation based on view angles from satellite. */
			double tmp = _radiusG - vx;
			xy[X] = _radiusG1 * Math::Atan(vy / tmp);
			xy[Y] = _radiusG1 * Math::Atan(vz / Proj::Hypot(vy, tmp));
		}

		void GeostationarySatellite::SphericalInverse(array<double> ^xy, array<double> ^lp)
		{
			double det;

			/* Setting three components of vector from satellite to position.*/
			double vx = -1.0;
			double vy = Math::Tan(xy[X] / (_radiusG - 1.0));
			double vz = Math::Tan(xy[Y] / (_radiusG - 1.0)) * Math::Sqrt(1.0 + vy * vy);

			/* Calculation of terms in cubic equation and determinant.*/
			double a = vy * vy + vz * vz + vx * vx;
			double b = 2 * _radiusG * vx;
			if ((det = (b * b) - 4 * a * _c) < 0)
			{
				throw gcnew ProjectionException(20);
			}

			/* Calculation of three components of vector from satellite to position.*/
			double k = (-b - Math::Sqrt(det)) / (2 * a);
			vx = _radiusG + k * vx;
			vy *= k;
			vz *= k;

			/* Calculation of longitude and latitude.*/
			lp[Lambda] = Math::Atan2(vy, vx);
			lp[Phi] = Math::Atan(vz * Math::Cos(lp[Lambda]) / vx);

		}

		void GeostationarySatellite::EllipticalInverse(array<double> ^xy, array<double> ^lp)
		{
			double det;

			/* Setting three components of vector from satellite to position.*/
			double vx = -1.0;
			double vy = Math::Tan(xy[X] / _radiusG1);
			double vz = Math::Tan(xy[Y] / _radiusG1) * Proj::Hypot(1.0, vy);

			/* Calculation of terms in cubic equation and determinant.*/
			double a = vz / _radiusP;
			a = vy * vy + a * a + vx * vx;
			double b = 2 * _radiusG * vx;
			if ((det = (b * b) - 4 * a * _c) < 0)
			{
				throw gcnew ProjectionException(20);
			}

			/* Calculation of three components of vector from satellite to position.*/
			double k = (-b - Math::Sqrt(det)) / (2 * a);
			vx = _radiusG + k * vx;
			vy *= k;
			vz *= k;

			/* Calculation of longitude and latitude.*/
			lp[Lambda] = Math::Atan2(vy, vx);
			lp[Phi] = Math::Atan(vz * Math::Cos(lp[Lambda]) / vx);
			lp[Phi] = Math::Atan(_radiusPInv2 * Math::Tan(lp[Phi]));
		}

		void GeostationarySatellite::OnInit(ProjectionInfo ^projInfo)
		{
			if ((_h = projInfo->ParamD("h")) <= 0)
			{
				throw gcnew ProjectionException(-30);
			}
			if (Phi0 == 0)
			{
				throw gcnew ProjectionException(-46);
			}
			_radiusG = 1 + (_radiusG1 = _h / A);
			_c = _radiusG * _radiusG - 1.0;
			if (IsElliptical)
			{
				_radiusP = Math::Sqrt(OneEs);
				_radiusP2 = OneEs;
				_radiusPInv2 = ROneEs;

			}
			else
			{
				_radiusP = _radiusP2 = _radiusPInv2 = 1.0;

			}
		}
	}
}
