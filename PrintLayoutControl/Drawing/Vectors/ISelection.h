#pragma once

using namespace System;

#include "IFilterCollection.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/24/2009 9:36:49 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// ISelection
		/// </summary>
		public interface class ISelection : IFilterCollection
		{

			#pragma region Methods

			/// <summary>
			/// Inverts the selection based on the current SelectionMode
			/// </summary>
			/// <param name="region">The geographic region to reverse the selected state</param>
			/// <param name="affectedArea">The affected area to invert</param>
			bool InvertSelection(IEnvelope ^region, [System::Runtime::InteropServices::Out] IEnvelope ^%affectedArea);


			#pragma endregion



		};
	}
}
