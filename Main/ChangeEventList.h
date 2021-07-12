#pragma once

#include "CopyList.h"
#include "IChangeEventList.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/8/2008 7:36:02 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Diagnostics;

namespace TopoGraphicxGIS
{
	namespace Main
	{


		/// <summary>
		/// A list that also includes several events during its existing activities.
		/// List is fussy about inheritance, unfortunately, so this wraps a list
		/// and then makes this class much more inheritable
		/// </summary>
		generic<typename T> where T : ref class, IChangeItem
		public ref class ChangeEventList : CopyList<T>, IChangeEventList<T>
		{


			#pragma region Events

			/// <summary>
			/// This event is for when it is necessary to do something if any of the internal
			/// members changes.  It will also forward the original item calling the message.
			/// </summary>
		public:
			event EventHandler ^ItemChanged;

			/// <summary>
			/// Occurs when this list should be removed from its container
			/// </summary>
			event EventHandler ^RemoveItem;

			#pragma endregion


			#pragma region variables

		private:
			int _suspension = 0;
			bool _hasChanged = false;

			#pragma endregion

			#pragma region Constructors



			#pragma endregion

			#pragma region Methods



			#pragma region Add



			/// <summary>
			/// Adds the elements of the specified collection to the end of the System.Collections.Generic.List&lt;T&gt;
			/// </summary>
			/// <param name="collection">collection: The collection whose elements should be added to the end of the
			/// System.Collections.Generic.List&lt;T&gt;. The collection itself cannot be null, but it can contain elements that are null, 
			/// if type T is a reference type.</param>
			/// <exception cref="System.ApplicationException">Unable to add while the ReadOnly property is set to true.</exception>
		public:
			virtual void AddRange(IEnumerable<T> ^collection)
			{
				SuspendEvents();
				for each (T item in collection)
				{
					Add(item);
				}
				ResumeEvents();
			}

			#pragma endregion

			/// <summary>
			/// An overriding event handler so that we can signfiy the list has changed 
			/// when the inner list has been set to a new list.
			/// </summary>
		protected:
			virtual void OnInnerListSet() override
			{
				OnItemChanged(this);
			}

			/// <summary>
			/// Overrides the normal clear situation so that we only update after all the members are cleared.
			/// </summary>
			virtual void OnClear() override
			{
				SuspendEvents();
				CopyList<T>::OnClear();
				ResumeEvents();
			}


			#pragma region BinarySearch



			/// <summary>
			/// Searches the entire sorted System.Collections.Generic.List&lt;T&gt; for an element using the default comparer and returns the zero-based index of the element.
			/// </summary>
			/// <param name="item">The object to locate. The value can be null for reference types.</param>
			/// <returns>The zero-based index of item in the sorted System.Collections.Generic.List&lt;T&gt;, if item is found; otherwise, a negative number that is the bitwise complement of the index of the next element that is larger than item or, if there is no larger element, the bitwise complement of System.Collections.Generic.List&lt;T&gt;.Count.</returns>
			/// <exception cref="System.InvalidOperationException">The default comparer System.Collections.Generic.Comparer&lt;T&gt;.Default cannot find an implementation of the System.IComparable&lt;T&gt; generic interface or the System.IComparable interface for type T.</exception> 
		public:
			virtual int BinarySearch(T item)
			{
				return InnerList::BinarySearch(item);
			}



			#pragma endregion

			/// <summary>
			/// Occurs during the copy process and overrides the base behavior so that events are suspended.
			/// </summary>
			/// <param name="copy"></param>
		protected:
			virtual void OnCopy(CopyList<T> ^copy) override
			{

				ChangeEventList<T> ^myCopy = dynamic_cast<ChangeEventList<T>^>(copy);
				if (myCopy != nullptr)
				{
					RemoveHandlers(myCopy);
					myCopy->SuspendEvents();
				}
				CopyList<T>::OnCopy(copy);
				if (myCopy != nullptr)
				{
					myCopy->ResumeEvents();
				}
			}

		private:
			static void RemoveHandlers(ChangeEventList<T> ^myCopy)
			{
				if (myCopy->ItemChanged != nullptr)
				{
					for each (auto handler in myCopy->ItemChanged.GetInvocationList())
					{
						myCopy->ItemChanged -= safe_cast<EventHandler^>(handler);
					}
				}
				if (myCopy->RemoveItem != nullptr)
				{
					for each (auto handler in myCopy->RemoveItem.GetInvocationList())
					{
						myCopy->RemoveItem -= safe_cast<EventHandler^>(handler);
					}
				}
			}

			#pragma region CopyTo






			#pragma endregion

			#pragma region Find

			///// <summary>
			///// Retrieves all the elements that match the conditions described by the specified predicate
			///// </summary>
			///// <param name="match">The System.Predicate that defines the conditions to search for</param>
			///// <returns>A List of matches</returns>
			//public virtual List<T> FindAll(System.Predicate<T> match)
			//{
			//    return InnerList.FindAll(match);
			//}



			///// <summary>
			///// Searches for an element that matches the conditions defined by the specified predicate, and returns the zero-based index of the first occurrence within the range of elements in the EventList&lt;T&gt; that starts at the specified index and contains the specified number of elements.
			///// </summary>
			///// <param name="startIndex">The zero-based starting index of the search.</param>
			///// <param name="count">The number of elements in the section to search.</param>
			///// <param name="match"> The System.Predicate&lt;T&gt; delegate that defines the conditions of the element to search for.</param>
			///// <returns>The zero-based index of the first occurrence of an element that matches the conditions defined by match, if found; otherwise, �1</returns>
			///// <exception cref="System.ArgumentOutOfRangeException">startIndex is outside the range of valid indexes for the EventList&lt;T&gt;.-or-count is less than 0.-or-startIndex and count do not specify a valid section in the EventList&lt;T&gt;.</exception>
			///// <exception cref="System.ArgumentNullException">match is null</exception>
			//public virtual int FindIndex(int startIndex, int count, System.Predicate<T> match)
			//{
			//    return InnerList.FindIndex(startIndex, count, match);
			//}

			///// <summary>
			///// Searches for an element that matches the conditions defined by the specified predicate, and returns the zero-based index of the first occurrence within the range of elements in the EventList&lt;T&gt; that extends from the specified index to the last element.
			///// </summary>
			///// <param name="startIndex">The zero-based starting index of the search.</param>
			///// <param name="match">The System.Predicate&lt;T&gt; delegate that defines the conditions of the element to search for.</param>
			///// <returns>The zero-based index of the first occurrence of an element that matches the conditions defined by match, if found; otherwise, �1.</returns>
			///// <exception cref="System.ArgumentOutOfRangeException">startIndex is outside the range of valid indexes for the EventList&lt;T&gt;.</exception>
			///// <exception cref="System.ArgumentNullException">match is null.</exception> 
			//public virtual int FindIndex(int startIndex, System.Predicate<T> match)
			//{
			//    return InnerList.FindIndex(startIndex, match);
			//}

			///// <summary>
			///// Searches for an element that matches the conditions defined by the specified predicate, and returns the zero-based index of the first occurrence within the entire EventList&lt;T&gt;.
			///// </summary>
			///// <param name="match">The System.Predicate&lt;T&gt; delegate that defines the conditions of the element to search for.</param>
			///// <returns>The zero-based index of the first occurrence of an element that matches the conditions defined by match, if found; otherwise, �1.</returns>
			///// <exception cref="System.ArgumentNullException">match is null.</exception>
			//public virtual int FindIndex(System.Predicate<T> match)
			//{
			//    return InnerList.FindIndex(match);
			//}

			///// <summary>
			///// Searches for an element that matches the conditions defined by the specified predicate, and returns the last occurrence within the entire EventList&lt;T&gt;.
			///// </summary>
			///// <param name="match">The System.Predicate&lt;T&gt; delegate that defines the conditions of the element to search for.</param>
			///// <returns>The last element that matches the conditions defined by the specified predicate, if found; otherwise, the default value for type T.</returns>
			///// <exception cref= "System.ArgumentNullException">match is null."</exception>
			//public virtual T FindLast(System.Predicate<T> match)
			//{
			//    return InnerList.FindLast(match);
			//}

			///// <summary>
			///// Searches for an element that matches the conditions defined by the specified predicate, and returns the zero-based index of the last occurrence within the range of elements in the EventList&lt;T&gt; that contains the specified number of elements and ends at the specified index.
			///// </summary>
			///// <param name="startIndex">The zero-based starting index of the backward search.</param>
			///// <param name="count">The number of elements in the section to search.</param>
			///// <param name="match"></param>
			///// <returns>The System.Predicate&lt;T&gt; delegate that defines the conditions of the element to search for.</returns>
			///// <exception cref="System.ArgumentOutOfRangeException">startIndex is outside the range of valid indexes for the EventList&lt;T&gt;.-or-count is less than 0.-or-startIndex and count do not specify a valid section in the EventList&lt;T&gt;.</exception>
			///// <exception cref="System.ArgumentNullException">match is null.</exception> 
			//public virtual int FindLastIndex(int startIndex, int count, System.Predicate<T> match)
			//{
			//    return InnerList.FindLastIndex(startIndex, count, match);
			//}

			///// <summary>
			///// Searches for an element that matches the conditions defined by the specified predicate, and returns the zero-based index of the last occurrence within the range of elements in the EventList&lt;T&gt; that extends from the first element to the specified index.
			///// </summary>
			///// <param name="startIndex"> The zero-based starting index of the backward search.</param>
			///// <param name="match">The System.Predicate&lt;T&gt; delegate that defines the conditions of the element to search for.</param>
			///// <returns>The zero-based index of the last occurrence of an element that matches the conditions defined by match, if found; otherwise, �1.</returns>
			///// <exception cref="System.ArgumentOutOfRangeException">: startIndex is outside the range of valid indexes for the EventList&lt;T&gt;.</exception>
			//public virtual int FindLastIndex(int startIndex, System.Predicate<T> match)
			//{
			//    return InnerList.FindLastIndex(startIndex, match);
			//}

			///// <summary>
			///// Searches for an element that matches the conditions defined by the specified predicate, and returns the zero-based index of the last occurrence within the entire EventList&lt;T&gt;.
			///// </summary>
			///// <param name="match">The System.Predicate&lt;T&gt; delegate that defines the conditions of the element to search for.</param>
			///// <returns>The zero-based index of the last occurrence of an element that matches the conditions defined by match, if found; otherwise, �1.</returns>
			///// <exception cref="System.ArgumentNullException">match is null.</exception> 
			//public virtual int FindLastIndex(System.Predicate<T> match)
			//{
			//    return InnerList.FindLastIndex(match);
			//}


			#pragma endregion








			#pragma region Insert

			/// <summary>
			/// Inserts the elements of a collection into the EventList&lt;T&gt; at the specified index.
			/// </summary>
			/// <param name="index">The zero-based index at which the new elements should be inserted.</param>
			/// <param name="collection">The collection whose elements should be inserted into the EventList&lt;T&gt;. The collection itself cannot be null, but it can contain elements that are null, if type T is a reference type.</param>
			/// <exception cref="System.ArgumentOutOfRangeException">index is less than 0.-or-index is greater than EventList&lt;T&gt;.Count.</exception>
			/// <exception cref="System.ArgumentNullException">collection is null.</exception>
			/// <exception cref="System.ApplicationException">Unable to insert while the ReadOnly property is set to true.</exception>
		public:
			virtual void InsertRange(int index, IEnumerable<T> ^collection)
			{
				int c = index;
				SuspendEvents();
				for each (T item in collection)
				{
					Include(item);
					InnerList->Insert(c, item);
					c++;
				}
				ResumeEvents();
			}




			#pragma endregion




			#pragma region Remove





			/// <summary>
			/// Removes a range of elements from the EventList&lt;T&gt;.
			/// </summary>
			/// <param name="index">The zero-based starting index of the range of elements to remove.</param>
			/// <param name="count">The number of elements to remove.</param>
			/// <exception cref="System.ArgumentOutOfRangeException">index is less than 0.-or-count is less than 0.</exception>
			/// <exception cref="System.ArgumentException">index and count do not denote a valid range of elements in the EventList&lt;T&gt;.</exception>
			/// <exception cref="System.ApplicationException">Unable to remove while the ReadOnly property is set to true.</exception>
			virtual void RemoveRange(int index, int count)
			{
				array<T> ^temp = gcnew array<T>(count);
				InnerList->CopyTo(index, temp, 0, count);
				InnerList::RemoveRange(index, count);
				SuspendEvents();
				for each (T item in temp)
				{
					Exclude(item);
				}
				ResumeEvents();
			}

			#pragma endregion

			/// <summary>
			/// Resumes event sending and fires a ListChanged event if any changes have taken place.
			/// This will not track all the individual changes that may have fired in the meantime.
			/// </summary>
			virtual void ResumeEvents() sealed
			{
				_suspension--;
				if (_suspension == 0)
				{
					OnResumeEvents();
					if (_hasChanged)
					{
						OnListChanged();
					}
				}
				if (_suspension < 0)
				{
					_suspension = 0;
				}
			}

			/// <summary>
			/// Occurs when ResumeEvents has been called enough times so that events are re-enabled.
			/// </summary>
		protected:
			virtual void OnResumeEvents()
			{

			}


			#pragma region Reverse


			/// <summary>
			/// Reverses the order of the elements in the specified range.
			/// </summary>
			/// <param name="index">The zero-based starting index of the range to reverse.</param>
			/// <param name="count">The number of elements in the range to reverse.</param>
			/// <exception cref="System.ArgumentException">index and count do not denote a valid range of elements in the EventList&lt;T&gt;.</exception>
			/// <exception cref="System.ArgumentOutOfRangeException">index is less than 0.-or-count is less than 0.</exception>
			/// <exception cref="System.ApplicationException">Unable to reverse while the ReadOnly property is set to true.</exception>
		public:
			virtual void Reverse(int index, int count)
			{

				InnerList::Reverse(index, count);
				OnListChanged();
			}

			/// <summary>
			/// Reverses the order of the elements in the entire EventList&lt;T&gt;.
			/// </summary>
			/// <exception cref="System.ApplicationException">Unable to reverse while the ReadOnly property is set to true.</exception>
			virtual void Reverse()
			{

				InnerList::Reverse();
				OnListChanged();

			}

			#pragma endregion



			/// <summary>
			/// Temporarilly suspends notice events, allowing a large number of changes.
			/// </summary>
			virtual void SuspendEvents() sealed
			{
				if (_suspension == 0)
				{
					_hasChanged = false;
				}
				_suspension++;
			}

			#pragma region Properties




			#pragma endregion




			#pragma endregion

			#pragma region Properties


			/// <summary>
			/// Gets whether or not the list is currently suspended
			/// </summary>
			property bool ChangesSuspended
			{
				virtual bool get() sealed
				{
					return (_suspension > 0);
				}
			}

			#pragma endregion

			#pragma region Event Handlers


			/// <summary>
			/// This is a notification that characteristics of one of the members of the list may have changed,
			/// requiring a refresh, but may not involve a change to the the list itself
			/// </summary>
			/// <param name="sender"></param>
			/// <param name="e"></param>
		private:
			void item_ItemChanged(Object ^sender, EventArgs ^e)
			{
				OnItemChanged(sender);
			}

			/// <summary>
			/// Occurs when the item is changed.  If this list is not suspended, it will forward the change event
			/// on.  Otherwise, it will ensure that when resume events is called that the on change method
			/// is fired at that time.
			/// </summary>
			/// <param name="sender"></param>
		protected:
			virtual void OnItemChanged(Object ^sender)
			{
				if (ChangesSuspended)
				{
					_hasChanged = true;
				}
				else
				{
					ItemChanged(sender, gcnew EventArgs());
				}

			}


		private:
			void item_RemoveItem(Object ^sender, EventArgs ^e)
			{
				Remove(safe_cast<T>(sender));
				OnListChanged();
			}



			#pragma endregion

			#pragma region Protected Methods


			/// <summary>
			/// Fires the ListChanged Event
			/// </summary>
		protected:
			virtual void OnListChanged()
			{
				if (ChangesSuspended == false)
				{
						// activate this remarked code to test if the handlers are getting copied somewhere.
						//int count = ItemChanged.GetInvocationList().Length;
						//if (count > 1) Debug.WriteLine(this + " has " + count + " item changed handlers.");
					ItemChanged(this, gcnew EventArgs());

				}
				else
				{
					_hasChanged = true;
				}
			}



			/// <summary>
			/// This is either a layer collection or a colorbreak collection, and so
			/// this won't be called by us, but someone might want to override this for their own reasons.
			/// </summary>
			virtual void OnRemoveItem()
			{
				RemoveItem(this, gcnew EventArgs());
			}



			#pragma endregion





			#pragma region Protected Methods


			/// <summary>
			/// Occurs when wiring events on a new item
			/// </summary>
			/// <param name="item"></param>
			virtual void OnInclude(T item) override
			{
				item->ItemChanged += item_ItemChanged;
				item->RemoveItem += item_RemoveItem;
				OnListChanged();
			}

			/// <summary>
			/// Occurs when unwiring events on new items
			/// </summary>
			/// <param name="item"></param>
			virtual void OnExclude(T item) override
			{
				item->ItemChanged -= item_ItemChanged;
				item->RemoveItem -= item_RemoveItem;
				OnListChanged();
			}



			#pragma endregion
		};

	}
}
