#pragma once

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
		public ref class CollectiveIndex : System::EventArgs
		{

		private:
			System::Collections::Generic::IEnumerable<T> ^_collection;
			int _index = -1;


			#pragma region Methods

			/// <summary>
			/// Creates a new instance of a ListEventArgs class
			/// </summary>
			/// <param name="inCollection">The IEnumerable&lt;T&gt; specified during the event"/></param>
			/// <param name="inIndex">The integer index associated with this event</param>
		public:
			CollectiveIndex(System::Collections::Generic::IEnumerable<T> ^inCollection, int inIndex)
			{
				_index = inIndex;
				_collection = inCollection;
			}





			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets the IEnumerable&lt;T&gt; collection of items involved in this event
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
			/// Gets the index in the list where the event is associated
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
