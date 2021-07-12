#pragma once

using namespace System;

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class ILegendItem; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ILayer; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/9/2008 4:36:33 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Collections::Generic;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// LayerEnumerator
		/// </summary>
		public ref class LayerLegendEnumerator : IEnumerator<ILegendItem^>
		{
		private:
			initonly IEnumerator<ILayer^> ^_internalEnumerator;


			/// <summary>
			/// Creates a new instance of LayerEnumerator
			/// </summary>
		public:
			LayerLegendEnumerator(IEnumerator<ILayer^> ^source);


			#pragma region IEnumerator<ILegendItem> Members

			/// <summary>
			/// Retrieves the current member as an ILegendItem
			/// </summary>
			property ILegendItem ^Current
			{
				virtual ILegendItem ^get() sealed;
			}

			#pragma endregion

			#pragma region IDisposable Members

			/// <summary>
			/// Calls the Dispose method
			/// </summary>
			~LayerLegendEnumerator();

			#pragma endregion

			#pragma region IEnumerator Members

			/// <summary>
			/// Returns the current member as an object
			/// </summary>
			property Object ^System_Collections_IEnumerator_Current
			{
				virtual Object ^get() sealed = System::Collections::IEnumerator::Current::get;
			}

			/// <summary>
			/// Moves to the next member
			/// </summary>
			/// <returns>boolean, true if the enumerator was able to advance</returns>
			virtual bool MoveNext() sealed;

			/// <summary>
			/// Resets to before the first member
			/// </summary>
			virtual void Reset() sealed;

			#pragma endregion
		};
	}
}
