#include "Wagner4.h"
#include "../ProjectionInfo.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		Wagner4::Wagner4()
		{
			Proj4Name = "wag4";
			Name = "Wagner_IV";
		}

		void Wagner4::OnInit(ProjectionInfo ^projInfo)
		{
			Setup(Math::PI / 3);
		}
	}
}
