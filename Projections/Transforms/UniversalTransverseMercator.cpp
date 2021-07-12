#include "UniversalTransverseMercator.h"
#include "../ProjectionInfo.h"
#include "../ProjectionException.h"
#include "Proj.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Projections
	{

		UniversalTransverseMercator::UniversalTransverseMercator()
		{
			Proj4Name = "utm";
		}

		void UniversalTransverseMercator::OnInit(ProjectionInfo ^projInfo)
		{
			if (projInfo->IsSouth)
			{
				Y0 = 10000000;
				X0 = 500000;
				int zone;
				if (projInfo->Zone.HasValue)
				{
					zone = projInfo->Zone.Value;
					if (zone <= 0 || zone > 60)
					{
						throw gcnew ProjectionException(35);
					}
					zone -= 1;
				}
				else
				{
					zone = safe_cast<int>(Math::Floor((Proj::Adjlon(Lam0) + Math::PI) * 30 / Math::PI));
					if (zone < 0)
					{
						zone = 0;
					}
					if (zone >= 60)
					{
						zone = 59;
					}

				}
				Lam0 = (zone + .5) * Math::PI / 30 - Math::PI;
				K0 = 0.9996;
				Phi0 = 0;
			}

			TransverseMercator::OnInit(projInfo);
		}
	}
}
