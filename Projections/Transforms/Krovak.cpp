#include "Krovak.h"
#include "../ProjectionInfo.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		Krovak::Krovak()
		{
			Proj4Name = "krovak";
			Name = "Krovak";

		}

		void Krovak::OnForward(array<double> ^lp, array<double> ^xy)
		{
			/* calculate xy from lat/lon */

			/* Constants, identical to inverse transform function */
			constexpr double s45 = 0.785398163397448;
			constexpr double s90 = 2 * s45;
			double fi0 = Phi0;

			/* Ellipsoid is used as Parameter in for.c and inv.c, therefore a must 
			  be set to 1 here.
			  Ellipsoid Bessel 1841 a = 6377397.155m 1/f = 299.1528128,
			     e2=0.006674372230614;
			*/

			constexpr double a = 1;
			/* e2 = Es;*/
			/* 0.006674372230614; */
			constexpr double e2 = 0.006674372230614;
			double e = Math::Sqrt(e2);

			double alfa = Math::Sqrt(1 + (e2 * Math::Pow(Math::Cos(fi0), 4)) / (1 - e2));

			constexpr double uq = 1.04216856380474;
			double u0 = Math::Asin(Math::Sin(fi0) / alfa);
			double g = Math::Pow((1 + e * Math::Sin(fi0)) / (1 - e * Math::Sin(fi0)), alfa * e / 2);

			double k = Math::Tan(u0 / 2 + s45) / Math::Pow(Math::Tan(fi0 / 2 + s45), alfa) * g;

			double k1 = K0;
			double n0 = a * Math::Sqrt(1 - e2) / (1 - e2 * Math::Pow(Math::Sin(fi0), 2));
			constexpr double s0 = 1.37008346281555;
			double n = Math::Sin(s0);
			double ro0 = k1 * n0 / Math::Tan(s0);
			constexpr double ad = s90 - uq;

			/* Transformation */

			double gfi = Math::Pow(((1 + e * Math::Sin(lp[Phi])) / (1 - e * Math::Sin(lp[Phi]))), (alfa * e / 2));

			double u = 2 * (Math::Atan(k * Math::Pow(Math::Tan(lp[Phi] / 2 + s45), alfa) / gfi) - s45);

			double deltav = - lp[Lambda] * alfa;

			double s = Math::Asin(Math::Cos(ad) * Math::Sin(u) + Math::Sin(ad) * Math::Cos(u) * Math::Cos(deltav));
			double d = Math::Asin(Math::Cos(u) * Math::Sin(deltav) / Math::Cos(s));
			double eps = n * d;
			double ro = ro0 * Math::Pow(Math::Tan(s0 / 2 + s45), n) / Math::Pow(Math::Tan(s / 2 + s45), n);

			/* x and y are reverted! */
			xy[Y] = ro * Math::Cos(eps) / a;
			xy[X] = ro * Math::Sin(eps) / a;


			if (!_czech)
			{
				return;
			}
			xy[Y] *= -1.0;
			xy[X] *= -1.0;
		}

		void Krovak::OnInverse(array<double> ^xy, array<double> ^lp)
		{
			/* calculate lat/lon from xy */

			/* Constants, identisch wie in der Umkehrfunktion */

			constexpr double s45 = 0.785398163397448;
			constexpr double s90 = 2 * s45;
			double fi0 = Phi0;


			/* Ellipsoid is used as Parameter in for.c and inv.c, therefore a must 
			   be set to 1 here.
			   Ellipsoid Bessel 1841 a = 6377397.155m 1/f = 299.1528128,
			   e2=0.006674372230614;
			*/

			constexpr double a = 1;
			/* e2 = Es; */
			/* 0.006674372230614; */
			constexpr double e2 = 0.006674372230614;
			double e = Math::Sqrt(e2);

			double alfa = Math::Sqrt(1 + (e2 * Math::Pow(Math::Cos(fi0), 4)) / (1 - e2));
			constexpr double uq = 1.04216856380474;
			double u0 = Math::Asin(Math::Sin(fi0) / alfa);
			double g = Math::Pow((1 + e * Math::Sin(fi0)) / (1 - e * Math::Sin(fi0)), alfa * e / 2);

			double k = Math::Tan(u0 / 2 + s45) / Math::Pow(Math::Tan(fi0 / 2 + s45), alfa) * g;

			double k1 = K0;
			double n0 = a * Math::Sqrt(1 - e2) / (1 - e2 * Math::Pow(Math::Sin(fi0), 2));
			constexpr double s0 = 1.37008346281555;
			double n = Math::Sin(s0);
			double ro0 = k1 * n0 / Math::Tan(s0);
			constexpr double ad = s90 - uq;


			/* Transformation */
			/* revert y, x*/
			double xy0 = xy[X];
			xy[X] = xy[Y];
			xy[Y] = xy0;

			if (_czech)
			{
				xy[X] *= -1.0;
				xy[Y] *= -1.0;
			}

			double ro = Math::Sqrt(xy[X] * xy[X] + xy[Y] * xy[Y]);
			double eps = Math::Atan2(xy[Y], xy[X]);
			double d = eps / Math::Sin(s0);
			double s = 2 * (Math::Atan(Math::Pow(ro0 / ro, 1 / n) * Math::Tan(s0 / 2 + s45)) - s45);

			double u = Math::Asin(Math::Cos(ad) * Math::Sin(s) - Math::Sin(ad) * Math::Cos(s) * Math::Cos(d));
			double deltav = Math::Asin(Math::Cos(s) * Math::Sin(d) / Math::Cos(u));

			lp[Lambda] = Lam0 - deltav / alfa;

			/* ITERATION FOR lp[Phi] */
			double fi1 = u;

			int ok = 0;
			do
			{
				lp[Phi] = 2 * (Math::Atan(Math::Pow(k, -1 / alfa) * Math::Pow(Math::Tan(u / 2 + s45), 1 / alfa) * Math::Pow((1 + e * Math::Sin(fi1)) / (1 - e * Math::Sin(fi1)), e / 2)) - s45);

				if (Math::Abs(fi1 - lp[Phi]) < 0.000000000000001)
				{
					ok = 1;
				}
				fi1 = lp[Phi];
			} while (ok == 0);

			lp[Lambda] -= Lam0;

		}

		void Krovak::OnInit(ProjectionInfo ^projInfo)
		{

			/* read some Parameters,
			 * here Latitude Truescale */
			double ts = 0;
			if (projInfo->StandardParallel1.HasValue)
			{
				ts = projInfo->StandardParallel1.Value * Math::PI / 180;
			}
			_C_x = ts;

			/* we want Bessel as fixed ellipsoid */
			A = 6377397.155;
			E = Math::Sqrt(Es = 0.006674372230614);

			/* if latitude of projection center is not set, use 49d30'N */
			Phi0 = projInfo->LatitudeOfOrigin.HasValue ? projInfo->GetPhi0() : 0.863937979737193;


			/* if center long is not set use 42d30'E of Ferro - 17d40' for Ferro */
			/* that will correspond to using longitudes relative to greenwich    */
			/* as input and output, instead of lat/long relative to Ferro */
			Lam0 = projInfo->CentralMeridian.HasValue ? projInfo->GetLam0() : 0.7417649320975901 - 0.308341501185665;

			/* if scale not set default to 0.9999 */
			K0 = projInfo->CentralMeridian.HasValue ? projInfo->GetLam0() : 0.9999;

			if (!projInfo->Parameters->ContainsKey("czech"))
			{
				return;
			}
			int temp = projInfo->ParamI("czech");
			if (temp != 0)
			{
				_czech = true;
			}
		}
	}
}
