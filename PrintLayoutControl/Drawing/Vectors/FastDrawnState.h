#pragma once

using namespace System;

#include "../Category.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class IFeatureCategory; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/21/2009 4:01:18 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// FastDrawnState uses fields, not properties.
		/// </summary>
		public ref class FastDrawnState
		{
			#pragma region Fields
			/// <summary>
			/// Boolean, true if this item should be drawn
			/// </summary>
		public:
			bool Visible = false;
			/// <summary>
			/// Boolean, true if this item should be drawn as being selected
			/// </summary>
			bool Selected = false;
			/// <summary>
			/// The category that describes the symbolic drawing for this item.
			/// </summary>
			IFeatureCategory ^Category;

			#pragma endregion

			#pragma region Constructors


			#pragma endregion

		};
	}
}
