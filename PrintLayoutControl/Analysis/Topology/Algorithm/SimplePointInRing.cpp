using namespace System;

#include "SimplePointInRing.h"
#include "CGAlgorithms.h"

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

				SimplePointInRing::SimplePointInRing(IBasicGeometry ^ring)
				{
					_pts = ring->Coordinates;
				}

				bool SimplePointInRing::IsInside(Coordinate ^pt)
				{
					return CGAlgorithms::IsPointInRing(pt, _pts);
				}
			}
		}
	}
}
