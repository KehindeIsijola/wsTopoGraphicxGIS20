#pragma once

using namespace System;

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Map { ref class IMapLayer; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/19/2008 11:01:48 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Collections::Generic;
using namespace TopoGraphicxGIS::Drawing;

namespace TopoGraphicxGIS
{
	namespace Map
	{


		/// <summary>
		/// LayerEnumerator
		/// </summary>
		public ref class GeoLayerEnumerator : IEnumerator<IMapLayer^>
		{
		private:
			IEnumerator<ILayer^> ^_internalEnumerator;


			/// <summary>
			/// Creates a new instance of LayerEnumerator
			/// </summary>
		public:
			GeoLayerEnumerator(IEnumerator<ILayer^> ^source);



			/// <summary>
			/// Retrieves the current member as an ILegendItem
			/// </summary>
			property IMapLayer ^Current
			{
				virtual IMapLayer ^get() sealed;
			}
			property Object ^System_Collections_IEnumerator_Current
			{
				virtual Object ^get() sealed = System::Collections::IEnumerator::Current::get;
			}



			#pragma region IDisposable Members

			/// <summary>
			/// Calls the Dispose method
			/// </summary>
			~GeoLayerEnumerator();

			#pragma endregion

			#pragma region IEnumerator Members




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
