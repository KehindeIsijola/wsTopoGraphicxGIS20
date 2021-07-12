#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Data { ref class DoubleRaster; } }
namespace TopoGraphicxGIS { namespace Data { ref class IRaster; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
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
// The Original Code is from TopoGraphicxGIS.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/23/2008 1:00:38 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Data
	{


		/// <summary>
		/// RasterEnumerator
		/// </summary>
		private ref class DoubleRasterEnumerator : IEnumerator<DoubleRaster^>, IEnumerator<IRaster^>
		{


			#pragma region Private Variables

		private:
			IEnumerator<DoubleRaster^> ^_enumrator;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of RasterEnumerator
			/// </summary>
			/// <param name="list">The list to build an enumarator for</param>
		public:
			DoubleRasterEnumerator(List<DoubleRaster^> ^list);

			#pragma endregion


			#pragma region IEnumerator<DoubleRaster> Members

			/// <summary>
			/// Retrieves the current DoubleRaster from this calculator.
			/// </summary>
			property DoubleRaster ^Current
			{
				virtual DoubleRaster ^get() sealed;
			}

			#pragma endregion

			#pragma region IDisposable Members

			/// <summary>
			/// Disposes any unmanaged memory objects
			/// </summary>
			~DoubleRasterEnumerator();

			#pragma endregion

			#pragma region IEnumerator Members

			property Object ^System_Collections_IEnumerator_Current
			{
				virtual Object ^get() sealed = System::Collections::IEnumerator::Current::get;
			}

			/// <summary>
			/// Advances the enumerator to the next member.
			/// </summary>
			/// <returns>A boolean which is false if there are no more members in the list.</returns>
			virtual bool MoveNext() sealed;

			/// <summary>
			/// Resets the enumerator to the position before the start of the list.
			/// </summary>
			virtual void Reset() sealed;

			#pragma endregion

			#pragma region IEnumerator<IRaster> Members


			property IRaster ^IEnumerator_Current
			{
				virtual IRaster ^get() sealed = IEnumerator::Current::get;
			}

			#pragma endregion

			#pragma region IDisposable Members

			~DoubleRasterEnumerator();

			#pragma endregion

			#pragma region IEnumerator Members


			virtual bool System_Collections_IEnumerator_MoveNext() sealed = System::Collections::IEnumerator::MoveNext;

			virtual void System_Collections_IEnumerator_Reset() sealed = System::Collections::IEnumerator::Reset;

			#pragma endregion
		};
	}
}
