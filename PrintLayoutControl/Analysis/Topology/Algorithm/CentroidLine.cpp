using namespace System;

#include "CentroidLine.h"

using namespace System::Collections::Generic;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Algorithm
			{

				void CentroidLine::Add(IGeometry ^geom)
				{
					if (dynamic_cast<LineString^>(geom) != nullptr)
					{
						Add(geom->Coordinates);
					}

					else if (dynamic_cast<GeometryCollection^>(geom) != nullptr)
					{
						GeometryCollection ^gc = safe_cast<GeometryCollection^>(geom);
						for each (Geometry ^geometry in gc->Geometries)
						{
							Add(geometry);
						}
					}
				}

				Coordinate ^CentroidLine::Centroid::get()
				{
					Coordinate ^cent = gcnew Coordinate();
					cent->X = _centSum->X / _totalLength;
					cent->Y = _centSum->Y / _totalLength;
					return cent;
				}

				void CentroidLine::Add(IList<Coordinate^> ^pts)
				{
					for (int i = 0; i < pts->Count - 1; i++)
					{

						double segmentLen = pts[i]->Distance(pts[i + 1]);
						_totalLength += segmentLen;

						double midx = (pts[i]->X + pts[i + 1]->X) / 2;
						_centSum->X += segmentLen * midx;
						double midy = (pts[i]->Y + pts[i + 1]->Y) / 2;
						_centSum->Y += segmentLen * midy;
					}
				}
			}
		}
	}
}
