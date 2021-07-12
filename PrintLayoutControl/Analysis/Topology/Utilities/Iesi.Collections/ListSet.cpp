#include "ListSet.h"

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Specialized;
namespace Iesi
{
	namespace Collections
	{

		ListSet::ListSet()
		{
			InternalDictionary = gcnew ListDictionary();
		}

		ListSet::ListSet(ICollection ^initialValues) : ListSet()
		{
			this->AddAll(initialValues);
		}
	}
}
