#include "Foucaut.h"
#include "../ProjectionInfo.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		Foucaut::Foucaut()
		{
			Proj4Name = "fouc";
			Name = "Foucaut";
		}

		void Foucaut::OnInit(ProjectionInfo ^projInfo)
		{
			Setup(2, 2, true);
		}
	}
}
