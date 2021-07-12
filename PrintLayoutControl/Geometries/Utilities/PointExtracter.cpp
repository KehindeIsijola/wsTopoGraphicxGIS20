using namespace System;

#include "PointExtracter.h"
#include "../IGeometry.h"
#include "../Point.h"

using namespace System::Collections;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{
		namespace Utilities
		{

			IList ^PointExtracter::GetPoints(IGeometry ^geom)
			{
				IList ^pts = gcnew ArrayList();
				geom->Apply(gcnew PointExtracter(pts));
				return pts;
			}

			PointExtracter::PointExtracter(IList ^pts)
			{
				_pts = pts;
			}

			void PointExtracter::Filter(IGeometry ^geom)
			{
				if (dynamic_cast<Point^>(geom) != nullptr)
				{
					_pts->Add(geom);
				}
			}
		}
	}
}
