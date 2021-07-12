#pragma once

#include "../Layer.h"
#include "IFeatureLayer.h"
#include "SelectionModes.h"
#include "ModifySelectionModes.h"
#include "DrawingFilter.h"
#include "../Labels/LabelLayer.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class SnapShotEventArgs; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ILabelLayer; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IFeatureScheme; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ISelection; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IDrawingFilter; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IFeatureSymbolizer; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IFeatureCategory; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ILayer; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IProj; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IFeatureLayer; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ILegendItem; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ExpressionEventArgs; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IFilterCollection; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class Descriptor; } }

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
using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Forms;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Main;
using namespace System::Linq;
using namespace TopoGraphicxGIS::Serialization;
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
		public ref class FeatureLayer abstract : Layer, IFeatureLayer
		{


			#pragma region Events

			/// <summary>
			/// Occurs before the attribute table is displayed, also allowing this event to be handled.
			/// </summary>
		public:
			virtual event HandledEventHandler ^ViewAttributes;

			/// <summary>
			/// Occurs before the label setup dialog is displayed, allowing the event to be handled.
			/// </summary>
			event HandledEventHandler ^LabelSetup;

			/// <summary>
			/// Occurs after a snapshot is taken, and contains an event argument with the bitmap
			/// to be displayed.
			/// </summary>
			virtual event EventHandler<SnapShotEventArgs^> ^SnapShotTaken;

			/// <summary>
			/// Occurs after a new symbolic scheme has been applied to the layer.
			/// </summary>
			virtual event EventHandler ^SchemeApplied;



			#pragma endregion

			#pragma region Variables



		private:
			LabelSetup ^_labelDialog;

			ILabelLayer ^_labelLayer;
			String ^_name;
			IFeatureScheme ^_scheme;
			ISelection ^_selectedFeatures;
			ISelection ^_unselectedFeatures;
			IDrawingFilter ^_drawingFilter;
			bool _showLabels = false;
			Rectangle ^_drawingBounds;
			IFeatureSymbolizer ^_featureSymbolizer;
			IFeatureSymbolizer ^_selectionFeatureSymbolizer;
			IDictionary<IFeatureCategory^, IEnvelope^> ^_categoryExtents;

			#pragma endregion

			#pragma region Constructors


			/// <summary>
			/// Constructor
			/// </summary>
			/// <param name="featureSet">The data bearing layer to apply new drawing characteristics to</param>
		protected:
			FeatureLayer(IFeatureSet ^featureSet);
			/// <summary>
			/// Constructor
			/// </summary>
			/// <param name="featureSet">The data bearing layer to apply new drawing characteristics to</param>
			/// <param name="container">The container this layer should be added to</param>
			FeatureLayer(IFeatureSet ^featureSet, ICollection<ILayer^> ^container);
			/// <summary>
			/// Constructor
			/// </summary>
			/// <param name="featureSet">The data bearing layer to apply new drawing characteristics to</param>
			/// <param name="container">The container this layer should be added to</param>
			/// <param name="progressHandler">A progress handler for receiving status messages</param>
			FeatureLayer(IFeatureSet ^featureSet, ICollection<ILayer^> ^container, IProgressHandler ^progressHandler);


		private:
			void Configure(IFeatureSet ^featureSet);

			void DataSetVerticesInvalidated(Object ^sender, EventArgs ^e);

			/// <summary>
			/// Indicates that this layer should be selected
			/// </summary>
			/// <param name="sender"></param>
			/// <param name="e"></param>
		protected:
			void SelectLayerClick(Object ^sender, EventArgs ^e);

		private:
			void SetDynamicVisibility(Object ^sender, EventArgs ^e);

			void LabelExtentsClick(Object ^sender, EventArgs ^e);

			void SelectionZoomClick(Object ^sender, EventArgs ^e);

			void SelectionToLayerClick(Object ^sender, EventArgs ^e);

			void SelectedFeaturesChanged(Object ^sender, EventArgs ^e);

			void LabelDialogChangesApplied(Object ^sender, EventArgs ^e);


			#pragma endregion


			#pragma region Methods

			/// <summary>
			/// Applies the specified scheme to this layer, applying the filter constraints in the scheme.
			/// It is at this time when features are grouped as a one-time operation into their symbol
			/// categories, so that this doesn't have to happen independantly each drawing cycle.
			/// </summary>
			/// <param name="inScheme">The scheme to be applied to this layer.</param>
		public:
			virtual void ApplyScheme(IFeatureScheme ^inScheme) sealed;

			/// <summary>
			/// Clears the current selection, reverting the geometries back to their
			/// normal colors.
			/// </summary>
			/// <param name="affectedArea">An out value that represents the envelope that was modified by the clear selection instruction</param>
			virtual bool ClearSelection([System::Runtime::InteropServices::Out] IEnvelope ^%affectedArea) override;


			/// <summary>
			/// This method actaully draws the image to the snapshot using the graphics object.  This should be overridden in 
			/// sub-classes because the drawing methods are very different.
			/// </summary>
			/// <param name="g">A graphics object to draw to</param>
			/// <param name="p">A projection handling interface designed to translate geographic coordinates to screen coordinates</param>
			virtual void DrawSnapShot(Graphics ^g, IProj ^p);


			/// <summary>
			/// Saves a featureset with only the selected features to the specified filename.
			/// </summary>
			/// <param name="filename">The string filename to export features to.</param>
			virtual void ExportSelection(String ^filename) sealed;

			/// <summary>
			/// This is testing the idea of using an input parameter type that is marked as out
			/// instead of a return type.
			/// </summary>
			/// <param name="result">The result of the creation</param>
			/// <returns>Boolean, true if a layer can be created</returns>
			virtual bool CreateLayerFromSelectedFeatures([System::Runtime::InteropServices::Out] IFeatureLayer ^%result);

			/// <summary>
			/// This method inverts the selection for the specified region.  Members already a part of the selection
			/// will be removed from the selection, while members that are not a part of the selection will be added
			/// to the selection.
			/// </summary>
			/// <param name="tolerant">The region specifying where featuers should be added or removed from the selection</param>
			/// <param name="strict">With polygon selection it is better not to allow any tolerance since the polygons already contain it</param>
			/// <param name="affectedArea">The geographic region that will be impacted by the changes</param>
			/// <param name="selectionMode">The SelectionModes enumeration that clarifies how the features should interact with the region</param>
			virtual bool InvertSelection(IEnvelope ^tolerant, IEnvelope ^strict, SelectionModes selectionMode, [System::Runtime::InteropServices::Out] IEnvelope ^%affectedArea) override;

			/// <summary>
			/// Cycles through all the features and selects them
			/// </summary>
			virtual void SelectAll();

			/// <summary>
			/// Highlights the values in the specified region, and returns the affected area from the selection,
			/// which should allow for slightly faster drawing in cases where only a small area is changed.
			/// This will also specify the method by which members should be selected.
			/// </summary>
			/// <param name="tolerant">The envelope to change</param>
			/// <param name="affectedArea">The geographic envelope of the region impacted by the selection.</param>
			/// <param name="selectionMode">The selection mode that clarifies the rules to use for selection.</param>
			/// <returns>Boolean, true if items were selected.</returns>
			virtual bool Select(IEnvelope ^tolerant, IEnvelope ^strict, SelectionModes selectionMode, [System::Runtime::InteropServices::Out] IEnvelope ^%affectedArea) override;



			/// <summary>
			/// Selects the specified list of features.  If the specified feature is already selected,
			/// this method will not alter it.  This will only fire a single SelectionExtended event,
			/// rather than firing it for each member selected.
			/// </summary>
			/// <param name="featureIndices">A List of integers representing the zero-based feature index values</param>
			/// <returns>boolean if any changes occur</returns>
			virtual void Select(IEnumerable<int> ^featureIndices) sealed;


			/// <summary>
			/// Selects a single feature specified by the integer index in the Features list.
			/// </summary>
			/// <param name="featureIndex">The zero-based integer index of the feature.</param>
			/// <returns>Boolean that is true if the specified feature was successfully selected</returns>
			virtual void Select(int featureIndex) sealed;

			/// <summary>
			/// Selects the specified feature
			/// </summary>
			/// <param name="feature">The feature to select</param>
			virtual void Select(IFeature ^feature) sealed;

			/// <summary>
			/// Selects all the features in this layer that are associated
			/// with the specified attribute.  This automatically relaces the existing selection.
			/// </summary>
			/// <param name="filterExpression">The string expression to
			/// identify based on attributes the features to select.</param>
			virtual void SelectByAttribute(String ^filterExpression) sealed;

			/// <summary>
			/// Modifies the features with a new selection based on the modifyMode.
			/// </summary>
			/// <param name="filterExpression">The string filter expression to use</param>
			/// <param name="modifyMode">Determines how the newly chosen features should interact with the existing selection</param>
			virtual void SelectByAttribute(String ^filterExpression, ModifySelectionModes modifyMode) sealed;


			/// <summary>
			/// Creates a bitmap of the requested size that covers the specified geographic extent using
			/// the current symbolizer for this layer.  This does not have any drawing optimizations,
			/// or techniques to speed up performance and should only be used in special cases like
			/// draping of vector content onto a texture.  It also doesn't worry about selections.
			/// </summary>
			/// <param name="geographicExtent">The extent to use when computing the snapshot.</param>
			/// <param name="width">The integer height of the bitmap.  The height is calculated based on 
			/// the aspect ratio of the specified geographic extent.</param>
			/// <returns>A Bitmap object</returns>
			virtual Bitmap ^SnapShot(IEnvelope ^geographicExtent, int width) sealed;



			/// <summary>
			/// Displays a form with the attributes for this shapefile.
			/// </summary>
			virtual void ShowAttributes() sealed;

		private:
			void frm_ZoomToShapeBeingEdited(Object ^sender, EventArgs ^e);


			void FrmRefreshMap(Object ^sender, EventArgs ^e);


			void FrmSelectioinZoom(Object ^sender, EventArgs ^e);


			void FrmSelectionChanged(Object ^sender, EventArgs ^e);

			/// <summary>
			/// Unselects all the features that are currently selected
			/// </summary>
		public:
			virtual void UnSelectAll();

			/// <summary>
			/// Unselects the specified features.  If any features already unselected, they are ignored.
			/// This will only fire a single Selection
			/// </summary>
			/// <param name="featureIndices"></param>
			/// <returns>Boolean that is true if the selection was changed.</returns>
			virtual void UnSelect(IEnumerable<int> ^featureIndices) sealed;

			/// <summary>
			/// Unselects the specified feature.
			/// </summary>
			/// <param name="featureIndex">The integer representing the feature to unselect.</param>
			/// <returns>Boolean, true if the feature was unselected.</returns>
			virtual void UnSelect(int featureIndex) sealed;

			/// <summary>
			/// Removes the specified feature from the selection.
			/// </summary>
			/// <param name="feature">The feature to unselect.</param>
			virtual void UnSelect(IFeature ^feature) sealed;

			/// <summary>
			/// Un-highlights or returns the features from the specified region.  The specified selectionMode
			/// will be used to determine how to choose features.
			/// </summary>
			/// <param name="tolerant">The geographic region to modify</param>
			/// <param name="affectedArea">The geographic envelope that will be visibly impacted by the change</param>
			/// <param name="selectionMode">The selection mode that controls how to choose members relative to the region </param>
			/// <returns>Boolean, true if members were removed from the selection.</returns>
			virtual bool UnSelect(IEnvelope ^tolerant, IEnvelope ^strict, SelectionModes selectionMode, [System::Runtime::InteropServices::Out] IEnvelope ^%affectedArea) override;

			/// <summary>
			/// Occurs when the properties should be shown, and launches a layer dialog.
			/// </summary>
			/// <param name="e"></param>
		protected:
			virtual void OnShowProperties(HandledEventArgs ^e) override;

			#pragma endregion

			#pragma region Properties



			/// <summary>
			/// Gets or sets the chunk size on the drawing filter.  This should be controlled
			/// by drawing layers.
			/// </summary>
			property int ChunkSize
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets the underlying dataset for this layer, specifically as an IFeatureSet
			/// </summary>
		public:
			[Serialize("DataSet", ConstructorArgumentIndex = 0)]
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property IFeatureSet ^DataSet
			{
				virtual IFeatureSet ^get() sealed new;
				virtual void set(IFeatureSet ^value) sealed new;
			}

			/// <summary>
			/// Gets or sets a rectangle that gives the maximal extent for 2D GDI+ drawing in pixels.
			/// Coordinates outside this range will cause overflow exceptions to occur.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property Rectangle ^DrawingBounds
			{
				Rectangle ^get();
				void set(Rectangle ^value);
			}

			/// <summary>
			/// Gets or sets the drawing filter that can be used to narrow the list of features and then
			/// cycle through those features.  Using a for-each expression on the filter will automatically
			/// apply the constraints specified by the characteristics.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			[ShallowCopy]
			property IDrawingFilter ^DrawingFilter
			{
				IDrawingFilter ^get();
				void set(IDrawingFilter ^value);
			}

			/// <summary>
			/// Gets the envelope of the DataSet supporting this FeatureLayer
			/// </summary>
			[Category("General"), Description("Gets the envelope of the DataSet supporting this FeatureLayer")]
			property IEnvelope ^Envelope
			{
				virtual IEnvelope ^get() override;
			}


			/// <summary>
			/// Gets or sets the label layer
			/// </summary>
			[Category("General"), Description("Gets or sets the label layer associated with this feature layer."), ShallowCopy]
			[Serialize("LabelLayer")]
			property ILabelLayer ^LabelLayer
			{
				virtual ILabelLayer ^get();
				virtual void set(ILabelLayer ^value);

			}

			/// <summary>
			/// Restructures the LegendItems based on whether or not the symbology makes use
			/// of schemes.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property IEnumerable<ILegendItem^> ^LegendItems
			{
				virtual IEnumerable<ILegendItem^> ^get() override;
			}




			/// <summary>
			///  Gets or sets a string name for this layer.  This is not necessarilly the same as the legend text.
			/// </summary>
			[Category("General"), Description("Gets or sets a string name for this layer.  This is not necessarilly the same as the legend text.")]
			property String ^Name
			{
				virtual String ^get();
				virtual void set(String ^value);
			}





			/// <summary>
			/// Gets the current feature scheme, but to change it ApplyScheme should be called, so that
			/// feature categories are updated as well.
			/// </summary>
			[ShallowCopy]
			property IFeatureScheme ^Symbology
			{
				virtual IFeatureScheme ^get() sealed;
				virtual void set(IFeatureScheme ^value) sealed;
			}

			/// <summary>
			/// Occurs when setting the symbology to a new scheme and allows removing event handlers
			/// </summary>
			/// <param name="scheme"></param>
		protected:
			virtual void OnExcludeScheme(IFeatureScheme ^scheme);

			/// <summary>
			/// Occurs when setting symbology to a new scheme and allows adding event handlers
			/// </summary>
			/// <param name="scheme"></param>
			virtual void OnIncludeScheme(IFeatureScheme ^scheme);

			/// <summary>
			/// Occurs when selecting features and fires the SelectByAttribute event with
			/// the expression used as the filter expression
			/// </summary>
			/// <param name="sender"></param>
			/// <param name="e"></param>
			virtual void OnSelectFeatures(Object ^sender, ExpressionEventArgs ^e);



			/// <summary>
			/// Echoes the ItemChanged event
			/// </summary>
			/// <param name="sender"></param>
			/// <param name="e"></param>
		private:
			void SchemeItemChanged(Object ^sender, EventArgs ^e);

			/// <summary>
			/// Gets a Selection class that is allows the user to cycle through all the unselected features with
			/// a foreach method, even if the features are in many categories.
			/// </summary>
		public:
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property IFilterCollection ^SelectedFeatures
			{
				virtual IFilterCollection ^get() sealed;
			}




			/// <summary>
			/// Gets or sets whether labels should be drawn.
			/// </summary>
			[Category("Behavior"), Description("Gets or sets whether labels should be drawn."), Serialize("ShowLabels")]
			property bool ShowLabels
			{
				virtual bool get();
				virtual void set(bool value);
			}

			/// <summary>
			/// Gets or sets and interface for the shared symbol characteristics between point, line and polygon features
			/// </summary>
			[Category("Appearance"), Description("Gets or sets a collection of feature characteristics for this layer."), ShallowCopy]
			property IFeatureSymbolizer ^Symbolizer
			{
				virtual IFeatureSymbolizer ^get();
				virtual void set(IFeatureSymbolizer ^value);
			}




			/// <summary>
			/// Gets or sets the shared characteristics to use with the selected features.
			/// </summary>
			[Category("Symbology"), Description("Gets or sets a collection of feature characteristics for this layer."), ShallowCopy]
			property IFeatureSymbolizer ^SelectionSymbolizer
			{
				virtual IFeatureSymbolizer ^get();
				virtual void set(IFeatureSymbolizer ^value);
			}



			/// <summary>
			/// Occurs as a new featureset is being assigned to this layer
			/// </summary>
		protected:
			virtual void OnHandleFeaturesetEvents(IFeatureSet ^featureSet);

		private:
			void DataSetFeatureRemoved(Object ^sender, FeatureEventArgs ^e);

			void DataSetFeatureAdded(Object ^sender, FeatureEventArgs ^e);





			/// <summary>
			/// Unwires event handlers for the specified featureset.
			/// </summary>
			/// <param name="featureSet"></param>
		protected:
			virtual void OnIgnoreFeaturesetEvents(IFeatureSet ^featureSet);



			/// <summary>
			/// Gets an InverseSelection class that allows the user to cycle through all the unselected features with
			/// a foreach method, even if the features are in many categories.
			/// </summary>
		public:
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property IFilterCollection ^UnSelectedFeatures
			{
				virtual IFilterCollection ^get() sealed;
			}

			/// <summary>
			/// Gets the dictionary of extents that is calculated from the categories.  This is calculated one time,
			/// when the scheme is applied, and then the cached value is used to help drawing symbols that
			/// are modified by the categorical boundaries.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property IDictionary<IFeatureCategory^, IEnvelope^> ^CategoryExtents
			{
				IDictionary<IFeatureCategory^, IEnvelope^> ^get();
			}



			#pragma endregion

			#pragma region Protected Methods



			/// <summary>
			/// This calculates the extent for the category and caches it in the extents collection
			/// </summary>
			/// <param name="category"></param>
		protected:
			virtual IEnvelope ^CalculateCategoryExtent(IFeatureCategory ^category);

			/// <summary>
			/// This method cycles through all the Categories in the scheme and creates a new
			/// category.  
			/// </summary>
			/// <param name="scheme">The scheme to apply</param>
			virtual void OnApplyScheme(IFeatureScheme ^scheme);



			/// <summary>
			/// This fires the scheme applied event after the scheme has been altered
			/// </summary>
			virtual void OnSchemeApplied();

			/// <summary>
			/// Occurs during a copy operation and handles removing surplus event handlers
			/// </summary>
			/// <param name="copy"></param>
			virtual void OnCopy(Descriptor ^copy) override;

			/// <summary>
			/// A default method to generate a label layer.
			/// </summary>
			virtual void OnCreateLabels();

			/// <summary>
			/// Handles the situation for exporting the layer as a new source.
			/// </summary>
			virtual void OnExportData() override;

			/// <summary>
			/// Occurs before the label setup dialog is shown.  If handled is set to true,
			/// then the dialog will not be shown.
			/// </summary>
			/// <param name="e">A HandledEventArgs parameter</param>
			virtual void OnLabelSetup(HandledEventArgs ^e);





			/// <summary>
			/// Fires teh SnapShotTaken event.  This can be overridden in order to modify the bitmap returned etc.
			/// </summary>
			/// <param name="e"></param>
			virtual void OnSnapShotTaken(Bitmap ^e);

			/// <summary>
			/// Occurs before attributes are about to be viewed.  Overriding this
			/// allows that to be handled, and if e.Handled is true, this class
			/// won't show the attributes.
			/// </summary>
			/// <param name="e">A HandledEventArgs</param>
			virtual void OnViewAttributes(HandledEventArgs ^e);


			#pragma endregion


			#pragma region EventHandlers

		private:
			void LabelSetupClick(Object ^sender, EventArgs ^e);

			void ViewAttributesClick(Object ^sender, EventArgs ^e);






			#pragma endregion

			#pragma region Private Methods




			#pragma endregion

			#pragma region Static Methods



			#pragma endregion

		};


	}
}
