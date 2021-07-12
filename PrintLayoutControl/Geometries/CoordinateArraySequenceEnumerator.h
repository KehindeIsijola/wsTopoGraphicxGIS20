#pragma once

using namespace System;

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 7/8/2008 4:04:43 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Collections;
using namespace System::Collections::Generic;

namespace TopoGraphicxGIS
{
	namespace Geometries
	{


		/// <summary>
		/// CoordinateArraySequenceEnumerator
		/// </summary>
		public ref class CoordinateArraySequenceEnumerator : IEnumerator<Coordinate^>
		{
			#pragma region Private Variables

		private:
			initonly IEnumerator ^_baseEnumerator;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of CoordinateArraySequenceEnumerator
			/// </summary>
		public:
			CoordinateArraySequenceEnumerator(IEnumerator ^inBaseEnumerator);

			#pragma endregion




			#pragma region IEnumerator<ICoordinate> Members

			/// <summary>
			/// Gets the current member
			/// </summary>
			property Coordinate ^Current
			{
				virtual Coordinate ^get() sealed;
			}
			property Object ^IEnumerator_Current
			{
				virtual Object ^get() sealed = IEnumerator::Current::get;
			}



			#pragma endregion

			#pragma region IDisposable Members

			/// <summary>
			/// Does nothing
			/// </summary>
			~CoordinateArraySequenceEnumerator();

			#pragma endregion

			#pragma region IEnumerator Members

			/// <summary>
			/// Advances the enumerator to the next member
			/// </summary>
			/// <returns></returns>
			virtual bool MoveNext() sealed;

			/// <summary>
			/// Resets the enumerator to the original position
			/// </summary>
			virtual void Reset() sealed;

			#pragma endregion
		};
	}
}
