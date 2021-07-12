#pragma once

using namespace System;

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The basic module for TopoGraphicxGIS version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from TopoGraphicxGIS.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/1/2009 9:41:48 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Collections::Generic;
using namespace System::Collections;
using namespace TopoGraphicxGIS::Serialization;

namespace TopoGraphicxGIS
{
	namespace Main
	{


		/// <summary>
		/// BaseCollection
		/// </summary>
		generic<typename T> where T:ref class
		public ref class BaseCollection : ICollection<T>
		{
			/// <summary>
			/// Private storage for the inner list.
			/// </summary>
		private:
			List<T> ^_innerList;

			/// <summary>
			/// Gets or sets the inner list of T that actually controls the content for this BaseCollection.
			/// </summary>
		protected:
			[Serialize("InnerList")]
			property List<T> ^InnerList
			{
				List<T> ^get()
				{
					return _innerList;
				}
				void set(List<T> ^value)
				{
					if (_innerList != nullptr && _innerList->Count > 0)
					{
						for each (T item in _innerList)
						{
						   OnExclude(item);
						}
					}
					_innerList = value;
					for each (T item in _innerList)
					{
						OnInclude(item);
					}
					OnInnerListSet();
				}
			}

			/// <summary>
			/// After serialization, the inner list is directly set.  This is uzed by the FeatureLayer, for instance, 
			/// to apply the new scheme.
			/// </summary>
			virtual void OnInnerListSet()
			{

			}


			#pragma region Enumerator

			/// <summary>
			/// Defines a new kind of enumerator designed to make the CollectionBase cooperate with strong type collections
			/// </summary>
			/// <typeparam name="TE"></typeparam>
		public:
			generic<typename TE> where TE: ref class
			ref class BaseCollectionEnumerator : IEnumerator<TE>
			{
			private:
				IEnumerator ^_innerEnumerator;

				/// <summary>
				/// Creates the new enumerator
				/// </summary>
				/// <param name="innerEnumerator">A non type specific enumerator</param>
			public:
				BaseCollectionEnumerator(IEnumerator ^innerEnumerator)
				{
					_innerEnumerator = innerEnumerator;
				}



				#pragma region IEnumerator<TE> Members

				/// <summary>
				/// The current item
				/// </summary>
				property TE Current
				{
					virtual TE get() sealed
					{
						return dynamic_cast<TE^>(_innerEnumerator->Current);
					}
				}
				property Object ^IEnumerator_Current
				{
					virtual Object ^get() sealed = IEnumerator::Current::get
					{
						return dynamic_cast<TE^>(_innerEnumerator->Current);
					}
				}

				#pragma endregion

				#pragma region IDisposable Members

				/// <summary>
				/// Does nothing
				/// </summary>
				~BaseCollectionEnumerator()
				{

				}

				#pragma endregion

				#pragma region IEnumerator Members



				/// <summary>
				/// Moves to the next item in the collection
				/// </summary>
				/// <returns></returns>
				virtual bool MoveNext() sealed
				{
					return _innerEnumerator->MoveNext();
				}

				/// <summary>
				/// resets the enumerator
				/// </summary>
				virtual void Reset() sealed
				{
					_innerEnumerator->Reset();
				}

				#pragma endregion
			};

			#pragma endregion

			#pragma region Private Variables



			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of BaseCollection
			/// </summary>
		public:
			BaseCollection()
			{
				_innerList = gcnew List<T>();
			}

			#pragma endregion



			#pragma region ICollection<T> Members

			/// <summary>
			/// Adds an item to this base collection
			/// </summary>
			/// <param name="item"></param>
			virtual void Add(T item) sealed
			{
				Include(item);
				InnerList->Add(item);
				OnIncludeComplete(item);
				OnInsert(InnerList->IndexOf(item), item);
			}

			/// <summary>
			/// A boolean that is true if this set contains the specified item
			/// </summary>
			/// <param name="item"></param>
			/// <returns></returns>
			virtual bool Contains(T item) sealed
			{
				return InnerList->Contains(item);
			}

			/// <summary>
			/// Copies the items from this collection to the specified array
			/// </summary>
			/// <param name="array">The array to copy to</param>
			/// <param name="arrayIndex">The zero based integer array index to start copying to</param>
			virtual void CopyTo(array<T> ^array_Renamed, int arrayIndex) sealed
			{
				InnerList->CopyTo(array_Renamed, arrayIndex);
			}

			/// <summary>
			/// False
			/// </summary>
			property bool IsReadOnly
			{
				virtual bool get() sealed
				{
					return false;
				}
			}

			/// <summary>
			/// Removes the specified item from the collection
			/// </summary>
			/// <param name="item">The item to remove from the collection</param>
			/// <returns>Boolean, true if the remove operation is successful. </returns>
			virtual bool Remove(T item) sealed
			{
				if (InnerList->Contains(item))
				{
					int index = InnerList->IndexOf(item);
					InnerList->Remove(item);
					Exclude(item);
					OnRemoveComplete(index, item);
					return true;
				}
				return false;
			}

			#pragma endregion

			#pragma region IEnumerable<T> Members

			/// <summary>
			/// Returns a type specific enumerator
			/// </summary>
			/// <returns></returns>
			virtual IEnumerator<T> ^GetEnumerator() sealed
			{
				return InnerList->GetEnumerator();
			}

			/// <summary>
			/// Clears this collection
			/// </summary>
		protected:
			virtual void OnClear()
			{
				List<T> ^deleteList = gcnew List<T>();

				for each (T item in InnerList)
				{
					deleteList->Add(item);
				}
				for each (T item in deleteList)
				{
					Remove(item);
				}
			}

			/// <summary>
			/// Occurs when items are inserted
			/// </summary>
			/// <param name="index"></param>
			/// <param name="value"></param>
			virtual void OnInsert(int index, Object ^value)
			{
				T item = dynamic_cast<T^>(value);
				Include(item);
			}

			/// <summary>
			/// Occurs after a new item has been inserted, and fires IncludeComplete
			/// </summary>
			/// <param name="index"></param>
			/// <param name="value"></param>
			virtual void OnInsertComplete(int index, Object ^value)
			{
				T item = dynamic_cast<T^>(value);
				OnIncludeComplete(item);
			}

			/// <summary>
			/// Fires after the remove operation, ensuring that OnExclude gets called
			/// </summary>
			/// <param name="index"></param>
			/// <param name="value"></param>
			virtual void OnRemoveComplete(int index, Object ^value)
			{
				T item = dynamic_cast<T^>(value);
				Exclude(item);

			}
			/// <summary>
			/// Fires before the set operation ensuring the new item is included if necessary
			/// </summary>
			/// <param name="index"></param>
			/// <param name="oldValue"></param>
			/// <param name="newValue"></param>
			virtual void OnSet(int index, Object ^oldValue, Object ^newValue)
			{
				T item = dynamic_cast<T^>(newValue);
				Include(item);
			}
			/// <summary>
			/// Fires after the set opperation, ensuring that the item is removed
			/// </summary>
			/// <param name="index"></param>
			/// <param name="oldValue"></param>
			/// <param name="newValue"></param>
			virtual void OnSetComplete(int index, Object ^oldValue, Object ^newValue)
			{
				T item = dynamic_cast<T^>(oldValue);
				Exclude(item);
				item = dynamic_cast<T^>(newValue);
				OnIncludeComplete(item);
			}

			/// <summary>
			/// Occurs any time an item is added or inserted into the collection
			/// and did not previously exist in the collection
			/// </summary>
			/// <param name="item"></param>
			virtual void OnInclude(T item)
			{
			}

			/// <summary>
			/// Occurs after the item has been included either by set, insert, or addition.
			/// </summary>
			/// <param name="item"></param>
			virtual void OnIncludeComplete(T item)
			{

			}

			/// <summary>
			/// Occurs any time an item is removed from the collection and no longer
			/// exists anywhere in the collection
			/// </summary>
			/// <param name="item"></param>
			virtual void OnExclude(T item)
			{
			}

			/// <summary>
			/// Includes the specified item.  This should be called BEFORE an item
			/// is added to the list.
			/// </summary>
			/// <param name="item"></param>
			void Include(T item)
			{
				if (InnerList->Contains(item) == false)
				{
					OnInclude(item);
				}
			}



			/// <summary>
			/// Exclude should be called AFTER the item is successfully removed from the list.
			/// This allows any handlers that connect to the item to be removed in the event
			/// that the item is nolonger anywhere in the list.
			/// </summary>
			/// <param name="item">The item to be removed</param>
			void Exclude(T item)
			{
				if (InnerList->Contains(item) == false)
				{
					OnExclude(item);
				}
			}

			#pragma endregion

			#pragma region ICollection<T> Members

			/// <summary>
			/// Clears the list
			/// </summary>
		public:
			virtual void Clear() sealed
			{

				OnClear();
			}

			/// <summary>
			/// Returns the count of the inner list
			/// </summary>
			property int Count
			{
				virtual int get() sealed
				{
					return InnerList->Count;
				}
			}

			#pragma endregion

			#pragma region IEnumerable Members

			virtual IEnumerator ^IEnumerable_GetEnumerator() sealed = IEnumerable::GetEnumerator
			{
				return InnerList->GetEnumerator();
			}

			#pragma endregion
		};
	}
}
