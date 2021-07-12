using namespace System;

#include "PolygonExtracter.h"
#include "../IGeometry.h"
#include "../Polygon.h"

using namespace System::Collections;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{
		namespace Utilities
		{

			IList ^PolygonExtracter::GetPolygons(IGeometry ^geom)
			{
				IList ^comps = gcnew ArrayList();
				geom->Apply(gcnew PolygonExtracter(comps));
				return comps;
			}

			PolygonExtracter::PolygonExtracter(IList ^comps)
			{
				_comps = comps;
			}

			void PolygonExtracter::Filter(IGeometry ^geom)
			{
				if (dynamic_cast<Polygon^>(geom) != nullptr)
				{
					_comps->Add(geom);
				}
			}
		}
	}
}
