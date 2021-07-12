#pragma once

using namespace System;

#include "../IFeatureCategory.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class IPolygonSymbolizer; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/20/2009 2:49:20 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************


namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// IPointSchemeCategory
		/// </summary>
		public interface class IPolygonCategory : IFeatureCategory
		{

			#pragma region Methods



			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the symbolizer for this category
			/// </summary>
			property IPolygonSymbolizer ^Symbolizer{IPolygonSymbolizer ^get(); void set(IPolygonSymbolizer ^value);}

			/// <summary>
			/// Gets or sets the symbolizer to use to draw selected features from this category.
			/// </summary>
			property IPolygonSymbolizer ^SelectionSymbolizer{IPolygonSymbolizer ^get(); void set(IPolygonSymbolizer ^value);}


			#pragma endregion



		};
	}
}
