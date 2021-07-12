#include "OverlayNodeFactory.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace MapWindow::GeometriesGraph;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Overlay
				{

					Node ^OverlayNodeFactory::CreateNode(Coordinate ^coord)
					{
						return gcnew Node(coord, gcnew DirectedEdgeStar());
					}
				}
			}
		}
	}
}
