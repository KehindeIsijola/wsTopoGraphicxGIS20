#include "RelateNodeFactory.h"
#include "EdgeEndBundleStar.h"
#include "RelateNode.h"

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
				namespace Relate
				{

					Node ^RelateNodeFactory::CreateNode(Coordinate ^coord)
					{
						return gcnew RelateNode(coord, gcnew EdgeEndBundleStar());
					}
				}
			}
		}
	}
}
