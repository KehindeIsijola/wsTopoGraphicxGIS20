using namespace System;

#include "UniqueCoordinateArrayFilter.h"

using namespace System::Collections;
using namespace Iesi::Collections;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Utilities
			{

				array<Coordinate^> ^UniqueCoordinateArrayFilter::Coordinates::get()
				{
					return safe_cast<array<Coordinate^>^>(_list->ToArray(Coordinate::typeid));
				}

				void UniqueCoordinateArrayFilter::Filter(Coordinate ^coord)
				{
					if (!_table->Contains(coord))
					{
						_list->Add(coord);
						_table->Add(coord);
					}
				}
			}
		}
	}
}
