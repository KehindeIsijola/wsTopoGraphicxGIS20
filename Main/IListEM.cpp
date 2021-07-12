using namespace System;

#include "IListEM.h"

using namespace System::Collections::Generic;
namespace TopoGraphicxGIS
{
	namespace Main
	{

generic<typename T>
		bool IListEM::IncreaseIndex(IList<T> ^self, T item)
		{
			int index = self->IndexOf(item);
			if (index == -1)
			{
				return false;
			}
			if (index == self->Count - 1)
			{
				return false;
			}
			self->RemoveAt(index);
			self->Insert(index + 1, item);
			return true;
		}

generic<typename T>
		bool IListEM::DecreaseIndex(IList<T> ^self, T item)
		{
			int index = self->IndexOf(item);
			if (index == -1)
			{
				return false;
			}
			if (index == 0)
			{
				return false;
			}
			self->RemoveAt(index);
			self->Insert(index - 1, item);
			return true;
		}
	}
}
