#include "ConnectedElementPointFilter.h"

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

					IList ^ConnectedElementPointFilter::GetCoordinates(Geometry ^geom)
					{
						IList ^pts = gcnew ArrayList();
						geom->Apply(gcnew ConnectedElementPointFilter(pts));
						return pts;
					}

					ConnectedElementPointFilter::ConnectedElementPointFilter(IList ^pts)
					{
						this->pts = pts;
					}

					void ConnectedElementPointFilter::Filter(IGeometry ^geom)
					{
						if (dynamic_cast<Point^>(geom) != nullptr || dynamic_cast<LineString^>(geom) != nullptr || dynamic_cast<Polygon^>(geom) != nullptr)
						{
							pts->Add(geom->Coordinate);
						}
					}
				}
			}
		}
	}
}
