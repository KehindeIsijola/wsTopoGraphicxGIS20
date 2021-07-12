#pragma once

#include "ITextSymbolGroupCollection.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class ITextSymbolGroup; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ILabel; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 11/18/2008 9:33:22 AM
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
	namespace Drawing
	{


		/// <summary>
		/// TextSymbolGroupCollection
		/// </summary>
		public ref class TextSymbolGroupCollection : ITextSymbolGroupCollection
		{
			#pragma region Private Variables

		private:
			List<ITextSymbolGroup^> ^_list;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of TextSymbolGroupCollection
			/// </summary>
		public:
			TextSymbolGroupCollection();

			/// <summary>
			/// This will automatically set up the list, stripping out the unique symbols and
			/// associating each integer label with a specific symbol.  This will also add
			/// event handlers to the "SymbolChanged" events on the labels, so that it can 
			/// update the groupings as symbols are changed.  "Selection" symbol groups are
			/// dependent on the regular symbol groups.  When a new "regular" group is created,
			/// the selection symbolizer of the first member is used to define the symbolizer
			/// of the group.
			/// </summary>
			/// <param name="labels">The labels</param>
			TextSymbolGroupCollection(IList<ILabel^> ^labels);


			#pragma endregion





			#pragma region IList<ITextSymbolGroup> Members

			/// <summary>
			/// Returns the integer index of the specified item in the list
			/// </summary>
			/// <param name="item">The ITextSymbolGroup to investigate</param>
			/// <returns></returns>
			virtual int IndexOf(ITextSymbolGroup ^item) sealed;

			/// <summary>
			/// Inserts a new item at the specified index in the list
			/// </summary>
			/// <param name="index">The integer index to insert the item into</param>
			/// <param name="item">The ITextSymbolGroup to insert into the list</param>
			virtual void Insert(int index, ITextSymbolGroup ^item) sealed;

			/// <summary>
			/// Removes the ITextSymbolGroup at the specified index
			/// </summary>
			/// <param name="index">The integer index to remove the item from</param>
			virtual void RemoveAt(int index) sealed;

			/// <summary>
			/// Gets or sets the ITextSymbolGroup that is at the specified index
			/// </summary>
			/// <param name="index">The zero-based integer index of the ITextSymbolGroup</param>
			/// <returns>A valid ItextSymbolGroup that is required for fish.</returns>
			property ITextSymbolGroup ^default[int]
			{
				ITextSymbolGroup ^get(int index);
				void set(int index, ITextSymbolGroup ^value);
			}

			#pragma endregion

			#pragma region ICollection<ITextSymbolGroup> Members

			/// <summary>
			/// Adds the specified item to the end of the list
			/// </summary>
			/// <param name="item">The ITextSymbolGroup to add to the list</param>
			virtual void Add(ITextSymbolGroup ^item) sealed;

			/// <summary>
			/// Clears the list of the current members
			/// </summary>
			virtual void Clear() sealed;

			/// <summary>
			/// Returns true if the specified item is found within the list.
			/// </summary>
			/// <param name="item">Gets or sets whether the item is returned.</param>
			/// <returns>Boolean, true if the item was found.</returns>
			virtual bool Contains(ITextSymbolGroup ^item) sealed;

			/// <summary>
			/// Copies the members of this list into the specified array starting with the specified index in the destination array.
			/// </summary>
			/// <param name="array">The array of ITextSymbolGroup</param>
			/// <param name="arrayIndex">The zero based integer index in the destination array where copying should begin</param>
			virtual void CopyTo(array<ITextSymbolGroup^> ^array_Renamed, int arrayIndex) sealed;

			/// <summary>
			/// Gets the integer count of the members in the list
			/// </summary>
			property int Count
			{
				virtual int get() sealed;
			}

			/// <summary>
			/// Gets whether or not this collection is read only, this returns false
			/// </summary>
			property bool IsReadOnly
			{
				virtual bool get() sealed;
			}

			/// <summary>
			/// Removes the specified member from the list
			/// </summary>
			/// <param name="item">The ITextSymbolGroup to remove from the list</param>
			/// <returns>Boolean, true if the item was successfully found and removed</returns>
			virtual bool Remove(ITextSymbolGroup ^item) sealed;

			#pragma endregion

			#pragma region IEnumerable<ITextSymbolGroup> Members

			/// <summary>
			/// Returns an Enumerator for cycling through the members of this list.
			/// </summary>
			/// <returns>An IEnumerator</returns>
			virtual IEnumerator<ITextSymbolGroup^> ^GetEnumerator() sealed;

			#pragma endregion

			#pragma region IEnumerable Members

			virtual System::Collections::IEnumerator ^System_Collections_IEnumerable_GetEnumerator() sealed = System::Collections::IEnumerable::GetEnumerator;

			#pragma endregion
		};
	}
}
