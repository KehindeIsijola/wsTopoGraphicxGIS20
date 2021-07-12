#pragma once

#include "../ISet.h"
#include "ISet.h"
#include "EnumeratorWrapper.h"
#include "../Set.h"
#include "Set.h"
#include "../HashedSet.h"
#include "HashedSet.h"

//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The basic module for MapWindow version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/  Alternately, you can access an earlier version of this content from
// the Net Topology Suite, which is protected by the GNU Lesser Public License
// http://www.gnu.org/licenses/lgpl.html and the sourcecode for the Net Topology Suite
// can be obtained here: http://sourceforge.net/projects/nts.
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from the Net Topology Suite
//
// The Initial Developer to integrate this code into MapWindow 6.0 is Ted Dunsford.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Collections::Generic;
using namespace System::Collections;
using namespace System::Text;

namespace Iesi
{
	namespace Collections
	{
		namespace Generic
		{
			/// <summary>
			/// A wrapper that can wrap a ISet as a generic ISet&lt;T&gt; 
			/// </summary>
			/// <typeparam name="T"></typeparam>
			/// <remarks>
			/// In most operations, there is no copying of collections. The wrapper just delegate the function to the wrapped.
			/// The following functions' implementation may involve collection copying:
			/// Union, Intersect, Minus, ExclusiveOr, ContainsAll, AddAll, RemoveAll, RetainAll
			/// </remarks>
			/// <exception cref="InvalidCastException">
			/// If the wrapped has any item that is not of Type T, InvalidCastException could be thrown at any time
			/// </exception>
			generic<typename T>
			public ref class SetWrapper sealed : ISet<T>
			{
			private:
				ISet ^innerSet;


				SetWrapper()
				{
				}

				/// <summary>
				/// Sets the Wrapper
				/// </summary>
				/// <param name="toWrap"></param>
			public:
				SetWrapper(ISet ^toWrap)
				{
					if (toWrap == nullptr)
					{
						throw gcnew ArgumentNullException();
					}
					this->innerSet = toWrap;

				}


				#pragma region ISet<T> Members

				#pragma region Operators

				/// <summary>
				/// Combines the two Sets
				/// </summary>
				/// <param name="a"></param>
				/// <returns></returns>
				ISet<T> ^Union(ISet<T> ^a)
				{
					return getSetCopy()->Union(a);
				}

				/// <summary>
				/// Intersects the two sets
				/// </summary>
				/// <param name="a"></param>
				/// <returns></returns>
				ISet<T> ^Intersect(ISet<T> ^a)
				{
					return getSetCopy()->Intersect(a);
				}


				/// <summary>
				/// Subtracts a set from this set
				/// </summary>
				/// <param name="a"></param>
				/// <returns></returns>
				ISet<T> ^Minus(ISet<T> ^a)
				{
					return getSetCopy()->Minus(a);
				}

				/// <summary>
				/// Creates a new set that includes members in one group or the other but not both
				/// </summary>
				/// <param name="a"></param>
				/// <returns></returns>
				ISet<T> ^ExclusiveOr(ISet<T> ^a)
				{
					return getSetCopy()->ExclusiveOr(a);
				}

				#pragma endregion

				/// <summary>
				/// Gets or sets a boolean that is true if this set contains o
				/// </summary>
				/// <param name="o"></param>
				/// <returns></returns>
				virtual bool Contains(T o) sealed
				{
					return innerSet->Contains(o);
				}

				/// <summary>
				/// returns a boolean that is true if this set contains all the members of c
				/// </summary>
				/// <param name="c">The Collection to test</param>
				/// <returns></returns>
				virtual bool ContainsAll(ICollection<T> ^c) sealed
				{
					return innerSet->ContainsAll(getSetCopy(c));
				}

				/// <summary>
				/// Gets a boolean that indicates if this set is empty
				/// </summary>
				property bool IsEmpty
				{
					virtual bool get() sealed
					{
						return innerSet->IsEmpty;
					}
				}

				/// <summary>
				/// Attempts to add o to this set, and returns true if successful
				/// </summary>
				/// <param name="o"></param>
				/// <returns></returns>
				virtual bool Add(T o) sealed
				{
					return innerSet->Add(o);
				}

				/// <summary>
				/// Attempts to add the collection c to this set and returns true if successful
				/// </summary>
				/// <param name="c"></param>
				/// <returns></returns>
				virtual bool AddAll(ICollection<T> ^c) sealed
				{
					return innerSet->AddAll(getSetCopy(c));
				}

				/// <summary>
				/// Attempts to remove o from this set and returns true if successful
				/// </summary>
				/// <param name="o"></param>
				/// <returns></returns>
				virtual bool Remove(T o) sealed
				{
					return innerSet->Remove(o);
				}

				/// <summary>
				/// Attempts to remove every member of c from this set and returns true if successful
				/// </summary>
				/// <param name="c"></param>
				/// <returns></returns>
				virtual bool RemoveAll(ICollection<T> ^c) sealed
				{
					return innerSet->RemoveAll(getSetCopy(c));
				}

				/// <summary>
				/// Removes any members not in c from this set and returns true if successful
				/// </summary>
				/// <param name="c"></param>
				/// <returns></returns>
				virtual bool RetainAll(ICollection<T> ^c) sealed
				{
					return innerSet->RemoveAll(getSetCopy(c));
				}

				/// <summary>
				/// Clears all the members of the set
				/// </summary>
				virtual void Clear() sealed
				{
					innerSet->Clear();
				}

				/// <summary>
				/// Creates a deep copy of all the members of this set
				/// </summary>
				/// <returns></returns>
				ISet<T> ^Clone()
				{
					return gcnew SetWrapper<T>(safe_cast<ISet^>(innerSet->Clone()));
				}

				/// <summary>
				/// Gets an integer specifying the number of members to this set
				/// </summary>
				property int Count
				{
					virtual int get() sealed
					{
						return innerSet->Count;
					}
				}


				#pragma endregion

				#pragma region ICollection<T> Members

				virtual void ICollection_Add(T item) sealed = ICollection<T>::Add
				{
					Add(item);
				}

				/// <summary>
				/// Copies all the members of the specified arrayIndex to this set
				/// </summary>
				/// <param name="array"></param>
				/// <param name="arrayIndex"></param>
				virtual void CopyTo(array<T> ^array_Renamed, int arrayIndex) sealed
				{
					innerSet->CopyTo(array_Renamed, arrayIndex);
				}

				/// <summary>
				/// Gets a boolean indicating if this set is readonly
				/// </summary>
				property bool IsReadOnly
				{
					virtual bool get() sealed
					{
						return false;
					}
				}

				#pragma endregion

				#pragma region IEnumerable<T> Members

				/// <summary>
				/// Creates an enumerator for this set
				/// </summary>
				/// <returns>A type specific EnumeratorWrapper </returns>
				virtual IEnumerator<T> ^GetEnumerator() sealed
				{
					return EnumeratorWrapper<T>(innerSet->GetEnumerator());
				}

				#pragma endregion

				#pragma region IEnumerable Members

				virtual System::Collections::IEnumerator ^System_Collections_IEnumerable_GetEnumerator() sealed = System::Collections::IEnumerable::GetEnumerator
				{
					return innerSet->GetEnumerator();
				}

				#pragma endregion

				#pragma region ICloneable Members

				virtual Object ^ICloneable_Clone() sealed = ICloneable::Clone
				{
					return Clone();
				}

				#pragma endregion

			private:
				#pragma region methods
				Set<T> ^getSetCopy(ICollection<T> ^c)
				{
					return gcnew HashedSet<T>(c);
				}
				Set<T> ^getSetCopy(ICollection ^c)
				{
					Set<T> ^retVal = gcnew HashedSet<T>();
					(safe_cast<ISet^>(retVal))->AddAll(c);
					return retVal;
				}
				Set<T> ^getSetCopy()
				{
					return getSetCopy(innerSet);
				}
				#pragma endregion
			};
		}
	}
}
