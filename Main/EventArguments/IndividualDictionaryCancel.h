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
		/// Contains properties for both a specified item and an integer index
		/// as well as the option to cancel.
		/// </summary>
		generic<typename TKey, typename TValue>
		public ref class IndividualDictionaryCancel : System::ComponentModel::CancelEventArgs
		{
			#pragma region Private Variables

		private:
			TValue _value;
			TKey _key;

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Creates a new instance of a ListEventArgs class
			/// </summary>
			/// <param name="inKey">The key that provides direct access to the value member being interacted with</param>
			/// <param name="inValue">an object that is being interacted with in the list</param>
		public:
			IndividualDictionaryCancel(TKey inKey, TValue inValue)
			{
				_value = inValue;
				_key = inKey;
			}




			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets the key for the member referenced by this event
			/// </summary>
			property TKey Key
			{
				TKey get()
				{
					return _key;
				}
			protected:
				void set(TKey value)
				{
					_key = value;
				}

			}

			/// <summary>
			/// Gets the specific item being accessed
			/// </summary>
			property TValue Value
			{
				TValue get()
				{
					return _value;
				}
				void set(TValue value)
				{
					_value = value;
				}
			}

			#pragma endregion
		};

	}
}
