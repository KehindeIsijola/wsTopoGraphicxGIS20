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
		public ref class ComparisonCancel : System::ComponentModel::CancelEventArgs
		{

			 /// <summary>
			/// The protected System.Collections.Generic.IComparer&lt;T&gt; being used by this action
			/// </summary>
		private:
			System::Comparison<T> ^_comparison;


			#pragma region Methods

			/// <summary>
			/// Creates a new instance of a ListEventArgs class
			/// </summary>
			/// <param name="inComparison">The System.Collections.Generic.IComparer&lt;T&gt; being used by this action </param>
		public:
			ComparisonCancel(System::Comparison<T> ^inComparison)
			{
				_comparison = inComparison;
			}

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets the comparer being used in this action
			/// </summary>
			property System::Comparison<T> ^Comparison
			{
				System::Comparison<T> ^get()
				{
					return _comparison;
				}
				void set(System::Comparison<T> ^value)
				{
					_comparison = value;
				}
			}


			#pragma endregion
		};
	}
}
