#pragma once

using namespace System;

#include "ChangeEventList.h"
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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/20/2009 4:51:07 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Collections::Generic;


namespace TopoGraphicxGIS
{
	namespace Main
	{


		/// <summary>
		/// SubclassList is brilliant if I do say so myself.  Let's say you have a list of IPointCategory, which is a subclass of IFeatureCategory.
		/// You can't have a strong typed List that is both without creating a special class that can deal with the specific implementations of
		/// each.  So I was writing all of the stupid type specific collection classes, when in reality, I just needed a class like this
		/// that could handle the business logic.  Then specific instances can just inherit from this class, but specify the two types.
		/// </summary>
		/// <typeparam name="TBase">The base type that is inherited</typeparam>
		/// <typeparam name="TSub">The sub type that inherits from the base type</typeparam>
		generic<typename TBase, typename TSub> where TSub: ref class, TBase where TBase : class, IChangeItem
		public ref class SubclassList : ChangeEventList<TBase>, IChangeEventList<TSub>
		{

			#pragma region Enumerator

			/// <summary>
			/// I can't simply return the enumerator of the internal list because it would be the wrong type.
			/// Furthermore, I need to know both types so that I can cast them appropriately.
			/// </summary>
			/// <typeparam name="TB">The base type that is inherited</typeparam>
			/// <typeparam name="TS">The sub type that inherits from the base type</typeparam>
		public:
			generic<typename TB, typename TS> where TS: ref class, TB
			ref class SubclassListEnumerator : IEnumerator<TS>
			{
			private:
				initonly IEnumerator<TB> ^_internalEnumerator;

				/// <summary>
				/// Creates a new instance of the enumerator of the sub-type given an enumerator
				/// of the base type.
				/// </summary>
				/// <param name="internalEnumerator">The internal enumerator.</param>
			public:
				SubclassListEnumerator(IEnumerator<TB> ^internalEnumerator)
				{
					_internalEnumerator = internalEnumerator;
				}

				#pragma region IEnumerator<TSub> Members

				/// <summary>
				/// Gets the current member returned as type TSub.
				/// </summary>
				property TS Current
				{
					virtual TS get() sealed
					{
						return dynamic_cast<TS^>(_internalEnumerator->Current);
					}
				}
				property Object ^System_Collections_IEnumerator_Current
				{
					virtual Object ^get() sealed = System::Collections::IEnumerator::Current::get
					{
						return _internalEnumerator->Current;
					}
				}

				#pragma endregion

				#pragma region IDisposable Members

				/// <summary>
				/// Disposes any unmanaged memory objects
				/// </summary>
				~SubclassListEnumerator()
				{
					delete _internalEnumerator;
				}

				#pragma endregion

				#pragma region IEnumerator Members


				/// <summary>
				/// Advances the enumerator to the next position
				/// </summary>
				/// <returns>Boolean, false at the end of the list.</returns>
				virtual bool MoveNext() sealed
				{
					return _internalEnumerator->MoveNext();
				}

				/// <summary>
				/// Resets the enumerator to the beginning of the list
				/// </summary>
				virtual void Reset() sealed
				{
					_internalEnumerator->Reset();
				}

				#pragma endregion
			};


			#pragma endregion


			#pragma region Private Variables

			#pragma endregion

			#pragma region Constructors


			#pragma endregion


			#pragma region Methods

			/// <summary>
			/// Allows adding of the sub type
			/// </summary>
			/// <param name="item"></param>
		public:
			void Add(TSub item)
			{
				Add(dynamic_cast<TBase^>(item));
			}



			/// <summary>
			/// Adds the entire range of enumerable elements.
			/// </summary>
			/// <param name="items">The items to add</param>
			virtual void AddRange(IEnumerable<TSub> ^items) sealed
			{
				for each (TSub item in items)
				{
					Add(dynamic_cast<TBase^>(item));
				}
			}

			/// <summary>
			/// Tests to see if the list contains the specified item.
			/// </summary>
			/// <param name="item">The item to check the list for.</param>
			/// <returns>Boolean, true if the item is contained in the list.</returns>
			bool Contains(TSub item)
			{
				return Contains(dynamic_cast<TBase^>(item));
			}

			/// <summary>
			/// Copies each of the members to the specified array.  
			/// </summary>
			/// <param name="array">The array to copy items to.</param>
			/// <param name="arrayIndex">The zero based integer index in the destination array where the first item should be saved.</param>
			void CopyTo(array<TSub> ^array_Renamed, int arrayIndex)
			{
				int index = arrayIndex;
				for (int i = 0; i < Count; i++)
				{
					if (index > array_Renamed->GetUpperBound(0))
					{
						break;
					}
					array_Renamed[index] = dynamic_cast<TSub^>(ChangeEventList<TBase>::default[i]);
					index++;
				}
			}


			/// <summary>
			/// Gets an enumerator of type TSub for cycling through the list.
			/// </summary>
			/// <returns></returns>
			virtual IEnumerator<TSub> ^GetEnumerator() new sealed
			{
				return gcnew SubclassListEnumerator<TBase, TSub>(ChangeEventList<TBase>::GetEnumerator());
			}

			/// <summary>
			/// Gets the zero based integer index of the specified item of type TSub
			/// </summary>
			/// <param name="item">The item to obtain the index of</param>
			/// <returns>The zero based integer index of the specified item</returns>
			int IndexOf(TSub item)
			{
				return IndexOf(dynamic_cast<TBase^>(item));
			}

			/// <summary>
			/// inserts the specified item into the specified index
			/// </summary>
			/// <param name="index">The zero based integer index where insertion can take place</param>
			/// <param name="item">The item to insert of type TSub</param>
			void Insert(int index, TSub item)
			{
				ChangeEventList<TBase>::Insert(index, item);
			}

			/// <summary>
			/// Removes the specified item from the list.
			/// </summary>
			/// <param name="item">The item to remove</param>
			/// <returns>Boolean, true if the item was found in the list and removed</returns>
			bool Remove(TSub item)
			{
				return Remove(dynamic_cast<TBase^>(item));
			}

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the specific item in the list
			/// </summary>
			/// <param name="index"></param>
			/// <returns></returns>
			property TSub default[int]
			{
				TSub get(int index) new
				{
					return dynamic_cast<TSub^>(ChangeEventList<TBase>::default[index]);
				}
				void set(int index, TSub value) new
				{
					ChangeEventList<TBase>::default[index] = value;
				}
			}

			#pragma endregion













		};
	}
}
