#include "Proj.h"
#include "../ProjectionException.h"
#include "../MeridionalDistance.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		double Proj::Aasin(double v)
		{
			double av;
			if ((av = Math::Abs(v)) >= 1)
			{
				if (av < OneTol)
				{
					throw gcnew ProjectionException(19);
				}
				return v < 0 ? -Math::PI / 2 : Math::PI / 2;
			}
			return Math::Asin(v);
		}

		double Proj::Aacos(double v)
		{
			double av;
			if ((av = Math::Abs(v)) >= 1)
			{
				if (av < OneTol)
				{
					throw gcnew ProjectionException(19);
				}
				return v < 0 ? Math::PI : 0;
			}
			return Math::Acos(v);
		}

		double Proj::Asqrt(double v)
		{
			 return ((v <= 0) ? 0 : Math::Sqrt(v));
		}

		double Proj::Aatan2(double n, double d)
		{
			return ((Math::Abs(n) < Atol && Math::Abs(d) < Atol) ? 0 : Math::Atan2(n, d));
		}

		double Proj::Hypot(double x, double y)
		{
			return Math::Sqrt(x * x + y * y);
		}

		double Proj::Adjlon(double lon)
		{
			if (Math::Abs(lon) <= Math::PI)
			{
				return (lon);
			}
			lon += Math::PI; // adjust to 0..2pi rad
			lon -= 2 * Math::PI * Math::Floor(lon / (2 * Math::PI)); // remove integral # of 'revolutions'
			lon -= Math::PI; // adjust back to -pi..pi rad
			return (lon);
		}

		array<double> ^Proj::Authset(double es)
		{
			constexpr double p00 = .33333333333333333333;
			constexpr double p01 = .17222222222222222222;
			constexpr double p02 = .10257936507936507936;
			constexpr double p10 = .06388888888888888888;
			constexpr double p11 = .06640211640211640211;
			constexpr double p20 = .01641501294219154443;
			constexpr int apaSize = 3;
			array<double> ^apa = gcnew array<double>(apaSize);
			apa[0] = es * p00;
			double t = es * es;
			apa[0] += t * p01;
			apa[1] = t * p10;
			t *= es;
			apa[0] += t * p02;
			apa[1] += t * p11;
			apa[2] = t * p20;
			return apa;
		}

		double Proj::AuthLat(double beta, array<double> ^apa)
		{
			double t = beta + beta;
			return (beta + apa[0] * Math::Sin(t) + apa[1] * Math::Sin(t + t) + apa[2] * Math::Sin(t + t + t));
		}

		array<double> ^Proj::Enfn(double es)
		{
			return MeridionalDistance::GetEN(es);
		}

		double Proj::Mlfn(double phi, double sphi, double cphi, array<double> ^en)
		{
			return MeridionalDistance::MeridionalLength(phi, sphi, cphi, en);
		}

		double Proj::InvMlfn(double arg, double es, array<double> ^en)
		{
			return MeridionalDistance::AngularDistance(arg, es, en);
		}

		double Proj::Qsfn(double sinphi, double e, double oneEs)
		{
			if (e >= 1E-7)
			{
				double con = e * sinphi;
				return (oneEs * (sinphi / (1 - con * con) - (.5 / e) * Math::Log((1 - con) / (1 + con))));
			}
			return sinphi + sinphi;
		}

		double Proj::Tsfn(double phi, double sinphi, double e)
		{
			sinphi *= e;
			double result = (Math::Tan(.5 * (Math::PI / 2 - phi))) / Math::Pow((1 - sinphi) / (1 + sinphi), .5 * e);
			return result;
		}

		double Proj::Msfn(double sinphi, double cosphi, double es)
		{
			return (cosphi / Math::Sqrt(1 - es * sinphi * sinphi));
		}

		double Proj::Phi2(double ts, double e)
		{
			double dphi;
			constexpr double tol = 1E-10;
			double eccnth = .5 * e;
			double phi = Math::PI / 2 - 2 * Math::Atan(ts);
			int i = 15;
			do
			{
				double con = e * Math::Sin(phi);
				dphi = Math::PI / 2 - 2 * Math::Atan(ts * Math::Pow((1 - con) / (1 + con), eccnth)) - phi;
				phi += dphi;
			} while ((Math.Abs(dphi) > tol) && (--i > 0));
			if (i <= 0)
			{
				throw gcnew ProjectionException(18);
			}
			return phi;
		}

		array<double> ^Proj::Zpoly1(array<double> ^z, array<array<double>^> ^c, int n)
		{
			double t;
			array<double> ^a = c[n];
			while (n-- > 0)
			{
				a[R] = c[n][R] + z[R] * (t = a[R]) - z[I] * a[I];
				a[I] = c[n][I] + z[R] * a[I] + z[I] * t;
			}
			a[R] = z[R] * (t = a[R]) - z[I] * a[I];
			a[I] = z[R] * a[I] + z[I] * t;
			return a;
		}

		array<double> ^Proj::Zpolyd1(array<double> ^z, array<array<double>^> ^c, int n, [System::Runtime::InteropServices::Out] array<double> ^%der)
		{
			double t;
			array<double> ^b = gcnew array<double>(2);
			bool first = true;
			array<double> ^a = c[n];
			while (n-- > 0)
			{
				if (first)
				{
					first = false;
					b = a;
				}
				else
				{
					b[R] = a[R] + z[R] * (t = b[R]) - z[I] * b[I];
					b[I] = a[I] + z[R] * b[I] + z[I] * t;
				}
				a[R] = c[n][R] + z[R] * (t = a[R]) - z[I] * a[I];
				a[I] = c[n][I] + z[R] * a[I] + z[I] * t;
			}
			b[R] = a[R] + z[R] * (t = b[R]) - z[I] * b[I];
			b[I] = a[I] + z[R] * b[I] + z[I] * t;
			a[R] = z[R] * (t = a[R]) - z[I] * z[I];
			a[I] = z[R] * a[I] + z[I] * t;
			der = b;
			return a;
		}
	}
}
