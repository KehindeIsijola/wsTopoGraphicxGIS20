#include "CentroidPoint.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Algorithm
			{

				CentroidPoint::CentroidPoint()
				{
				}

				void CentroidPoint::Add(IGeometry ^geom)
				{
					if (dynamic_cast<IPoint^>(geom) != nullptr)
					{
						Add(geom);
					}

					else if (dynamic_cast<IGeometryCollection^>(geom) != nullptr)
					{
						IGeometryCollection ^gc = safe_cast<IGeometryCollection^>(geom);
						for each (IGeometry ^geometry in gc->Geometries)
						{
							Add(geometry);
						}
					}
				}

				void CentroidPoint::Add(Coordinate ^pt)
				{
					ptCount += 1;
					centSum->X += pt->X;
					centSum->Y += pt->Y;
				}

				Coordinate ^CentroidPoint::Centroid::get()
				{
					Coordinate ^cent = gcnew Coordinate();
					cent->X = centSum->X / ptCount;
					cent->Y = centSum->Y / ptCount;
					return cent;
				}
			}
		}
	}
}
