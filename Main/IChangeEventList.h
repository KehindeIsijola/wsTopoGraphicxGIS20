#pragma once

using namespace System;

#include "IChangeItem.h"
#include "ICopyList.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/9/2008 8:25:39 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::ComponentModel::Design;
using namespace System::Drawing::Design;
namespace TopoGraphicxGIS
{
	namespace Main
	{



		/// <summary>
		/// IChangeEventList
		/// </summary>
		generic<typename T> where T: IChangeItem
		[Editor(CollectionEditor::typeid, UITypeEditor::typeid)]
		public interface class IChangeEventList : ICopyList<T>, IChangeItem
		{



			#pragma region Methods

			 /// <summary>
			/// Adds the elements of the specified collection to the end of the System.Collections.Generic.List&lt;T&gt;
			/// </summary>
			/// <param name="collection">collection: The collection whose elements should be added to the end of the
			/// System.Collections.Generic.List&lt;T&gt;. The collection itself cannot be null, but it can contain elements that are null, 
			/// if type T is a reference type.</param>
			/// <exception cref="System.ApplicationException">Unable to add while the ReadOnly property is set to true.</exception>
			void AddRange(IEnumerable<T> ^collection);

			#pragma region BinarySearch



			#pragma endregion



			/// <summary>
			/// Resumes event sending and fires a ListChanged event if any changes have taken place.
			/// This will not track all the individual changes that may have fired in the meantime.
			/// </summary>
			void ResumeEvents();



			/// <summary>
			/// Temporarilly suspends notice events, allowing a large number of changes.
			/// </summary>
			void SuspendEvents();

			#pragma endregion

			#pragma region Properties




			/// <summary>
			/// Gets whether or not the list is currently suspended
			/// </summary>
			property bool ChangesSuspended{bool get();}




			#pragma endregion

		};
	}
}
