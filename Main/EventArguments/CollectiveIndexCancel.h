#pragma once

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
		public ref class CollectiveIndexCancel : System::ComponentModel::CancelEventArgs
		{

		private:
			System::Collections::Generic::IEnumerable<T> ^_collection;
			int _index = -1;

			#pragma region Methods

			/// <summary>
			/// Creates a new instance of a ListEventArgs class
			/// </summary>
			/// <param name="inCollection">the IEnumerable&lt;T&gt; responsible for the event</param>
			/// <param name="inIndex">the Integer index associated with this event</param>
		public:
			CollectiveIndexCancel(System::Collections::Generic::IEnumerable<T> ^inCollection, int inIndex)
			{
				_collection = inCollection;
				_index = inIndex;
			}



			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets the IEnumerable&lt;T&gt; collection involved in this event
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

			/// <summary>
			/// Gets the integer index in the IEventList where this event occured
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
