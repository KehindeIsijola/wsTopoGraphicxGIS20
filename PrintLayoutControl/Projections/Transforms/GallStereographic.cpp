#include "GallStereographic.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		GallStereographic::GallStereographic()
		{
			Proj4Name = "gall";
			Name = "Gall_Stereographic";
		}

		void GallStereographic::OnForward(array<double> ^lp, array<double> ^xy)
		{
			xy[X] = Xf * lp[Lambda];
			xy[Y] = Yf * Math::Tan(.5 * lp[Phi]);
		}

		void GallStereographic::OnInverse(array<double> ^xy, array<double> ^lp)
		{
			lp[Lambda] = Rxf * xy[X];
			lp[Phi] = 2 * Math::Atan(xy[Y] * Ryf);
		}
	}
}
