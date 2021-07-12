#pragma once

using namespace System;

#include "../IFeatureLayer.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class IPolygonSymbolizer; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IPolygonScheme; } }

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
// The Original Code is TopoGraphicxGIS.dll for the TopoGraphicxGIS 6.0 project
//
// The Initial Developer of this Original Code is Ted Dunsford. Created in September, 2007.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

namespace TopoGraphicxGIS
{
	namespace Drawing
	{
		/// <summary>
		/// A layer with drawing characteristics for LineStrings
		/// </summary>
		public interface class IPolygonLayer : IFeatureLayer
		{


			#pragma region Methods



			#pragma endregion



			#pragma region Properties


			/// <summary>
			/// Gets or sets the symbolizer describing the selection on the default category.
			/// </summary>
			property IPolygonSymbolizer ^SelectionSymbolizer{IPolygonSymbolizer ^get(); void set(IPolygonSymbolizer ^value);}

			/// <summary>
			/// Gets or sets the symbolizer describing the symbolizer on the default category.
			/// </summary>
			property IPolygonSymbolizer ^Symbolizer{IPolygonSymbolizer ^get(); void set(IPolygonSymbolizer ^value);}

			/// <summary>
			/// Gets or sets the polygon scheme that symbolically breaks down the drawing into symbol categories.
			/// </summary>
			property IPolygonScheme ^Symbology{IPolygonScheme ^get(); void set(IPolygonScheme ^value);}



			#pragma endregion

		};
	}
}
