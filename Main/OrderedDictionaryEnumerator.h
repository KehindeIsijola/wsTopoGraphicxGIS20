#pragma once

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Collections::Specialized;
using namespace System::Collections;
using namespace System::Text;

namespace TopoGraphicxGIS
{
	namespace Main
	{
			/// <summary>
			/// An enumerator for an EventDictionary
			/// </summary>
			generic<typename TKey, typename TValue>
			public ref class OrderedDictionaryEnumerator : System::Collections::IDictionaryEnumerator, IEnumerator<KeyValuePair<TKey, TValue>^>
			{
				#pragma region Variables

			private:
				IEnumerator<KeyValuePair<TKey, TValue>^> ^_listEnum;

				#pragma endregion

				#pragma region Constructor

				/// <summary>
				/// This should not be used directly, but rather the EventDictionary.GetEnumerator() method
				/// should be used.
				/// </summary>
				/// <param name="inListEnumerator"></param>
			public:
				OrderedDictionaryEnumerator(IEnumerator<KeyValuePair<TKey, TValue>^> ^inListEnumerator)
				{
					_listEnum = inListEnumerator;

				}

				#pragma endregion


				#pragma region Methods

				/// <summary>
				/// Disposes the interior List Enumerator
				/// </summary>
				~OrderedDictionaryEnumerator()
				{
					// I doubt this does anything but I am wrapping it anyway.
					delete _listEnum;
				}



				/// <summary>
				/// Advances to the next member in the order that they are stored according to the list
				/// </summary>
				/// <returns>True if there was another member in the list, false otherwise</returns>
				virtual bool MoveNext() sealed
				{
					return _listEnum->MoveNext();
				}
				/// <summary>
				/// Sets the enumerator to its initial position, which is before the first element in the collection.
				/// </summary>
				virtual void Reset() sealed
				{
					_listEnum->Reset();
				}


				#pragma endregion


				#pragma region Properties

				/// <summary>
				/// Gets the Current member from this enumeration
				/// </summary>
				property KeyValuePair<TKey, TValue> Current
				{
					virtual KeyValuePair<TKey, TValue> get() sealed
					{
						return _listEnum->Current;
					}

				}

				/// <summary>
				/// An object version of the Entry to satisfy IDictionaryEnumerator
				/// </summary>
				property DictionaryEntry Entry
				{
					virtual DictionaryEntry get() sealed
					{
						return DictionaryEntry(_listEnum->Current->Key, _listEnum->Current->Value);
					}
				}

				/// <summary>
				/// A strongly typed Key, Value pair
				/// </summary>
				property KeyValuePair<TKey, TValue> EntryT
				{
					KeyValuePair<TKey, TValue> get()
					{
						return _listEnum->Current;
					}
				}

				/// <summary>
				/// An object version of the Key to satisfy IDictionaryEnumerator
				/// </summary>
				property Object ^Key
				{
					virtual Object ^get() sealed
					{
						return _listEnum->Current->Key;
					}
				}

				/// <summary>
				/// A strongly typed Key
				/// </summary>
				property TKey KeyT
				{
					TKey get()
					{
						return _listEnum->Current->Key;
					}
				}


				/// <summary>
				/// An object version of the Value to satisfy IDictionaryEnumerator
				/// </summary>
				property Object ^Value
				{
					virtual Object ^get() sealed
					{
						return _listEnum->Current->Value;
					}
				}


				/// <summary>
				/// A strongly typed value member 
				/// </summary>
				property TValue ValueT
				{
					TValue get()
					{
						return _listEnum->Current->Value;
					}
				}



				#pragma endregion



				#pragma region Hidden

				// There is a public, type specific "Current" but it throws exceptions without this here
				property Object ^IEnumerator_Current
				{
					virtual Object ^get() sealed = IEnumerator::Current::get
					{
						return Current;
					}

				}

				#pragma endregion
			};


	}
}
