#include "ItemBoundable.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Index
			{
				namespace Strtree
				{

					ItemBoundable::ItemBoundable(Object ^bounds, Object ^item)
					{
						this->bounds = bounds;
						this->item = item;
					}

					Object ^ItemBoundable::Bounds::get()
					{
						return bounds;
					}

					Object ^ItemBoundable::Item::get()
					{
						return item;
					}
				}
			}
		}
	}
}
