using namespace System;

#include "Wagner5.h"
#include "../ProjectionInfo.h"

namespace TopoGraphicxGIS
{
	namespace Projections
	{

		Wagner5::Wagner5()
		{
			Proj4Name = "wag5";
			Name = "Wagner_V";
		}

		void Wagner5::OnInit(ProjectionInfo ^projInfo)
		{
			Cx = 0.90977;
			Cy = 1.65014;
			Cp = 3.00896;
		}
	}
}
