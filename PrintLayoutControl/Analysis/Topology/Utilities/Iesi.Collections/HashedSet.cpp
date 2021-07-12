#include "HashedSet.h"

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Specialized;
namespace Iesi
{
	namespace Collections
	{

		HashedSet::HashedSet()
		{
			InternalDictionary = gcnew Hashtable();
		}

		HashedSet::HashedSet(ICollection ^initialValues) : HashedSet()
		{
			this->AddAll(initialValues);
		}
	}
}
