#include "NodeFactory.h"
#include "Node.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace GeometriesGraph
	{

		Node ^NodeFactory::CreateNode(Coordinate ^coord)
		{
			return gcnew Node(coord, nullptr);
		}
	}
}
