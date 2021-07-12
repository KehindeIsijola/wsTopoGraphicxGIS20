#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Data { ref class DoubleRaster; } }
namespace TopoGraphicxGIS { namespace Data { ref class IRaster; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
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
// The Original Code is from TopoGraphicxGIS.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/23/2008 1:01:37 PM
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
	namespace Data
	{


		/// <summary>
		/// The goal of this list is to be polymorphic.  In a setting where you have an IList of the IRaster interface,
		/// it will behave like that.  If, on the otherhand, the variable is defined as a List of type specific rasters,
		/// it will function as that type of list.  It's primary mode of operation should be as a type-specific list.
		/// </summary>
		private ref class DoubleRasterList : IList<IRaster^>, IList<DoubleRaster^>
		{

			#pragma region Private Variables

		private:
			List<DoubleRaster^> ^_list;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of RasterList
			/// </summary>
		public:
			DoubleRasterList();

			#pragma endregion


			// ------------------------------- TYPE SPECIFIC REGION -------------------------------

			#pragma region IList<DoubleRaster> Members

			/// <summary>
			/// Determines the index of a specific DoubleRaster in this RasterList
			/// </summary>
			/// <param name="item">a specific DoubleRaster to locate in the RasterList</param>
			/// <returns>The integer index of the value to find</returns>
			virtual int IndexOf(DoubleRaster ^item) sealed;

			/// <summary>
			/// Inserts a new DoubleRaster into this RasterList
			/// </summary>
			/// <param name="index">The zero-based, integer index where to insert the value.</param>
			/// <param name="item">The DoubleRaster to insert into the list.</param>
			virtual void Insert(int index, DoubleRaster ^item) sealed;

			/// <summary>
			/// Removes the DoubleRaster from the specified index location
			/// </summary>
			/// <param name="index">The zero-based, integer index to remove </param>
			virtual void RemoveAt(int index) sealed;

			/// <summary>
			/// Gets or sets the DoubleRaster at the specified index
			/// </summary>
			/// <param name="index">The zero-based integer index to access the DoubleRaster of</param>
			/// <returns>The DoubleRaster at the specified index</returns>
			property DoubleRaster ^default[int]
			{
				DoubleRaster ^get(int index);
				void set(int index, DoubleRaster ^value);
			}

			#pragma endregion

			#pragma region ICollection<Raster<T,Calc>> Members

			/// <summary>
			/// Adds a new DoubleRaster to this RasterList
			/// </summary>
			/// <param name="item">The DoubleRaster to add to the end of the list</param>
			virtual void Add(DoubleRaster ^item) sealed;

			/// <summary>
			/// Clears all the members from this RasterList
			/// </summary>
			virtual void Clear() sealed;

			/// <summary>
			/// Tests this RasterList to determine if the specified DoubleRaster is in the list
			/// </summary>
			/// <param name="item">the DoubleRaster to test.</param>
			/// <returns>Boolean, true if the specified DoubleRaster is in the RasterList</returns>
			virtual bool Contains(DoubleRaster ^item) sealed;

			/// <summary>
			/// Copies all the DoubleRaster elements from this RasterList into the specified array, starting at the arrayIndex position in the array.
			/// </summary>
			/// <param name="array">The array of DoubleRaster to add items to.</param>
			/// <param name="arrayIndex">Specifies the location in the array to start pasting values.</param>
			virtual void CopyTo(array<DoubleRaster^> ^array_Renamed, int arrayIndex) sealed;

			/// <summary>
			/// Gets the count of items in this RasterList
			/// </summary>
			property int Count
			{
				virtual int get() sealed;
			}

			/// <summary>
			/// Gets whether or not this list is read only.
			/// </summary>
			property bool IsReadOnly
			{
				virtual bool get() sealed;
			}

			/// <summary>
			/// Removes the specified DoubleRaster from this list.  This will return true if
			/// the item was successfully removed, and false otherwise.
			/// </summary>
			/// <param name="item">The DoubleRaster to remove from this RasterList.</param>
			/// <returns>Boolean, true if the item was successfully removed from the list.</returns>
			virtual bool Remove(DoubleRaster ^item) sealed;

			#pragma endregion

			#pragma region IEnumerable<Raster<T,Calc>> Members

			/// <summary>
			/// Creates an enumerator for cycling through this RasterList.
			/// </summary>
			/// <returns>An IEnumerator of DoubleRaster members.</returns>
			virtual IEnumerator<DoubleRaster^> ^GetEnumerator() sealed;

			#pragma endregion

			#pragma region IEnumerable Members

			/// <summary>
			/// Returns the type specific enumerator as a generic IEnumerator that will increment through this list. 
			/// </summary>
			/// <returns></returns>
			virtual System::Collections::IEnumerator ^System_Collections_IEnumerable_GetEnumerator() sealed = System::Collections::IEnumerable::GetEnumerator;

			#pragma endregion


			// --------------------------- NON - Type SPECIFIC -----------------------

			#pragma region IList<IRaster> Members

			virtual int IList_IndexOf(IRaster ^item) sealed = IList<IRaster>::IndexOf;

			virtual void IList_Insert(int index, IRaster ^item) sealed = IList<IRaster>::Insert;

			virtual void IList_RemoveAt(int index) sealed = IList<IRaster>::RemoveAt;

			property IRaster ^default_IList[int]
			{
				virtual IRaster ^get(int index) sealed = IList::default::get;
				virtual void set(int index, IRaster ^value) sealed = IList::default::set;
			}

			#pragma endregion

			#pragma region ICollection<IRaster> Members

			virtual void ICollection_Add(IRaster ^item) sealed = ICollection<IRaster>::Add;

			virtual void ICollection_Clear() sealed = ICollection<IRaster>::Clear;

			virtual bool ICollection_Contains(IRaster ^item) sealed = ICollection<IRaster>::Contains;

			virtual void ICollection_CopyTo(array<IRaster^> ^array_Renamed, int arrayIndex) sealed = ICollection<IRaster>::CopyTo;

			property int ICollection_Count
			{
				virtual int get() sealed = ICollection::Count::get;
			}

			property bool ICollection_IsReadOnly
			{
				virtual bool get() sealed = ICollection::IsReadOnly::get;
			}

			virtual bool ICollection_Remove(IRaster ^item) sealed = ICollection<IRaster>::Remove;

			#pragma endregion

			#pragma region IEnumerable<IRaster> Members

			virtual IEnumerator<IRaster^> ^IEnumerable_GetEnumerator() sealed = IEnumerable<IRaster>::GetEnumerator;

			#pragma endregion
		};
	}
}
