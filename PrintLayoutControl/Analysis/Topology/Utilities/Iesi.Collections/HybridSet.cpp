#include "HybridSet.h"

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Specialized;
namespace Iesi
{
	namespace Collections
	{

		HybridSet::HybridSet()
		{
			InternalDictionary = gcnew HybridDictionary();
		}

		HybridSet::HybridSet(ICollection ^initialValues) : HybridSet()
		{
			this->AddAll(initialValues);
		}
	}
}
