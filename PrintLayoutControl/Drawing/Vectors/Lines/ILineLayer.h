#pragma once

using namespace System;

#include "../IFeatureLayer.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class ILineSymbolizer; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ILineScheme; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created in 2008 (probably for the second time).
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
		public interface class ILineLayer : IFeatureLayer
		{



			#pragma region Methods





			#pragma endregion  

			#pragma region Properties



			/// <summary>
			/// Gets or sets the drawing characteristics to use for this layer.
			/// </summary>
			/// <exception cref="System.InvalidOperationException">Unable to assign a non-point symbolizer to a PointLayer</exception>
			property ILineSymbolizer ^Symbolizer{ILineSymbolizer ^get(); void set(ILineSymbolizer ^value);}

			/// <summary>
			/// Gets or sets the LineSymbolizer to use for selected properties.
			/// </summary>
			property ILineSymbolizer ^SelectionSymbolizer{ILineSymbolizer ^get(); void set(ILineSymbolizer ^value);}

			/// <summary>
			/// Gets or sets the categorical scheme for categorical drawing.
			/// </summary>
			property ILineScheme ^Symbology{ILineScheme ^get(); void set(ILineScheme ^value);}



			#pragma endregion







		};
	}
}
