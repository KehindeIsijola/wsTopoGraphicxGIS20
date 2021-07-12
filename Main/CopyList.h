#pragma once

#include "BaseList.h"
#include "ICopyList.h"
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
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/9/2009 2:46:54 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;


namespace TopoGraphicxGIS
{
	namespace Main
	{


		/// <summary>
		/// A Copy list is something that is specifically designed to allow internal items
		/// to be cloned.
		/// </summary>
		generic<typename T> where T: ref class
		[Serializable]
		public ref class CopyList : BaseList<T>, ICopyList<T>
		{




			#pragma region Methods



			/// <summary>
			/// Returns a duplicate of this entire list, where each item has been cloned
			/// if it implements ICloneable.  Otherwise, the values will be a shallow copy.
			/// </summary>
			/// <returns></returns>
		public:
			virtual Object ^Clone() sealed
			{
				CopyList<T> ^result = dynamic_cast<CopyList<T>^>(MemberwiseClone());
				OnCopy(result);
				return result;

			}

			/// <summary>
			/// This copies any individual members of the list.  If the item can be 
			/// cloned, then it copies the cloned item.  Otherwise it copies the 
			/// regular item.  This method can be overridden to handle special behavior
			/// in sub-classes.
			/// </summary>
			/// <param name="copy"></param>
		protected:
			virtual void OnCopy(CopyList<T> ^copy)
			{
				copy->InnerList = gcnew List<T>();
				for each (T item in InnerList)
				{
					ICloneable ^c = Global::SafeCastTo<ICloneable^>(item);
					if (c != nullptr)
					{
						T value = Global::SafeCastTo<T>(c->Clone());
						copy->Add(value);
					}
					else
					{
						copy->Add(item);
					}
				}

			}




			#pragma endregion





		};
	}
}
