#pragma once

#include "../ICategory.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class ExpressionEventArgs; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IFeatureSymbolizer; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/20/2009 1:58:46 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// IFeatureCategory
		/// </summary>
		public interface class IFeatureCategory : ICategory
		{

			/// <summary>
			/// Occurs when the select features context menu is clicked.
			/// </summary>
			event EventHandler<ExpressionEventArgs^> ^SelectFeatures;

			#pragma region Methods

			/// <summary>
			/// Queries this layer and the entire parental tree up to the map frame to determine if
			/// this layer is within the selected layers.
			/// </summary>
			bool IsWithinLegendSelection();

			/// <summary>
			/// This gets a single color that attempts to represent the specified
			/// category.  For polygons, for example, this is the fill color (or central fill color)
			/// of the top pattern.  If an image is being used, the color will be gray.
			/// </summary>
			/// <returns>The System.Color that can be used as an approximation to represent this category.</returns>
			Color ^GetColor();

			/// <summary>
			/// This applies the color to the top symbol stroke or pattern.
			/// </summary>
			/// <param name="color">The System.Drawing.Color to apply</param>
			void SetColor(Color ^color);


			/// <summary>
			/// In some cases, it is useful to simply be able to show an approximation of the actual expression.
			/// This also removes brackets from the field names to make it slightly cleaner.
			/// </summary>
			void DisplayExpression();



			#pragma endregion

			#pragma region Properties
			/// <summary>
			/// Gets or sets the symbolizer used for this category.
			/// </summary>
			property IFeatureSymbolizer ^Symbolizer{IFeatureSymbolizer ^get(); void set(IFeatureSymbolizer ^value);}



			/// <summary>
			/// Gets or sets the symbolizer used for this category
			/// </summary>
			property IFeatureSymbolizer ^SelectionSymbolizer{IFeatureSymbolizer ^get(); void set(IFeatureSymbolizer ^value);}

			/// <summary>
			/// Gets or set the filter expression that is used to add members to generate a category based on this scheme.
			/// </summary>
			property String ^FilterExpression{String ^get(); void set(String ^value);}




			#pragma endregion



		};
	}
}
