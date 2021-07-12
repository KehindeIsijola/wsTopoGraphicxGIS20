#include "DictionarySet.h"
#include "HybridSet.h"

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Specialized;
namespace Iesi
{
	namespace Collections
	{

		Object ^DictionarySet::Placeholder::get()
		{
			return PlaceholderObject;
		}

		bool DictionarySet::Add(Object ^o)
		{
			if (InternalDictionary[o] != nullptr)
			{
				return false;
			}
			else
			{
				//The object we are adding is just a placeholder.  The thing we are
				//really concerned with is 'o', the key.
				InternalDictionary->Add(o, PlaceholderObject);
				return true;
			}
		}

		bool DictionarySet::AddAll(ICollection ^c)
		{
			bool changed = false;
			for each (Object ^o in c)
			{
				changed |= this->Add(o);
			}
			return changed;
		}

		void DictionarySet::Clear()
		{
			InternalDictionary->Clear();
		}

		bool DictionarySet::Contains(Object ^o)
		{
			return InternalDictionary[o] != nullptr;
		}

		bool DictionarySet::ContainsAll(ICollection ^c)
		{
			for each (Object ^o in c)
			{
				if (!this->Contains(o))
				{
					return false;
				}
			}
			return true;
		}

		bool DictionarySet::IsEmpty::get()
		{
			return InternalDictionary->Count == 0;
		}

		bool DictionarySet::Remove(Object ^o)
		{
			bool contained = this->Contains(o);
			if (contained)
			{
				InternalDictionary->Remove(o);
			}
			return contained;
		}

		bool DictionarySet::RemoveAll(ICollection ^c)
		{
			bool changed = false;
			for each (Object ^o in c)
			{
				changed |= this->Remove(o);
			}
			return changed;
		}

		bool DictionarySet::RetainAll(ICollection ^c)
		{
			//Put data from C into a set so we can use the Contains() method.
			Set ^cSet = gcnew HybridSet(c);

			//We are going to build a set of elements to remove.
			Set ^removeSet = gcnew HybridSet();

			for each (Object ^o in this)
			{
				//If C does not contain O, then we need to remove O from our
				//set.  We can't do this while iterating through our set, so
				//we put it into RemoveSet for later.
				if (!cSet->Contains(o))
				{
					removeSet->Add(o);
				}
			}

			return this->RemoveAll(removeSet);
		}

		void DictionarySet::CopyTo(Array ^array_Renamed, int index)
		{
			InternalDictionary->Keys->CopyTo(array_Renamed, index);
		}

		int DictionarySet::Count::get()
		{
			return InternalDictionary->Count;
		}

		bool DictionarySet::IsSynchronized::get()
		{
			return false;
		}

		Object ^DictionarySet::SyncRoot::get()
		{
			return InternalDictionary->SyncRoot;
		}

		IEnumerator ^DictionarySet::GetEnumerator()
		{
			return InternalDictionary->Keys->GetEnumerator();
		}
	}
}
