#pragma once

#include "INamedList.h"
#include "Global.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/29/2009 9:20:13 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Main
	{


		/// <summary>
		/// A named list preserves a 1:1 mapping between names and items.  It can be used to
		/// reference information in either direction.  It essentially provides a string
		/// handle for working with generic typed ILists.  This cannot instantiate new
		/// items.  (Creating a default T would not work, for instance, for an interface).
		/// </summary>
		generic<typename T>
		public ref class NamedList : INamedList
		{
			#pragma region Private Variables

		private:
			IList<T> ^_list; // determines order
			String ^_baseName;
			Dictionary<String^, T> ^_items; // search by name
			Dictionary<T, String^> ^_names; // search by item

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of NamedList
			/// </summary>
		public:
			NamedList()
			{
				_list = gcnew List<T>(); // default setting
				_items = gcnew Dictionary<String^, T>();
				_names = gcnew Dictionary<T, String^>();
			}

			/// <summary>
			/// Creates a new instance of a named list.
			/// </summary>
			/// <param name="values">The values to use for the content.</param>
			NamedList(IList<T> ^values)
			{
				_list = values;
				_items = gcnew Dictionary<String^, T>();
				_names = gcnew Dictionary<T, String^>();
				RefreshNames();
			}

			/// <summary>
			/// Creates a new instance of a named list.
			/// </summary>
			/// <param name="values">The values to use for the content.</param>
			/// <param name="baseName">The string that should preceed the numbering to describe the individual items.</param>
			NamedList(IList<T> ^values, String ^baseName)
			{
				_list = values;
				_items = gcnew Dictionary<String^, T>();
				_names = gcnew Dictionary<T, String^>();
				_baseName = baseName;
				RefreshNames();
			}

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Re-orders the list so that the index of the specifeid item is lower,
			/// and threfore will be drawn earlier, and therefore should appear
			/// in a lower position on the list.
			/// </summary>
			/// <param name="name"></param>
			virtual void Demote(String ^name) sealed
			{
				Demote(_items[name]);
			}

			/// <summary>
			/// Re-orders the list so that this item appears closer to the 0 index.
			/// </summary>
			/// <param name="item"></param>
			void Demote(T item)
			{
				int index = _list->IndexOf(item);
				if (index == -1)
				{
					return;
				}
				if (index == 0)
				{
					return;
				}
				_list->RemoveAt(index);
				_list->Insert(index - 1, item);
			}

			/// <summary>
			/// Gets the string name for the specified item
			/// </summary>
			/// <param name="item">The item of type T to find the name for</param>
			/// <returns>The string name corresponding to the specified item.</returns>
			String ^GetName(T item)
			{
				if (_names->ContainsKey(item))
				{
					return _names[item];
				}
				return nullptr;
			}

			/// <summary>
			/// Gets the name of the item corresponding 
			/// </summary>
			/// <param name="value">The item cast as an object.</param>
			/// <returns>The string name of the specified object, or null if the cast fails.</returns>
			virtual String ^GetNameOfObject(Object ^value) sealed
			{
				T item = Global::SafeCastTo<T>(value);
				if (item == nullptr)
				{
					return nullptr;
				}
				return GetName(item);
			}

			/// <summary>
			/// Gets the item with the specified name as an object.  
			/// This enables the INamedList to work with items even 
			/// if it doesn't know the strong type.
			/// </summary>
			/// <param name="name">The string name of the item to retrieve</param>
			/// <returns>The actual item cast as an object.</returns>
			virtual Object ^GetItem(String ^name) sealed
			{
				return dynamic_cast<Object^>(this[name]);
			}

			/// <summary>
			/// Gets or sets the item corresponding to the specified name.  Setting this
			/// will re-use the same name and position in the list, but set a new object.
			/// </summary>
			/// <param name="name">The string name of the item to obtain</param>
			/// <returns>The item of type T corresponding to the specified name</returns>
			property T default[String^]
			{
				T get(String ^name)
				{
					if (_items->ContainsKey(name))
					{
						return _items[name];
					}
					return T();
				}
				void set(String ^name, T value)
				{
					T oldItem = _items[name];
					_names->Remove(oldItem);
					int index = _list->IndexOf(oldItem);
					_list->RemoveAt(index);
					_list->Insert(index, value);
					_items[name] = value;
					_names->Add(value, name);
				}
			}

			/// <summary>
			/// Gets the list of names for the items currently stored in the list,
			/// in the sequence defined by the list of items.
			/// </summary>
			virtual array<String^> ^GetNames() sealed
			{
				List<String^> ^result = gcnew List<String^>();
				for each (T item in _list)
				{
					if (_names->ContainsKey(item) == false)
					{
						RefreshNames();
						break;
					}
				}
				for each (T item in _list)
				{
					result->Add(_names[item]);
				}
				return result->ToArray();
			}

			/// <summary>
			/// Re-orders the list so that the index of the specified item is higher,
			/// and therefore will be drawn later, and therefore should appear
			/// in a higher position on the list.
			/// </summary>
			/// <param name="name"></param>
			virtual void Promote(String ^name) sealed
			{
				Promote(_items[name]);
			}

			/// <summary>
			/// Re-orders the list so that the index of the specified item is higher,
			/// and therefore will be drawn later, and therefore should appear
			/// in a higher position on the list.
			/// </summary>
			/// <param name="item"></param>
			void Promote(T item)
			{
				int index = _list->IndexOf(item);
				if (index == -1)
				{
					return;
				}
				if (index == _list->Count - 1)
				{
					return;
				}
				_list->RemoveAt(index);
				_list->Insert(index + 1, item);
			}

			/// <summary>
			/// Updates the names to match the current set of actual items.
			/// </summary>
			virtual void RefreshNames() sealed
			{
				// When re-ordering, we want to keep the name like category 0 the same,
				// so we can't just clear the values.  Instead, to see the item move,
				// the name has to stay with the item.
				List<T> ^deleteItems = gcnew List<T>();
				for each (T item in _names->Keys)
				{
					if (_list->Contains(item) == false)
					{
						deleteItems->Add(item);
					}
				}
				for each (T item in deleteItems)
				{
					_names->Remove(item);
				}
				List<String^> ^deleteNames = gcnew List<String^>();
				for each (String ^name in _items->Keys)
				{
					if (_names->ContainsValue(name) == false)
					{
						deleteNames->Add(name);
					}
				}
				for each (String ^name in deleteNames)
				{
					_items->Remove(name);
				}

				for each (T item in _list)
				{
					if (_names->ContainsKey(item) == false)
					{
						String ^name = BaseName + 0;
						int i = 1;
						while (_items->ContainsKey(name))
						{
							name = BaseName + i;
							i++;
						}
						_names->Add(item, name);
						_items->Add(name, item);
					}
				}
			}

			/// <summary>
			/// Removes the item with the specified name from the list.
			/// </summary>
			/// <param name="name">The string name of the item to remove</param>
			virtual void Remove(String ^name) sealed
			{
				Remove(_items[name]);
			}

			/// <summary>
			/// Removes the specified item
			/// </summary>
			/// <param name="item">The item to remove.</param>
			void Remove(T item)
			{
				_list->Remove(item);
				RefreshNames();
			}

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the base name to use for naming items
			/// </summary>
			property String ^BaseName
			{
				virtual String ^get() sealed
				{
					return _baseName;
				}
				virtual void set(String ^value) sealed
				{
					_baseName = value;
				}
			}

			/// <summary>
			/// Gets the list of actual items.  This is basically a reference copy of
			/// the actual collection of items to be contained in this named list.
			/// </summary>
			property IList<T> ^Items
			{
				IList<T> ^get()
				{
					return _list;
				}
				void set(IList<T> ^value)
				{
					_list = value;
				}
			}

			/// <summary>
			/// Gets the count of the items in the list.
			/// </summary>
			property int Count
			{
				virtual int get() sealed
				{
					return _items->Count;
				}
			}



			#pragma endregion



		};
	}
}
