#include "Eckert6.h"
#include "../ProjectionInfo.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		Eckert6::Eckert6()
		{
			Proj4Name = "eck6";
			Name = "Eckert_VI";
		}

		void Eckert6::OnInit(ProjectionInfo ^projInfo)
		{
			M = 1;
			N = 2.570796326794896619231321691;
			Setup();
		}
	}
}
