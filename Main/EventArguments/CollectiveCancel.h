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
		/// The same as a ListEventArgs, but provides an option to cancel the event
		/// </summary>
		generic<typename T>
		public ref class CollectiveCancel : System::ComponentModel::CancelEventArgs
		{

		private:
			System::Collections::Generic::IEnumerable<T> ^_collection;


			#pragma region Methods

			/// <summary>
			/// Creates a new instance of a ListEventArgs class
			/// </summary>
			/// <param name="inCollection">the IEnumerable&lt;T&gt; responsible for the event</param>
		public:
			CollectiveCancel(System::Collections::Generic::IEnumerable<T> ^inCollection)
			{
				_collection = inCollection;
			}



			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets the list item being referenced by this event
			/// </summary>
			property System::Collections::Generic::IEnumerable<T> ^Collection
			{
				System::Collections::Generic::IEnumerable<T> ^get()
				{
					return _collection;
				}
			protected:
				void set(System::Collections::Generic::IEnumerable<T> ^value)
				{
					_collection = value;
				}
			}


			#pragma endregion
		};
	}
}
