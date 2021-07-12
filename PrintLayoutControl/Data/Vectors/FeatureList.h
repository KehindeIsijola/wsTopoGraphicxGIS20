#pragma once

#include "IFeatureList.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Data { ref class FeatureEventArgs; } }
namespace TopoGraphicxGIS { namespace Data { ref class IFeatureSet; } }
namespace TopoGraphicxGIS { namespace Data { ref class IFeature; } }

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
using namespace System::Data;


namespace TopoGraphicxGIS
{
	namespace Data
	{


		/// <summary>
		/// A list that keeps track of a "parent" body that is also of type IFeature.
		/// Whenever a member is added to the list, it sets the parent property.
		/// </summary>
		public ref class FeatureList : IFeatureList
		{
			/// <summary>
			/// Occurs when a new feature is added to the list
			/// </summary>
		public:
			virtual event EventHandler<FeatureEventArgs^> ^FeatureAdded;

			/// <summary>
			/// Occurs when a feature is removed from the list.
			/// </summary>
			virtual event EventHandler<FeatureEventArgs^> ^FeatureRemoved;

			#pragma region variables

		private:
			initonly IFeatureSet ^_parent;
			List<IFeature^> ^_list;
			bool _includeAttributes = false;
			int _suspension = 0;


			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Instantiates a new instance of a FeatureList where no parent is specified.
			/// This will basically simply act as a list and will not allow the features
			/// to be aware of the parent featureset.
			/// </summary>
		public:
			FeatureList();

			/// <summary>
			/// Instantiates a new instance of a FeatureList where the ParentFeatureSet
			/// is specified so that each feature will be aware of its parent.
			/// </summary>
			/// <param name="parent">The ParentFeatureSet of the specified item</param>
			FeatureList(IFeatureSet ^parent);

		private:
			void Configure();




			#pragma endregion

			#pragma region Methods

			void IncludeFeature(IFeature ^item);

			void ExcludeFeature(IFeature ^item);

			#pragma region Add




			/// <summary>
			/// Adds the item to the list, setting the parent to be the list's parent
			/// </summary>
			/// <param name="item"></param>
		public:
			virtual void Add(IFeature ^item) sealed;



			/// <summary>
			/// Adds the elements of the specified collection to the end of the System.Collections.Generic.List&lt;T&gt;
			/// </summary>
			/// <param name="collection">collection: The collection whose elements should be added to the end of the
			/// System.Collections.Generic.List&lt;T&gt;. The collection itself cannot be null, but it can contain elements that are null, 
			/// if type T is a reference type.</param>
			/// <exception cref="System.ApplicationException">Unable to add while the ReadOnly property is set to true.</exception>
			virtual void AddRange(IEnumerable<IFeature^> ^collection);

			#pragma endregion


			#pragma region BinarySearch



			/// <summary>
			/// Searches the entire sorted System.Collections.Generic.List&lt;IFeature&gt; for an element using the default comparer and returns the zero-based index of the element.
			/// </summary>
			/// <param name="item">The object to locate. The value can be null for reference types.</param>
			/// <returns>The zero-based index of item in the sorted System.Collections.Generic.List&lt;IFeature&gt;, if item is found; otherwise, a negative number that is the bitwise complement of the index of the next element that is larger than item or, if there is no larger element, the bitwise complement of System.Collections.Generic.List&lt;IFeature&gt;.Count.</returns>
			/// <exception cref="System.InvalidOperationException">The default comparer System.Collections.Generic.Comparer&lt;IFeature&gt;.Default cannot find an implementation of the System.IComparable&lt;IFeature&gt; generic interface or the System.IComparable interface for type IFeature.</exception> 
			virtual int BinarySearch(IFeature ^item);



			#pragma endregion


			/// <summary>
			/// Removes all elements from the EventList&lt;IFeature&gt;.
			/// </summary>
			/// <exception cref="System.ApplicationException">Unable to clear while the ReadOnly property is set to true.</exception>
			virtual void Clear();

			/// <summary>
			/// Converts the elements in the current EventList&lt;IFeature&gt; to another type, and returns a list containing the converted elements.
			/// </summary>
			/// <typeparam name="TOutput">The output type to convert to</typeparam>
			/// <param name="converter">A System.Converter&lt;TInput,TOutput&gt; delegate that converts each element from one type to another type.</param>
			/// <returns>A List&lt;T&gt; of the target type containing the converted elements from the current EventList&lt;T&gt;.</returns>
			/// <exception cref="System.ArgumentNullException">converter is null.</exception>
			generic<typename TOutput>
			virtual List<TOutput> ^ConvertAll(Converter<IFeature^, TOutput> ^converter);

			/// <summary>
			/// Determines whether an element is in the System.Collections.Generic.List&lt;IFeature&gt;.
			/// </summary>
			/// <param name="item"> The object to locate in the System.Collections.Generic.List&lt;IFeature&gt;. The value can be null for reference types.</param>
			/// <returns>true if item is found in the System.Collections.Generic.List&lt;IFeature&gt;; otherwise, false.</returns>
			virtual bool Contains(IFeature ^item);

			#pragma region CopyTo

			/// <summary>
			/// Copies a range of elements from the EventList&lt;IFeature&gt; to a compatible one-dimensional array, starting at the specified index of the target array.
			/// </summary>
			/// <param name="index">The zero-based index in the source EventList&lt;T&gt; at which copying begins</param>
			/// <param name="array">The one-dimensional System.Array that is the destination of the elements copied from EventList&lt;IFeature&gt;. The System.Array must have zero-based indexing.</param>
			/// <param name="arrayIndex">The zero-based index in array at which copying begins.</param>
			/// <param name="count">The number of elements to copy.</param>
			/// <exception cref="System.ArgumentNullException">array is null.</exception>
			/// <exception cref="System.ArgumentOutOfRangeException"> index is less than 0.-or-arrayIndex is less than 0.-or-count is less than 0.</exception>
			/// <exception cref="System.ArgumentException">index is equal to or greater than the EventList&lt;IFeature&gt;.Count of the source EventList&lt;T&gt;.-or-arrayIndex is equal to or greater than the length of array.-or-The number of elements from index to the end of the source EventList&lt;IFeature&gt; is greater than the available space from arrayIndex to the end of the destination array.</exception> 
			virtual void CopyTo(int index, array<IFeature^> ^array_Renamed, int arrayIndex, int count);

			/// <summary>
			/// Copies the entire System.Collections.Generic.List&lt;IFeature&gt; to a compatible one-dimensional array, starting at the specified index of the target array.
			/// </summary>
			/// <param name="array">The one-dimensional System.Array that is the destination of the elements copied from System.Collections.Generic.List&lt;IFeature&gt;. The System.Array must have zero-based indexing.</param>
			/// <param name="arrayIndex"> The zero-based index in array at which copying begins.</param>
			/// <exception cref="System.ArgumentException">System.ArgumentException: arrayIndex is equal to or greater than the length of array.-or-The number of elements in the source System.Collections.Generic.List&lt;T&gt; is greater than the available space from arrayIndex to the end of the destination array. </exception>
			/// <exception cref="System.ArgumentOutOfRangeException">arrayIndex is less than 0</exception>
			/// <exception cref="System.ArgumentNullException">array is null</exception>
			virtual void CopyTo(array<IFeature^> ^array_Renamed, int arrayIndex);


			/// <summary>
			/// Copies the entire EventList&lt;IFeature&gt; to a compatible one-dimensional array, starting at the beginning of the target array.
			/// </summary>
			/// <param name="array">The one-dimensional System.Array that is the destination of the elements copied from EventList&lt;IFeature&gt;. The System.Array must have zero-based indexing.</param>
			/// <exception cref="System.ArgumentException">The number of elements in the source EventList&lt;IFeature&gt; is greater than the number of elements that the destination array can contain.</exception>
			/// <exception cref="System.ArgumentNullException">array is null.</exception>
			virtual void CopyTo(array<IFeature^> ^array_Renamed);

			#pragma endregion

			/// <summary>
			/// Gets or sets whether or not the events have been suspended
			/// </summary>
			property bool EventsSuspended
			{
				virtual bool get() sealed;
			}

			/// <summary>
			/// Determines whether the EventList&lt;IFeature&gt; contains elements that match the conditions defined by the specified predicate.
			/// </summary>
			/// <param name="match">The System.Predicate&lt;IFeature&gt; delegate that defines the conditions of the elements to search for.</param>
			/// <returns>true if the EventList&lt;T&gt; contains one or more elements that match the conditions defined by the specified predicate; otherwise, false.</returns>
			/// <exception cref="System.ArgumentNullException">match is null.</exception>
			virtual bool Exists(Predicate<IFeature^> ^match);

			#pragma region Find

			/// <summary>
			/// Retrieves all the elements that match the conditions described by the specified predicate
			/// </summary>
			/// <param name="match">The System.Predicate that defines the conditions to search for</param>
			/// <returns>A List of matches</returns>
			virtual List<IFeature^> ^FindAll(Predicate<IFeature^> ^match);



			/// <summary>
			/// Searches for an element that matches the conditions defined by the specified predicate, and returns the zero-based index of the first occurrence within the range of elements in the EventList&lt;IFeature&gt; that starts at the specified index and contains the specified number of elements.
			/// </summary>
			/// <param name="startIndex">The zero-based starting index of the search.</param>
			/// <param name="count">The number of elements in the section to search.</param>
			/// <param name="match"> The System.Predicate&lt;IFeature&gt; delegate that defines the conditions of the element to search for.</param>
			/// <returns>The zero-based index of the first occurrence of an element that matches the conditions defined by match, if found; otherwise, �1</returns>
			/// <exception cref="System.ArgumentOutOfRangeException">startIndex is outside the range of valid indexes for the EventList&lt;IFeature&gt;.-or-count is less than 0.-or-startIndex and count do not specify a valid section in the EventList&lt;IFeature&gt;.</exception>
			/// <exception cref="System.ArgumentNullException">match is null</exception>
			virtual int FindIndex(int startIndex, int count, Predicate<IFeature^> ^match);

			/// <summary>
			/// Searches for an element that matches the conditions defined by the specified predicate, and returns the zero-based index of the first occurrence within the range of elements in the EventList&lt;IFeature&gt; that extends from the specified index to the last element.
			/// </summary>
			/// <param name="startIndex">The zero-based starting index of the search.</param>
			/// <param name="match">The System.Predicate&lt;IFeature&gt; delegate that defines the conditions of the element to search for.</param>
			/// <returns>The zero-based index of the first occurrence of an element that matches the conditions defined by match, if found; otherwise, �1.</returns>
			/// <exception cref="System.ArgumentOutOfRangeException">startIndex is outside the range of valid indexes for the EventList&lt;IFeature&gt;.</exception>
			/// <exception cref="System.ArgumentNullException">match is null.</exception> 
			virtual int FindIndex(int startIndex, Predicate<IFeature^> ^match);

			/// <summary>
			/// Searches for an element that matches the conditions defined by the specified predicate, and returns the zero-based index of the first occurrence within the entire EventList&lt;IFeature&gt;.
			/// </summary>
			/// <param name="match">The System.Predicate&lt;IFeature&gt; delegate that defines the conditions of the element to search for.</param>
			/// <returns>The zero-based index of the first occurrence of an element that matches the conditions defined by match, if found; otherwise, �1.</returns>
			/// <exception cref="System.ArgumentNullException">match is null.</exception>
			virtual int FindIndex(Predicate<IFeature^> ^match);

			/// <summary>
			/// Searches for an element that matches the conditions defined by the specified predicate, and returns the last occurrence within the entire EventList&lt;IFeature&gt;.
			/// </summary>
			/// <param name="match">The System.Predicate&lt;IFeature&gt; delegate that defines the conditions of the element to search for.</param>
			/// <returns>The last element that matches the conditions defined by the specified predicate, if found; otherwise, the default value for type IFeature.</returns>
			/// <exception cref= "System.ArgumentNullException">match is null."</exception>
			virtual IFeature ^FindLast(Predicate<IFeature^> ^match);

			/// <summary>
			/// Searches for an element that matches the conditions defined by the specified predicate, and returns the zero-based index of the last occurrence within the range of elements in the EventList&lt;IFeature&gt; that contains the specified number of elements and ends at the specified index.
			/// </summary>
			/// <param name="startIndex">The zero-based starting index of the backward search.</param>
			/// <param name="count">The number of elements in the section to search.</param>
			/// <param name="match"></param>
			/// <returns>The System.Predicate&lt;IFeature&gt; delegate that defines the conditions of the element to search for.</returns>
			/// <exception cref="System.ArgumentOutOfRangeException">startIndex is outside the range of valid indexes for the EventList&lt;IFeature&gt;.-or-count is less than 0.-or-startIndex and count do not specify a valid section in the EventList&lt;IFeature&gt;.</exception>
			/// <exception cref="System.ArgumentNullException">match is null.</exception> 
			virtual int FindLastIndex(int startIndex, int count, Predicate<IFeature^> ^match);

			/// <summary>
			/// Searches for an element that matches the conditions defined by the specified predicate, and returns the zero-based index of the last occurrence within the range of elements in the EventList&lt;IFeature&gt; that extends from the first element to the specified index.
			/// </summary>
			/// <param name="startIndex"> The zero-based starting index of the backward search.</param>
			/// <param name="match">The System.Predicate&lt;IFeature&gt; delegate that defines the conditions of the element to search for.</param>
			/// <returns>The zero-based index of the last occurrence of an element that matches the conditions defined by match, if found; otherwise, �1.</returns>
			/// <exception cref="System.ArgumentOutOfRangeException">: startIndex is outside the range of valid indexes for the EventList&lt;IFeature&gt;.</exception>
			virtual int FindLastIndex(int startIndex, Predicate<IFeature^> ^match);

			/// <summary>
			/// Searches for an element that matches the conditions defined by the specified predicate, and returns the zero-based index of the last occurrence within the entire EventList&lt;IFeature&gt;.
			/// </summary>
			/// <param name="match">The System.Predicate&lt;IFeature&gt; delegate that defines the conditions of the element to search for.</param>
			/// <returns>The zero-based index of the last occurrence of an element that matches the conditions defined by match, if found; otherwise, �1.</returns>
			/// <exception cref="System.ArgumentNullException">match is null.</exception> 
			virtual int FindLastIndex(Predicate<IFeature^> ^match);


			#pragma endregion




			/// <summary>
			/// Returns an enumerator that iterates through this list
			/// </summary>
			/// <returns></returns>
			virtual IEnumerator<IFeature^> ^GetEnumerator() sealed;

			// if this is cast to IEnumerable or whatever
			virtual System::Collections::IEnumerator ^System_Collections_IEnumerable_GetEnumerator() sealed = System::Collections::IEnumerable::GetEnumerator;

			/// <summary>
			/// Creates a shallow copy of a range of elements in the source EventList&lt;IFeature&gt;.
			/// </summary>
			/// <param name="index">The zero-based EventList&lt;IFeature&gt; index at which the range starts.</param>
			/// <param name="count"> The number of elements in the range.</param>
			/// <returns>A shallow copy of a range of elements in the source EventList&lt;IFeature&gt;.</returns>
			/// <exception cref="System.ArgumentOutOfRangeException">index is less than 0.-or-count is less than 0.</exception>
			/// <exception cref="System.ArgumentException">index and count do not denote a valid range of elements in the EventList&lt;IFeature&gt;.</exception>
			virtual List<IFeature^> ^GetRange(int index, int count);


			#pragma region IndexOf

			/// <summary>
			/// Searches for the specified object and returns the zero-based index of the first occurrence within the range of elements in the EventList&lt;IFeature&gt; that starts at the specified index and contains the specified number of elements.
			/// </summary>
			/// <param name="item">The object to locate in the EventList&lt;IFeature&gt;. The value can be null for reference types.</param>
			/// <param name="index"> The zero-based starting index of the search.</param>
			/// <param name="count">The number of elements in the section to search.</param>
			/// <returns>The zero-based index of the first occurrence of item within the range of elements in the EventList&lt;IFeature&gt; that starts at index and contains count number of elements, if found; otherwise, �1.</returns>
			/// <exception cref="System.ArgumentOutOfRangeException"> index is outside the range of valid indexes for the EventList&lt;IFeature&gt;.-or-count is less than 0.-or-index and count do not specify a valid section in the EventList&lt;IFeature&gt;.</exception>
			virtual int IndexOf(IFeature ^item, int index, int count);

			/// <summary>
			/// Searches for the specified object and returns the zero-based index of the first occurrence within the range of elements in the EventList&lt;IFeature&gt; that extends from the specified index to the last element.
			/// </summary>
			/// <param name="item">The object to locate in the EventList&lt;IFeature&gt;. The value can be null for reference types.</param>
			/// <param name="index"> The zero-based starting index of the search.</param>
			/// <returns>The zero-based index of the first occurrence of item within the range of elements in the EventList&lt;IFeature&gt; that extends from index to the last element, if found; otherwise, �1.</returns>
			/// <exception cref="System.ArgumentOutOfRangeException">index is outside the range of valid indexes for the EventList&lt;IFeature&gt;.</exception>
			virtual int IndexOf(IFeature ^item, int index);

			/// <summary>
			/// Searches for the specified object and returns the zero-based index of the first occurrence within the entire System.Collections.Generic.List&lt;IFeature&gt;.
			/// </summary>
			/// <param name="item">The object to locate in the System.Collections.Generic.List&lt;IFeature&gt;. The value can be null for reference types.</param>
			/// <returns>The zero-based index of the first occurrence of item within the entire System.Collections.Generic.List&lt;IFeature&gt;, if found; otherwise, �1.</returns>
			virtual int IndexOf(IFeature ^item);

			#pragma endregion


			#pragma region Insert

			/// <summary>
			/// Inserts the elements of a collection into the EventList&lt;IFeature&gt; at the specified index.
			/// </summary>
			/// <param name="index">The zero-based index at which the new elements should be inserted.</param>
			/// <param name="collection">The collection whose elements should be inserted into the EventList&lt;IFeature&gt;. The collection itself cannot be null, but it can contain elements that are null, if type IFeature is a reference type.</param>
			/// <exception cref="System.ArgumentOutOfRangeException">index is less than 0.-or-index is greater than EventList&lt;IFeature&gt;.Count.</exception>
			/// <exception cref="System.ArgumentNullException">collection is null.</exception>
			/// <exception cref="System.ApplicationException">Unable to insert while the ReadOnly property is set to true.</exception>
			virtual void InsertRange(int index, IEnumerable<IFeature^> ^collection);

			/// <summary>
			/// Inserts an element into the System.Collections.Generic.List&lt;IFeature&gt; at the specified index.
			/// </summary>
			/// <param name="index">The zero-based index at which item should be inserted.</param>
			/// <param name="item">The object to insert. The value can be null for reference types.</param>
			/// <exception cref="System.ArgumentOutOfRangeException">index is less than 0.-or-index is greater than System.Collections.Generic.List&lt;IFeature&gt;.Count.</exception>
			/// <exception cref="System.ApplicationException">Unable to insert while the ReadOnly property is set to true.</exception>
			virtual void Insert(int index, IFeature ^item);

			#pragma endregion


			#pragma region LastIndexOf
			/// <summary>
			/// Searches for the specified object and returns the zero-based index of the last occurrence within the range of elements in the EventList&lt;IFeature&gt; that contains the specified number of elements and ends at the specified index.
			/// </summary>
			/// <param name="item">The object to locate in the EventList&lt;IFeature&gt;. The value can be null for reference types.</param>
			/// <param name="index">The zero-based starting index of the backward search.</param>
			/// <param name="count">The number of elements in the section to search.</param>
			/// <returns>The zero-based index of the last occurrence of item within the range of elements in the EventList&lt;IFeature&gt; that contains count number of elements and ends at index, if found; otherwise, �1.</returns>
			/// <exception cref="System.ArgumentOutOfRangeException">index is outside the range of valid indexes for the EventList&lt;IFeature&gt;.-or-count is less than 0.-or-index and count do not specify a valid section in the EventList&lt;IFeature&gt;.</exception>
			virtual int LastIndexOf(IFeature ^item, int index, int count);

			/// <summary>
			/// Searches for the specified object and returns the zero-based index of the last occurrence within the range of elements in the EventList&lt;IFeature&gt; that extends from the first element to the specified index.
			/// </summary>
			/// <param name="item">The object to locate in the EventList&lt;IFeature&gt;. The value can be null for reference types.</param>
			/// <param name="index">The zero-based starting index of the backward search.</param>
			/// <returns>The zero-based index of the last occurrence of item within the range of elements in the EventList&lt;IFeature&gt; that extends from the first element to index, if found; otherwise, �1.</returns>
			/// <exception cref="System.ArgumentOutOfRangeException">index is outside the range of valid indexes for the EventList&lt;IFeature&gt;.</exception>
			virtual int LastIndexOf(IFeature ^item, int index);

			/// <summary>
			/// Searches for the specified object and returns the zero-based index of the last occurrence within the entire EventList&lt;IFeature&gt;.
			/// </summary>
			/// <param name="item">The object to locate in the EventList&lt;IFeature&gt;. The value can be null for reference types.</param>
			/// <returns>The zero-based index of the last occurrence of item within the entire the EventList&lt;IFeature&gt;, if found; otherwise, �1.</returns>
			virtual int LastIndexOf(IFeature ^item);



			#pragma endregion

			#pragma region Remove

			/// <summary>
			/// Removes the first occurrence of a specific object from the System.Collections.Generic.List&lt;IFeature&gt;.
			/// </summary>
			/// <param name="item">The object to remove from the System.Collections.Generic.List&lt;IFeature&gt;. The value can be null for reference types.</param>
			/// <returns>true if item is successfully removed; otherwise, false. This method also returns false if item was not
			/// found in the System.Collections.Generic.List&lt;IFeature&gt;.</returns>
			/// <exception cref="System.ApplicationException">Unable to remove while the ReadOnly property is set to true.</exception>
			virtual bool Remove(IFeature ^item);

			/// <summary>
			/// Removes the all the elements that match the conditions defined by the specified predicate.
			/// </summary>
			/// <param name="match">The System.Predicate&lt;IFeature&gt; delegate that defines the conditions of the elements to remove.</param>
			/// <returns>The number of elements removed from the EventList&lt;IFeature&gt;</returns>
			/// <exception cref="System.ArgumentNullException">match is null.</exception>
			/// <exception cref="System.ApplicationException">Unable to remove while the ReadOnly property is set to true.</exception>
			virtual int RemoveAll(Predicate<IFeature^> ^match);

			/// <summary>
			/// Removes the element at the specified index of the System.Collections.Generic.List&lt;IFeature&gt;.
			/// </summary>
			/// <param name="index">The zero-based index of the element to remove.</param>
			/// <exception cref="System.ApplicationException">Unable to remove while the ReadOnly property is set to true.</exception>
			virtual void RemoveAt(int index);

			/// <summary>
			/// Removes a range of elements from the EventList&lt;IFeature&gt;.
			/// </summary>
			/// <param name="index">The zero-based starting index of the range of elements to remove.</param>
			/// <param name="count">The number of elements to remove.</param>
			/// <exception cref="System.ArgumentOutOfRangeException">index is less than 0.-or-count is less than 0.</exception>
			/// <exception cref="System.ArgumentException">index and count do not denote a valid range of elements in the EventList&lt;IFeature&gt;.</exception>
			/// <exception cref="System.ApplicationException">Unable to remove while the ReadOnly property is set to true.</exception>
			virtual void RemoveRange(int index, int count);

			#pragma endregion

			/// <summary>
			/// Resumes events
			/// </summary>
			virtual void ResumeEvents() sealed;


			#pragma region Reverse


			/// <summary>
			/// Reverses the order of the elements in the specified range.
			/// </summary>
			/// <param name="index">The zero-based starting index of the range to reverse.</param>
			/// <param name="count">The number of elements in the range to reverse.</param>
			/// <exception cref="System.ArgumentException">index and count do not denote a valid range of elements in the EventList&lt;IFeature&gt;.</exception>
			/// <exception cref="System.ArgumentOutOfRangeException">index is less than 0.-or-count is less than 0.</exception>
			/// <exception cref="System.ApplicationException">Unable to reverse while the ReadOnly property is set to true.</exception>
			virtual void Reverse(int index, int count);

			/// <summary>
			/// Reverses the order of the elements in the entire EventList&lt;IFeature&gt;.
			/// </summary>
			/// <exception cref="System.ApplicationException">Unable to reverse while the ReadOnly property is set to true.</exception>
			virtual void Reverse();

			#pragma endregion



			#pragma region Sort

			/// <summary>
			/// Sorts the elements in the entire EventList&lt;IFeature&gt; using the specified System.Comparison&lt;IFeature&gt;.
			/// </summary>
			/// <param name="comparison">The System.Comparison&lt;IFeature&gt; to use when comparing elements.</param>
			/// <exception cref="System.ArgumentException">The implementation of comparison caused an error during the sort. For example, comparison might not return 0 when comparing an item with itself.</exception>
			/// <exception cref="System.ArgumentNullException">comparison is null.</exception> 
			/// <exception cref="System.ApplicationException">Unable to sort while the ReadOnly property is set to true.</exception>
			virtual void Sort(Comparison<IFeature^> ^comparison);

			/// <summary>
			/// Sorts the elements in a range of elements in EventList&lt;IFeature&gt; using the specified comparer.
			/// </summary>
			/// <param name="index"> The zero-based starting index of the range to sort.</param>
			/// <param name="count">The length of the range to sort.</param>
			/// <param name="comparer">The System.Collections.Generic.IComparer&lt;IFeature&gt; implementation to use when comparing elements, or null to use the default comparer System.Collections.Generic.Comparer&lt;IFeature&gt;.Default.</param>
			/// <exception cref="System.ArgumentException">index and count do not specify a valid range in the EventList&lt;IFeature&gt;.-or-The implementation of comparer caused an error during the sort. For example, comparer might not return 0 when comparing an item with itself.</exception>
			/// <exception cref="System.ArgumentOutOfRangeException">index is less than 0.-or-count is less than 0.</exception>
			/// <exception cref="System.InvalidOperationException"> comparer is null, and the default comparer
			/// System.Collections.Generic.Comparer&lt;IFeature&gt;.Default cannot find implementation of the System.IComparable&lt;IFeature&gt;
			/// generic interface or the System.IComparable interface for type IFeature.</exception>
			/// <exception cref="System.ApplicationException">Unable to sort while the ReadOnly property is set to true.</exception>
			virtual void Sort(int index, int count, IComparer<IFeature^> ^comparer);

			/// <summary>
			/// Sorts the elements in the entire TopoGraphicxGIS.Interfaces.Framework.IEventList&lt;IFeature&gt; using the specified comparer.
			/// </summary>
			/// <param name="comparer"> The System.Collections.Generic.IComparer&lt;IFeature&gt; implementation to use when comparing elements, or null to use the default comparer System.Collections.Generic.Comparer&lt;IFeature&gt;.Default.</param>
			/// <exception cref="System.ArgumentException">The implementation of comparer caused an error during the sort. For example, comparer might not return 0 when comparing an item with itself.</exception>
			/// <exception cref="System.InvalidOperationException">comparer is null, and the default comparer System.Collections.Generic.Comparer&lt;IFeature&gt;.Default cannot find implementation of the System.IComparable&lt;IFeature&gt; generic interface or the System.IComparable interface for type IFeature.</exception>
			/// <exception cref="System.ApplicationException">Unable to sort while the ReadOnly property is set to true.</exception>
			virtual void Sort(IComparer<IFeature^> ^comparer);

			/// <summary>
			/// Sorts the elements in the entire TopoGraphicxGIS.Interfaces.Framework.IEventList&lt;IFeature&gt; using the default comparer.
			/// </summary>
			/// <exception cref="System.InvalidOperationException">The default comparer System.Collections.Generic.Comparer&lt;IFeature&gt;.Default cannot find an implementation of the System.IComparable&lt;IFeature&gt; generic interface or the System.IComparable interface for type IFeature.</exception>
			/// <exception cref="System.ApplicationException">Unable to sort while the ReadOnly property is set to true.</exception>
			virtual void Sort();

			#pragma endregion

			/// <summary>
			/// Temporarilly disables events
			/// </summary>
			virtual void SuspendEvents() sealed;

			/// <summary>
			/// Copies the elements of the TopoGraphicxGIS.Interfaces.Framework.IEventList&lt;IFeature&gt; to a new array.
			/// </summary>
			/// <returns>An array containing copies of the elements of the TopoGraphicxGIS.Interfaces.Framework.IEventList&lt;IFeature&gt;.</returns>
			virtual array<IFeature^> ^ToArray();

			/// <summary>
			/// Gets the internal list of features.  This is quite fast in this case because
			/// the actual internal data store is a list.  This does not create a new collection.
			/// </summary>
			/// <returns>The internal list.</returns>
			virtual List<IFeature^> ^ToList();

			/// <summary>
			/// Sets the capacity to the actual number of elements in the TopoGraphicxGIS.Interfaces.Framework.IEventList&lt;IFeature&gt;, if that number is less than a threshold value.
			/// </summary>
			virtual void TrimExcess();

			/// <summary>
			/// Determines whether every element in the TopoGraphicxGIS.Interfaces.Framework.IEventList&lt;IFeature&gt; matches the conditions defined by the specified predicate.
			/// </summary>
			/// <param name="match">The System.Predicate&lt;IFeature&gt; delegate that defines the conditions to check against the elements.</param>
			/// <returns>true if every element in the TopoGraphicxGIS.Interfaces.Framework.IEventList&lt;IFeature&gt; matches the conditions defined by the specified predicate; otherwise, false. If the list has no elements, the return value is true.</returns>
			/// <exception cref="System.ArgumentNullException">match is null.</exception>
			virtual bool TrueForAll(Predicate<IFeature^> ^match);

			#pragma endregion




			#pragma region Properties

			/// <summary>
			/// Gets or sets the total number of elements the internal data structure can hold without resizing.
			/// </summary>
			/// <returns>
			/// The number of elements that the TopoGraphicxGIS.Interfaces.Framework.IEventList&lt;IFeature&gt; can contain before resizing is required.
			/// </returns>
			/// <exception cref="System.ArgumentOutOfRangeException">TopoGraphicxGIS.Interfaces.Framework.IEventList&lt;IFeature&gt;.Capacity is set to a value that is less than TopoGraphicxGIS.Interfaces.Framework.IEventList&lt;IFeature&gt;.Count.</exception>
			property int Capacity
			{
				virtual int get();
				virtual void set(int value);
			}

			/// <summary>
			/// Gets the count of the members in the list
			/// </summary>
			property int Count
			{
				virtual int get();
			}



			/// <summary>
			/// The default, indexed value of type IFeature
			/// </summary>
			/// <param name="index">The numeric index</param>
			/// <returns>An object of type IFeature corresponding to the index value specified</returns>
			property IFeature ^default[int]
			{
				virtual IFeature ^get(int index);
				virtual void set(int index, IFeature ^value);
			}

			/// <summary>
			/// Gets a boolean property indicating whether this list can be written to.
			/// </summary>
			property bool IsReadOnly
			{
				virtual bool get() sealed;
			}

			/// <summary>
			/// If this is false, then features will be added to the list without copying over attribute table information.
			/// This will allow the attributes to be loaded in a more on-demand later.
			/// </summary>
			property bool IncludeAttributes
			{
				virtual bool get() sealed;
				virtual void set(bool value) sealed;
			}

			#pragma endregion

			#pragma region Protected Methods

			/// <summary>
			/// Occurs each time a feature is added to the list.  This should only be called
			/// if suspend events is false.
			/// </summary>
			/// <param name="feature">The feature that was added.</param>
		protected:
			virtual void OnFeatureAdded(IFeature ^feature);

			/// <summary>
			/// Occurs each time a feature is removed from the list.  This should only be 
			/// called if suspend events is false.
			/// </summary>
			/// <param name="feature">he feature that was removed</param>
			virtual void OnFeatureRemoved(IFeature ^feature);


			#pragma endregion





		};

	}
}
