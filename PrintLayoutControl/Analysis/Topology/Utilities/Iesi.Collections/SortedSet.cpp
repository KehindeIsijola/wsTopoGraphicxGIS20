#include "SortedSet.h"

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Specialized;
namespace Iesi
{
	namespace Collections
	{

		SortedSet::SortedSet()
		{
			InternalDictionary = gcnew SortedList();
		}

		SortedSet::SortedSet(IComparer ^comparer)
		{
			InternalDictionary = gcnew SortedList(comparer);
		}

		SortedSet::SortedSet(ICollection ^initialValues) : SortedSet()
		{
			this->AddAll(initialValues);
		}

		SortedSet::SortedSet(ICollection ^initialValues, IComparer ^comparer) : SortedSet(comparer)
		{
			this->AddAll(initialValues);
		}
	}
}
