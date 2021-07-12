#include "GoodeHomolosine.h"
#include "Sinusoidal.h"
#include "Mollweide.h"
#include "../ProjectionInfo.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		GoodeHomolosine::GoodeHomolosine()
		{
			Proj4Name = "goode";
			Name = "Goode_Homolosine";
		}

		void GoodeHomolosine::OnForward(array<double> ^lp, array<double> ^xy)
		{
			if (Math::Abs(lp[Phi]) <= PHI_LIM)
			{
				xy = _sinu->Forward(lp);
			}
			else
			{
				xy = _moll->Forward(lp);
				xy[Y] -= lp[Phi] >= 0 ? Y_COR : -Y_COR;
			}
		}

		void GoodeHomolosine::OnInverse(array<double> ^xy, array<double> ^lp)
		{
			if (Math::Abs(xy[Y]) <= PHI_LIM)
			{
				lp = _sinu->Inverse(xy);
			}
			else
			{
				xy[Y] += xy[Y] >= 0 ? Y_COR : -Y_COR;
				lp = _moll->Inverse(xy);
			}
		}

		void GoodeHomolosine::OnInit(ProjectionInfo ^projInfo)
		{
			_moll = gcnew Mollweide();
			_moll->Init(projInfo);
			_sinu = gcnew Sinusoidal();
			_sinu->Init(projInfo);
		}
	}
}
