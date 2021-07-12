#pragma once

#include "ILayer.h"
#include "RenderableLegendItem.h"
#include "PropertyDialogProvider.h"
#include "Vectors/SelectionModes.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class EnvelopeArgs; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class FeatureLayerSelectionEventArgs; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IFrame; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IPropertyDialogProvider; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ILayer; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ChangedObjectEventArgs; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ILegendItem; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class Descriptor; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ISelection; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/8/2008 4:44:51 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Components;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Serialization;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// Layer
		/// </summary>
		[ToolboxItem(false)]
		public ref class Layer : RenderableLegendItem, ILayer
		{



			#pragma region Events


			/// <summary>
			/// Occurs if this layer was selected
			/// </summary>
		public:
			virtual event EventHandler<LayerEventArgs^> ^LayerSelected;

			/// <summary>
			/// Occurs if the maps should zoom to this layer.
			/// </summary>
			virtual event EventHandler<EnvelopeArgs^> ^ZoomToLayer;


			/// <summary>
			/// Occurs before the properties are actually shown, also allowing the event to be handled.
			/// </summary>
			virtual event HandledEventHandler ^ShowProperties;

			/// <summary>
			/// Occurs when all aspects of the layer finish loading.
			/// </summary>
			virtual event EventHandler ^FinishedLoading;

			/// <summary>
			/// Occurs when the selection is changing for feature layers
			/// </summary>
			virtual event EventHandler<FeatureLayerSelectionEventArgs^> ^SelectionChanging;

			/// <summary>
			/// Occurs after the selection is changed
			/// </summary>
			virtual event EventHandler ^SelectionChanged;


			#pragma endregion


			#pragma region Private Variables



		private:
			Layer ^_editCopy;
			bool _useDynamicVisibility = false;
			double _dynamicVisibilityWidth = 0;
			IProgressHandler ^_progressHandler;
			ProgressMeter ^_progressMeter;
			IEnvelope ^_invalidatedRegion; // When a region is invalidated instead of the whole layer.
			IFrame ^_mapFrame;
			bool _isFinishedLoading = false;
			IPropertyDialogProvider ^_propertyDialogProvider;
			IDataSet ^_dataSet;
			bool _selectionEnabled = false;
			#pragma endregion

			#pragma region Constructors


			/// <summary>
			/// Creates a new Layer, but this should be done from the derived classes
			/// </summary>
		protected:
			Layer();

			/// <summary>
			/// Creates a new Layer, but this should be done from the derived classes
			/// </summary>
			/// <param name="container">The container this layer should be a member of</param>
			Layer(ICollection<ILayer^> ^container);

			/// <summary>
			/// Creates a new Layer, but this should be done from the derived classes
			/// </summary>
			/// <param name="container">The container this layer should be a member of</param>
			/// <param name="progressHandler">A progress handler for handling progress messages</param>
			Layer(ICollection<ILayer^> ^container, IProgressHandler ^progressHandler);

		private:
			void Configure();

			void _propertyDialogProvider_ChangesApplied(Object ^sender, ChangedObjectEventArgs ^e);





			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Tests the specified legend item.  If the item is another layer or a group or a map-frame, then this
			/// will return false.  Furthermore, if the parent of the item is not also this object, then it will
			/// also return false.  The idea is that layers can have sub-nodes move around, but not transport from
			/// place to palce.
			/// </summary>
			/// <param name="item">the legend item to test</param>
			/// <returns>Boolean that if true means that it is ok to insert the specified item into this layer.</returns>
		public:
			virtual bool CanReceiveItem(ILegendItem ^item) override;

			/// <summary>
			/// Queries this layer and the entire parental tree up to the map frame to determine if
			/// this layer is within the selected layers.
			/// </summary>
			virtual bool IsWithinLegendSelection() sealed;

			/// <summary>
			/// Notifies the layer that the next time an area that intersects with this region
			/// is specified, it must first re-draw content to the image buffer.
			/// </summary>
			/// <param name="region">The envelope where content has become invalidated.</param>
			virtual void Invalidate(IEnvelope ^region);

			/// <summary>
			/// Notifies parent layer that this item is invalid and should be redrawn.
			/// </summary>
			virtual void Invalidate() override;


			#pragma endregion


			#pragma region Properties

			/// <summary>
			/// Gets or sets the internal data set.  This can be null, as in the cases of groups or map-frames.
			/// Copying a layer should not create a duplicate of the dataset, but rather it should point to the 
			/// original dataset.  The ShallowCopy attribute is used so even though the DataSet itself may be cloneable,
			/// cloning a layer will treat the dataset like a shallow copy.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			[ShallowCopy]
			property IDataSet ^DataSet
			{
				virtual IDataSet ^get() sealed;
				virtual void set(IDataSet ^value) sealed;
			}

			/// <summary>
			/// Dynamic visibility represents layers that only appear when you zoom in close enough.
			/// This value represents the geographic width where that happens.
			/// </summary>
			[Serialize("DynamicVisibilityWidth")]
			[Category("Behavior"), Description("Dynamic visibility represents layers that only appear when you zoom in close enough.  This value represents the geographic width where that happens.")]
			property double DynamicVisibilityWidth
			{
				virtual double get() sealed;
				virtual void set(double value) sealed;
			}

			/// <summary>
			/// Gets the currently invalidated region.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property IEnvelope ^InvalidRegion
			{
				virtual IEnvelope ^get();
			protected:
				virtual void set(IEnvelope ^value);
			}

			/// <summary>
			/// Gets a boolean that is false if this layer has not fired the OnFinishedLoading method.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property bool IsFinishedLoading
			{
				virtual bool get() sealed;
			protected:
				virtual void set(bool value) sealed;
			}

			/// <summary>
			/// Gets the map frame of the parent LayerCollection.  
			/// </summary>
			[Browsable(false), ShallowCopy]
			property IFrame ^MapFrame
			{
				virtual IFrame ^get() sealed;
				virtual void set(IFrame ^value) sealed;
			}



			/// <summary>
			/// Gets or sets the ProgressHandler for this layer
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property IProgressHandler ^ProgressHandler
			{
				virtual IProgressHandler ^get();
				virtual void set(IProgressHandler ^value);
			}



			/// <summary>
			/// Gets or sets a boolean indicating whether to allow the dynamic visibility
			/// envelope to control visibility.
			/// </summary>
			[Serialize("UseDynamicVisibility")]
			[Category("Behavior"), Description("Gets or sets a boolean indicating whether to allow the dynamic visibility envelope to control visibility.")]
			property bool UseDynamicVisibility
			{
				virtual bool get() sealed;
				virtual void set(bool value) sealed;
			}



			#pragma endregion

			#pragma region Protected Methods






			/// <summary>
			/// Fires the zoom to layer event
			/// </summary>
		protected:
			virtual void OnZoomToLayer();
			/// <summary>
			/// Fires the zoom to layer event, but specifies the extent.
			/// </summary>
			/// <param name="env">IEnvelope env</param>
			virtual void OnZoomToLayer(IEnvelope ^env);

			#pragma endregion




			#pragma region EventHandlers


		private:
			void ExportDataClick(Object ^sender, EventArgs ^e);



			void ShowPropertiesClick(Object ^sender, EventArgs ^e);

			#pragma endregion

			#pragma region Protected Methods


			/// <summary>
			/// Layers launch a "Property Grid" by default.  However, this can be overridden with a different UIEditor by this 
			/// </summary>
		public:
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property IPropertyDialogProvider ^PropertyDialogProvider
			{
				virtual IPropertyDialogProvider ^get();
			protected:
				virtual void set(IPropertyDialogProvider ^value);
			}


			/// <summary>
			/// Occurs before showing the properties dialog.  If the handled member
			/// was set to true, then this class will not show the event args.
			/// </summary>
			/// <param name="e"></param>
		protected:
			virtual void OnShowProperties(HandledEventArgs ^e);




			/// <summary>
			/// This should be overridden to copy the symbolizer properties from editCopy
			/// </summary>
			/// <param name="editCopy">The version that went into the property dialog</param>
			virtual void OnCopyProperties(Object ^editCopy) override;

			/// <summary>
			/// Zooms to the specific layer
			/// </summary>
			/// <param name="sender"></param>
			/// <param name="e"></param>
		private:
			void ZoomToLayerClick(Object ^sender, EventArgs ^e);

			/// <summary>
			/// Removes this layer from its parent list
			/// </summary>
			/// <param name="sender"></param>
			/// <param name="e"></param>
			void RemoveLayerClick(Object ^sender, EventArgs ^e);


			/// <summary>
			/// Fires the LayerSelected event
			/// </summary>
		protected:
			virtual void OnLayerSelected();

			/// <summary>
			/// Fires the OnFinishedLoading event.
			/// </summary>
			void OnFinishedLoading();

			/// <summary>
			/// Occurs when instructions are being sent for this layer to export data.
			/// </summary>
			virtual void OnExportData();

			/// <summary>
			/// special treatment for event handlers during a copy event
			/// </summary>
			/// <param name="copy"></param>
			virtual void OnCopy(Descriptor ^copy) override;

			#pragma endregion



			#pragma region Protected Properties

			/// <summary>
			/// Gets or sets the progress meter being used internally by layer classes.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property ProgressMeter ^ProgressMeter
			{
				ProgressMeter ^get();
				void set(ProgressMeter ^value);
			}

			#pragma endregion










			#pragma region Static Methods

			/// <summary>
			/// Opens a filename using the default layer provider and returns a new layer.  The layer will not automatically have a container or be added to a map.
			/// </summary>
			/// <param name="filename">The string filename of the layer to open</param>
			/// <returns>An ILayer interface</returns>
		public:
			static ILayer ^OpenFile(String ^filename);

			/// <summary>
			/// Opens a filename using the default layer provider and returns a new layer.  The layer will not automatically have a container or be added to a map.
			/// </summary>
			/// <param name="filename">The string filename of the layer to open</param>
			/// <param name="progressHandler">An IProgresshandler that overrides the Default Layer Manager's progress handler</param>
			/// <returns>An ILayer interface with the new layer.</returns>
			static ILayer ^OpenFile(String ^filename, IProgressHandler ^progressHandler);

			/// <summary>
			/// Opens a new layer and automatically adds it to the specified container.
			/// </summary>
			/// <param name="filename">A String filename to attempt to open.</param>
			/// <param name="container">The container (usually a LayerCollection) to add to</param>
			/// <returns>The layer after it has been created and added to the container</returns>
			static ILayer ^OpenFile(String ^filename, ICollection<ILayer^> ^container);

			/// <summary>
			/// Attempts to call the open filename method for any ILayerProvider plugin
			/// that matches the extension on the string.
			/// </summary>
			/// <param name="filename">A String filename to attempt to open.</param>
			/// <param name="inRam">A boolean value that if true will attempt to force a load of the data into memory.  This value overrides the property on this LayerManager.</param>
			/// <param name="container">A container to open this layer in</param>
			/// <param name="progressHandler">Specifies the progressHandler to receive progress messages.  This value overrides the property on this LayerManager.</param>
			/// <returns>An ILayer</returns>
			virtual ILayer ^OpenLayer(String ^filename, bool inRam, ICollection<ILayer^> ^container, IProgressHandler ^progressHandler);



			#pragma endregion

			#pragma region ISelectable Members


			/// <summary>
			/// This is overriden in sub-classes
			/// </summary>
			/// <param name="affectedArea"></param>
			/// <returns></returns>
			virtual bool ClearSelection([System::Runtime::InteropServices::Out] IEnvelope ^%affectedArea);

			/// <summary>
			/// This is overriden in sub-classes
			/// </summary>
			/// <param name="mode"></param>
			/// <param name="affectedArea"></param>
			/// <returns></returns>
			virtual bool Select(IEnvelope ^tolerant, IEnvelope ^strict, SelectionModes mode, [System::Runtime::InteropServices::Out] IEnvelope ^%affectedArea);

			/// <summary>
			/// This is overriden in sub-classes
			/// </summary>
			/// <param name="mode"></param>
			/// <param name="affectedArea"></param>
			/// <returns></returns>
			virtual bool InvertSelection(IEnvelope ^region, IEnvelope ^strict, SelectionModes mode, [System::Runtime::InteropServices::Out] IEnvelope ^%affectedArea);

			/// <summary>
			/// This is overriden in sub-classes
			/// </summary>
			/// <param name="tolerant"></param>
			/// <param name="strict"></param>
			/// <param name="mode"></param>
			/// <param name="affectedArea"></param>
			/// <returns></returns>
			virtual bool UnSelect(IEnvelope ^tolerant, IEnvelope ^strict, SelectionModes mode, [System::Runtime::InteropServices::Out] IEnvelope ^%affectedArea);

			/// <summary>
			/// Gets or sets the boolean that controls whether or not items from the layer can be selected
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property bool SelectionEnabled
			{
				virtual bool get() sealed;
				virtual void set(bool value) sealed;
			}

			/// <summary>
			/// Fires the SelectionChanged event
			/// </summary>
		protected:
			virtual void OnSelectionChanging(ISelection ^selection);

			/// <summary>
			/// Fires the SelectionChanged event
			/// </summary>
			virtual void OnSelectionChanged();

			#pragma endregion
		};




	}
}
