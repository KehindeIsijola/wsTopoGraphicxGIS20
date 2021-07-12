using namespace System;

#include "Kavraisky5.h"
#include "../ProjectionInfo.h"

namespace TopoGraphicxGIS
{
	namespace Projections
	{

		Kavraisky5::Kavraisky5()
		{
			Proj4Name = "kav5";
			Name = "Kavraisky_V";
		}

		void Kavraisky5::OnInit(ProjectionInfo ^projInfo)
		{
			Setup(1.50488, 1.35439, false);
		}
	}
}
