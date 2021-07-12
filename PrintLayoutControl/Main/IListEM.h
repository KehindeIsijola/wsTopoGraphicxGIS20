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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/4/2009 4:27:39 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Collections::Generic;

namespace TopoGraphicxGIS
{
	namespace Main
	{


		/// <summary>
		/// IListEM
		/// </summary>
		public ref class IListEM sealed abstract
		{


			/// <summary>
			/// This extension method helps by simply increasing the index value of the specified item
			/// by one.
			/// </summary>
			/// <typeparam name="T">The generic type of this list</typeparam>
			/// <param name="self">This list</param>
			/// <param name="item">The item to increase the index of</param>
		public:
			generic<typename T>
			static bool IncreaseIndex(IList<T> ^self, T item);

			/// <summary>
			/// Decreases the index of the specified item by one.
			/// </summary>
			/// <typeparam name="T">The type of the list</typeparam>
			/// <param name="self">This list</param>
			/// <param name="item">the item of type T to decrease the index of.</param>
			generic<typename T>
			static bool DecreaseIndex(IList<T> ^self, T item);



		};
	}
}
