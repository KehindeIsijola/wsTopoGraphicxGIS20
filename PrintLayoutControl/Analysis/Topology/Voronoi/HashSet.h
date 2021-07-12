#pragma once

using namespace System;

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
// The Original Code is from a code project example:
// http://www.codeproject.com/KB/recipes/fortunevoronoi.aspx
// which is protected under the Code Project Open License
// http://www.codeproject.com/info/cpol10.aspx
//
// The Initial Developer to integrate this code into MapWindow 6.0 is Ted Dunsford.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
// Name              |   Date             |   Comments
// ------------------|--------------------|---------------------------------------------------------
// Benjamin Dittes   | August 10, 2005    |  Authored original code for working with laser data
// Ted Dunsford      | August 26, 2009    |  Changed some formatting and used a generic collection
//********************************************************************************************************
using namespace System::Collections;
using namespace System::Collections::Generic;

namespace MapWindow
{
	namespace Analysis
	{
		/// <summary>
		/// The HashSet is a dictionary that provides the optimized 
		/// </summary>
		generic<typename T>
		public ref class HashSet : ICollection<T>
		{

		private:
			initonly Dictionary<T, T> ^_h = gcnew Dictionary<T, T>();

			///<summary>
			/// Adds the specified object to the hash set collection
			///</summary>
			///<param name="item">The object to add</param>
		public:
			virtual void Add(T item) sealed
			{
				_h->Add(item, item);
			}

			/// <summary>
			/// Gets the enumerator of the items in the set
			/// </summary>
			/// <returns></returns>
			virtual IEnumerator<T> ^GetEnumerator() sealed
			{
				return _h->Keys->GetEnumerator();
			}


			/// <summary>
			/// Gets the integer count of members in this set
			/// </summary>
			property int Count
			{
				virtual int get() sealed
				{
					return _h->Count;
				}
			}


			/// <summary>
			/// Copies the members of this hash set to the specified array, starting at the specified index
			/// </summary>
			/// <param name="array"></param>
			/// <param name="index"></param>
			virtual void CopyTo(array<T> ^array_Renamed, int index) sealed
			{
				_h->Keys->CopyTo(array_Renamed,index);
			}



			#pragma region ICollection<T> Members

			/// <summary>
			/// Clears the entire set
			/// </summary>
			virtual void Clear() sealed
			{
				_h->Clear();
			}

			/// <summary>
			/// Gets a boolean indicating if the specified item is in the set
			/// </summary>
			/// <param name="item"></param>
			/// <returns></returns>
			virtual bool Contains(T item) sealed
			{
				return _h->ContainsKey(item);
			}

			/// <summary>
			/// These sets can be modified
			/// </summary>
			property bool IsReadOnly
			{
				virtual bool get() sealed
				{
					return false;
				}
			}

			/// <summary>
			/// Removes the specified item
			/// </summary>
			/// <param name="item"></param>
			/// <returns></returns>
			virtual bool Remove(T item) sealed
			{
				return _h->Remove(item);
			}

			#pragma endregion

			#pragma region IEnumerable Members

			virtual IEnumerator ^IEnumerable_GetEnumerator() sealed = IEnumerable::GetEnumerator
			{
				return _h->Keys->GetEnumerator();
			}

			#pragma endregion
		};
	}
}
