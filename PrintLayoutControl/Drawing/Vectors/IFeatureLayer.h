#pragma once

#include "../ILayer.h"
#include "ModifySelectionModes.h"
#include "../Labels/LabelLayer.h"
#include "../SnapShotEventArgs.h"
#include "IFeatureScheme.h"
#include "../IProj.h"
#include "../Labels/ILabelLayer.h"
#include "IFilterCollection.h"
#include "IFeatureSymbolizer.h"


//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class SnapShotEventArgs; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IFeatureScheme; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IProj; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ILabelLayer; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IFilterCollection; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IFeatureSymbolizer; } }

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
//
//********************************************************************************************************
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace TopoGraphicxGIS::Data;
using namespace System;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{
		/// <summary>
		/// This is should not be instantiated because it cannot in itself perform the necessary functions.
		/// Instead, most of the specified functionality must be implemented in the more specific classes.
		/// This is also why there is no direct constructor for this class.  You can use the static
		/// "FromFile" or "FromFeatureLayer" to create FeatureLayers from a file.
		/// </summary>
		public interface class IFeatureLayer : ILayer
		{

			#pragma region Events



			/// <summary>
			/// Occurs before the attribute table is displayed, also allowing this event to be handled.
			/// </summary>
			event HandledEventHandler ^ViewAttributes;

			/// <summary>
			/// Occurs after a snapshot is taken, and contains an event argument with the bitmap
			/// to be displayed.
			/// </summary>
			event EventHandler<SnapShotEventArgs^> ^SnapShotTaken;

			/// <summary>
			/// Occurs after a new symbolic scheme has been applied to the layer.
			/// </summary>
			event EventHandler ^SchemeApplied;



			#pragma endregion


			#pragma region Methods



			/// <summary>
			/// Applies the specified scheme to this layer, applying the filter constraints in the scheme.
			/// It is at this time when features are grouped as a one-time operation into their symbol
			/// categories, so that this doesn't have to happen independantly each drawing cycle.
			/// </summary>
			/// <param name="inScheme">The scheme to be applied to this layer.</param>
			void ApplyScheme(IFeatureScheme ^inScheme);



			/// <summary>
			/// This method actaully draws the image to the snapshot using the graphics object.  This should be overridden in 
			/// sub-classes because the drawing methods are very different.
			/// </summary>
			/// <param name="g">A graphics object to draw to</param>
			/// <param name="p">A projection handling interface designed to translate geographic coordinates to screen coordinates</param>
			void DrawSnapShot(Graphics ^g, IProj ^p);

			/// <summary>
			/// Saves a featureset with only the selected features to the specified filename.
			/// </summary>
			/// <param name="filename">The string filename to export features to.</param>
			void ExportSelection(String ^filename);




			/// <summary>
			/// Cycles through all the features and selects them
			/// </summary>
			void SelectAll();


			/// <summary>
			/// Selects the specified list of features.  If the specified feature is already selected,
			/// this method will not alter it.
			/// </summary>
			/// <param name="featureIndices">A List of integers representing the zero-based feature index values</param>
			/// <returns>boolean if any changes occur</returns>
			void Select(IEnumerable<int> ^featureIndices);


			/// <summary>
			/// Selects a single feature specified by the integer index in the Features list.
			/// </summary>
			/// <param name="featureIndex">The zero-based integer index of the feature.</param>
			/// <returns>Boolean that is true if the specified feature was successfully selected</returns>
			void Select(int featureIndex);

			/// <summary>
			/// Selects the specified feature
			/// </summary>
			/// <param name="feature">Selects the specified feature</param>
			void Select(IFeature ^feature);

			/// <summary>
			/// Selects all the features in this layer that are associated
			/// with the specified attribute, clearing the selection first.
			/// </summary>
			/// <param name="filterExpression">The string expression to
			/// identify based on attributes the features to select.</param>
			void SelectByAttribute(String ^filterExpression);

			 /// <summary>
			/// Modifies the features with a new selection based on the modifyMode.
			/// </summary>
			/// <param name="filterExpression">The string filter expression to use</param>
			/// <param name="modifyMode">Determines how the newly chosen features should interact with the existing selection</param>
			void SelectByAttribute(String ^filterExpression, ModifySelectionModes modifyMode);

			/// <summary>
			/// Displays a form with the attributes for this shapefile.
			/// </summary>
			void ShowAttributes();

			/// <summary>
			/// Creates a bitmap of the requested size that covers the specified geographic extent using
			/// the current symbolizer for this layer.  This does not have any drawing optimizations,
			/// or techniques to speed up performance and should only be used in special cases like
			/// draping of vector content onto a texture.  It also doesn't worry about selections.
			/// </summary>
			/// <param name="geographicExtent">The extent to use when computing the snapshot.</param>
			/// <param name="width">The integer height of the bitmap</param>
			/// <returns>A Bitmap object</returns>
			Bitmap ^SnapShot(IEnvelope ^geographicExtent, int width);



			/// <summary>
			/// Unselects all the features that are currently selected
			/// </summary>
			void UnSelectAll();

			/// <summary>
			/// Unselects the specified features.  If any features already unselected, they are ignored.
			/// </summary>
			/// <param name="featureIndices"></param>
			/// <returns>Boolean that is true if the selection was changed.</returns>
			void UnSelect(IEnumerable<int> ^featureIndices);

			/// <summary>
			/// Unselects the specified feature.
			/// </summary>
			/// <param name="featureIndex">The integer representing the feature to unselect.</param>
			/// <returns>Boolean, true if the feature was unselected.</returns>
			void UnSelect(int featureIndex);

			/// <summary>
			/// Removes the specified feature from the selection
			/// </summary>
			/// <param name="feature">The feature to remove</param>
			/// <returns></returns>
			void UnSelect(IFeature ^feature);





			#pragma endregion

			#pragma region Properties


			/// <summary>
			/// Gets or sets the base FeatureSet
			/// </summary>
			property IFeatureSet ^DataSet{IFeatureSet ^get(); void set(IFeatureSet ^value);}

			/// <summary>
			/// Gets or sets the label layer
			/// </summary>
			[Category("General"), Description("Gets or sets the label layer associated with this feature layer.")]
			property ILabelLayer ^LabelLayer{ILabelLayer ^get(); void set(ILabelLayer ^value);}

			/// <summary>
			/// Gets a Selection class that is allows the user to cycle through all the unselected features with
			/// a foreach method, even if the features are in many categories.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property IFilterCollection ^SelectedFeatures{IFilterCollection ^get();}

			/// <summary>
			/// Gets or sets the shared characteristics to use with the selected features.
			/// </summary>
			property IFeatureSymbolizer ^SelectionSymbolizer{IFeatureSymbolizer ^get(); void set(IFeatureSymbolizer ^value);}

			/// <summary>
			/// Gets or sets whether labels should be drawn.
			/// </summary>
			[Category("Behavior"), Description("Gets or sets whether labels should be drawn.")]
			property bool ShowLabels{bool get(); void set(bool value);}

			/// <summary>
			/// Gets the current feature scheme, but to change it ApplyScheme should be called, so that
			/// feature categories are updated as well.
			/// </summary>
			property IFeatureScheme ^Symbology{IFeatureScheme ^get(); void set(IFeatureScheme ^value);}

			/// <summary>
			/// Gets or sets and interface for the shared symbol characteristics between point, line and polygon features
			/// </summary>
			property IFeatureSymbolizer ^Symbolizer{IFeatureSymbolizer ^get(); void set(IFeatureSymbolizer ^value);}


			/// <summary>
			/// Gets an InverseSelection class that allows the user to cycle through all the unselected features with
			/// a foreach method, even if the features are in many categories.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property IFilterCollection ^UnSelectedFeatures{IFilterCollection ^get();}


			#pragma endregion

		};


	}
}
