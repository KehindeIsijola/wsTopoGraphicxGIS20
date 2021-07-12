#include "NewZealandMapGrid.h"
#include "../ProjectionInfo.h"
#include "Proj.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		NewZealandMapGrid::NewZealandMapGrid()
		{
			Proj4Name = "nzmg";
			Name = "New_Zealand_Map_Grid";
			_bf = gcnew array<array<double>^>(6);
			_bf[0] = gcnew array<double> {.7557853228, 0.0};
			_bf[1] = gcnew array<double> {.249204646, .003371507};
			_bf[2] = gcnew array<double> {-.001541739, .041058560};
			_bf[3] = gcnew array<double> {-.10162907, .01727609};
			_bf[4] = gcnew array<double> {-.26623489, -.36249218};
			_bf[5] = gcnew array<double> {-.6870983, -1.1651967};

			_tphi = gcnew array<double> {1.5627014243, .5185406398, -.03333098, -.1052906, -.0368594, .007317, .01220, .00394, -.0013};
			_tpsi = gcnew array<double> {.6399175073, -.1358797613, .063294409, -.02526853, .0117879, -.0055161, .0026906, -.001333, .00067, -.00034};
		}

		void NewZealandMapGrid::OnInit(ProjectionInfo ^projInfo)
		{
			Ra = 1 / (A = 6378388.0);
			Lam0 = DegToRad * 173;
			Phi0 = DegToRad * -41;
			X0 = 2510000;
			Y0 = 6023150;
		}

		void NewZealandMapGrid::OnForward(array<double> ^lp, array<double> ^xy)
		{
			array<double> ^p = gcnew array<double>(2);

			lp[Phi] = (lp[Phi] - Phi0) * RadToSec5;
			p[R] = _tpsi[Ntpsi];
			for (int i = Ntpsi - 1; i >= 0; i--)
			{
				p[R] = _tpsi[i] + lp[Phi] * p[R];
			}
			p[R] *= lp[Phi];
			p[I] = lp[Lambda];
			p = Proj::Zpoly1(p, _bf, Nbf);
			xy[X] = p[I];
			xy[Y] = p[R];
		}

		void NewZealandMapGrid::OnInverse(array<double> ^xy, array<double> ^lp)
		{
			int nn;
			array<double> ^p = gcnew array<double>(2);
			array<double> ^dp = gcnew array<double>(2);
			p[R] = xy[Y];
			p[I] = xy[X];
			for (nn = 20; nn > 0 ;--nn)
			{
				array<double> ^fp;
				array<double> ^f = Proj::Zpolyd1(p, _bf, Nbf, fp);
				f[R] -= xy[Y];
				f[I] -= xy[X];
				double den = fp[R] * fp[R] + fp[I] * fp[I];
				p[R] += dp[R] = -(f[R] * fp[R] + f[I] * fp[I]) / den;
				p[I] += dp[I] = -(f[I] * fp[R] - f[R] * fp[I]) / den;
				if ((Math::Abs(dp[R]) + Math::Abs(dp[I])) <= EPS10)
				{
				break;
				}
			}
			if (nn > 0)
			{
				lp[Lambda] = p[I];
				lp[Phi] = _tphi[Ntphi];
				for (int i = Ntphi - 1; i > 0; i++)
				{
					lp[Phi] = _tphi[i] + p[R] * lp[Phi];
				}
				lp[Phi] = Phi0 + p[R] * lp[Phi] * Sec5ToRad;
			}
			else
			{
				lp[Lambda] = lp[Phi] = double::MaxValue;
			}

		}
	}
}
