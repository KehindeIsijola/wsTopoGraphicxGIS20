#pragma once

#include "../IScheme.h"
#include "../EditorSettings.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class ExpressionEventArgs; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IFeatureCategory; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class FeatureEditorSettings; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/20/2009 2:03:09 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::Drawing::Design;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// IFeatureScheme
		/// </summary>
		public interface class IFeatureScheme : IScheme
		{
			/// <summary>
			/// Occurs when a category indicates that its filter expression should be used
			/// to select its members.
			/// </summary>
			event EventHandler<ExpressionEventArgs^> ^SelectFeatures;


			#pragma region Methods



			/// <summary>
			/// Creates a list of all 'unique value' categories.  This will use the "VectorEditorSettings"
			/// to determine how to create the values, so ensure that you update that property first.
			/// </summary>
			/// <param name="table">The System.DataTable to that has the data values to use</param>
			void CreateCategories(DataTable ^table);



			/// <summary>
			/// Uses the settings on this scheme to create a random category.
			/// </summary>
			/// <returns>A new IFeatureCategory</returns>
			/// <param name="filterExpression">The filter expression to use</param>
			IFeatureCategory ^CreateRandomCategory(String ^filterExpression);



			/// <summary>
			/// This keeps the existing categories, but uses the current scheme settings to apply
			/// a new color to each of the symbols.
			/// </summary>
			void RegenerateColors();



			#pragma endregion


			#pragma region Properties


			/// <summary>
			/// Gets or sets the dialog settings
			/// </summary>
			property FeatureEditorSettings ^EditorSettings{FeatureEditorSettings ^get(); void set(FeatureEditorSettings ^value);}

			/// <summary>
			/// Gets or sets a boolean that indicates whether or not the legend should draw this item as a categorical
			/// tier in the legend.  If so, it will allow the LegendText to be visible as a kind of group for the
			/// categories.  If not, the categories will appear directly below the layer.C:\dev\TopoGraphicxGIS6Dev\TopoGraphicxGIS\TopoGraphicxGIS\Drawing\Vectors\Points\PointCategoryCollection.cs
			/// </summary>
			property bool AppearsInLegend{bool get(); void set(bool value);}


			/// <summary>
			/// When using this scheme to define the symbology, these individual categories will be referenced in order to
			/// create genuine categories (that will be cached).
			/// </summary>
			IEnumerable<IFeatureCategory^> ^GetCategories();


			/// <summary>
			/// Gets or sets the UITypeEditor to use for editing this FeatureScheme
			/// </summary>
			property UITypeEditor ^PropertyEditor{UITypeEditor ^get();}




			/// <summary>
			/// Queries this layer and the entire parental tree up to the map frame to determine if
			/// this layer is within the selected layers.
			/// </summary>
			bool IsWithinLegendSelection();



			#pragma endregion



		};
	}
}
