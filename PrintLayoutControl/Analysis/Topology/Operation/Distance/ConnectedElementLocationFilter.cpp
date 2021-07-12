#include "ConnectedElementLocationFilter.h"
#include "GeometryLocation.h"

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
			namespace Operation
			{
				namespace Distance
				{

					IList ^ConnectedElementLocationFilter::GetLocations(IGeometry ^geom)
					{
						IList ^locations = gcnew ArrayList();
						geom->Apply(gcnew ConnectedElementLocationFilter(locations));
						return locations;
					}

					ConnectedElementLocationFilter::ConnectedElementLocationFilter(IList ^locations)
					{
						this->locations = locations;
					}

					void ConnectedElementLocationFilter::Filter(IGeometry ^geom)
					{
						if (dynamic_cast<Point^>(geom) != nullptr || dynamic_cast<LineString^>(geom) != nullptr || dynamic_cast<Polygon^>(geom) != nullptr)
						{
							locations->Add(gcnew GeometryLocation(geom, 0, geom->Coordinate));
						}
					}
				}
			}
		}
	}
}
