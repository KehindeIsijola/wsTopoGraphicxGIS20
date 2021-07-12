#pragma once

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.Interfaces Alpha
// Description:  The core libraries for the TopoGraphicxGIS 6.0 project.
//
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is TopoGraphicxGIS.dll for the TopoGraphicxGIS 6.0 project
//
// The Initial Developer of this Original Code is Ted Dunsford. Created in August, 2007.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Collections::Generic;
using namespace System::Text;

namespace TopoGraphicxGIS
{
	namespace Main
	{
		/// <summary>
		/// Carries event arguments for the generic IEventList
		/// </summary>
		generic<typename T>
		public ref class IndividualIndex : System::EventArgs
		{
			/// <summary>
			/// The protected object internal to this list event args class
			/// </summary>
		private:
			T _listItem;
			int _index = -1;

			#pragma region Methods

			/// <summary>
			/// Creates a new instance of a ListEventArgs class
			/// </summary>
			/// <param name="inListItem">an object that is being interacted with in the list</param>
		public:
			IndividualIndex(T inListItem)
			{
				_listItem = ListItem;
			}

			/// <summary>
			/// Creates a new instance of a ListEventArgs class
			/// </summary>
			/// <param name="inListItem">The list item that the event belongs to</param>
			/// <param name="inIndex">The list index, if any, that is specified.</param>
			IndividualIndex(T inListItem, int inIndex)
			{
				_listItem = inListItem;
				_index = inIndex;
			}

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets the list item being referenced by this event
			/// </summary>
			property T ListItem
			{
				T get()
				{
					return _listItem;
				}
			protected:
				void set(T value)
				{
					_listItem = value;
				}
			}

			/// <summary>
			/// Gets the index for the ListItem
			/// </summary>
			property int Index
			{
				int get()
				{
					return _index;
				}
			protected:
				void set(int value)
				{
					_index = value;
				}

			}

			#pragma endregion



		};
	}
}
