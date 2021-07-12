#include "ChangedObjectEventArgs.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		ChangedObjectEventArgs::ChangedObjectEventArgs(Object ^changedItem)
		{
			_item = changedItem;
		}

		Object ^ChangedObjectEventArgs::Item::get()
		{
			return _item;
		}
	}
}
