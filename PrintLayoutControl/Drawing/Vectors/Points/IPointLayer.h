#pragma once

using namespace System;

#include "../IFeatureLayer.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class IPointSymbolizer; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IPointScheme; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created in August, 2007.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
// Modified to do 3D in January 2008 by Ted Dunsford
//********************************************************************************************************


namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		/// <summary>
		/// This is a specialized FeatureLayer that specifically handles point drawing
		/// </summary>
		public interface class IPointLayer : IFeatureLayer
		{


			#pragma region Methods


			#pragma endregion


			#pragma region Properties


			/// <summary>
			/// Gets or sets the FeatureSymbolizerOld determining the shared properties.  This is actually still the PointSymbolizerOld
			/// and should not be used directly on Polygons or Lines.
			/// </summary>
			/// <exception cref="System.InvalidOperationException">Unable to assign a non-point symbolizer to a PointLayer</exception>
			property IPointSymbolizer ^Symbolizer{IPointSymbolizer ^get(); void set(IPointSymbolizer ^value);}

			/// <summary>
			/// Gets or sets the pointSymbolizer characteristics to use for the selected features.
			/// </summary>
			property IPointSymbolizer ^SelectionSymbolizer{IPointSymbolizer ^get(); void set(IPointSymbolizer ^value);}

			/// <summary>
			/// Gets the currently applied scheme.  Because setting the scheme requires a processor intensive
			/// method, we use the ApplyScheme method for assigning a new scheme.  This allows access
			/// to editing the members of an existing scheme directly, however.
			/// </summary>
			property IPointScheme ^Symbology{IPointScheme ^get(); void set(IPointScheme ^value);}




			#pragma endregion


		};
	}
}
