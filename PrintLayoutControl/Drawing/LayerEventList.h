#pragma once

#include "ILayerEventList.h"
#include "EnvelopeArgs.h"
#include "Vectors/FeatureLayerSelectionEventArgs.h"
#include "ILayer.h"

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
using namespace System;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Main;


namespace TopoGraphicxGIS
{
	namespace Drawing
	{
		/// <summary>
		/// This extends the ChangeEventList by providing methods that allow access by an object Key, and will pass 
		/// </summary>
		generic<typename T> where T : ref class, ILayer
		public ref class LayerEventList : ChangeEventList<T>, ILayerEventList<T>
		{

			#pragma region Events

			/// <summary>
			/// Occurs if the maps should zoom to this layer.
			/// </summary>
		public:
			virtual event EventHandler<EnvelopeArgs^> ^ZoomToLayer;

			/// <summary>
			/// Occurs when one of the layers in this collection changes visibility.
			/// </summary>
			virtual event EventHandler ^LayerVisibleChanged;

			/// <summary>
			/// Occurs when a layer is added to this item.
			/// </summary>
			virtual event EventHandler<LayerEventArgs^> ^LayerAdded;

			/// <summary>
			/// Occurs immedately after a layer is selected.
			/// </summary>
			virtual event EventHandler<LayerEventArgs^> ^LayerSelected;


			/// <summary>
			/// Occurs when the selection on a feature layer changes.
			/// </summary>
			virtual event EventHandler<FeatureLayerSelectionEventArgs^> ^SelectionChanging;

			/// <summary>
			/// Occurs after the selection has changed, and all the layers have had their selection information updated.
			/// </summary>
			virtual event EventHandler ^SelectionChanged;

			#pragma endregion


			#pragma region Private Variables

		private:
			bool _isInitialized = false; // True if layers already existed before a member change
			ILayer ^_selectedLayer;
			bool _layerAddedFired = false;
			#pragma endregion

			#pragma region Constructors


			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// This selects the layer with the specified integer index
			/// </summary>
			/// <param name="index">THe zero based integer index</param>
		public:
			virtual void SelectLayer(int index) sealed
			{
				_selectedLayer = this[index];
			}



			#pragma endregion

			#pragma region Properties




			/// <summary>
			/// The envelope that contains all of the layers for this data frame.  Essentially this would be
			/// the extents to use if you want to zoom to the world view.
			/// </summary>
			property IEnvelope ^Envelope
			{
				virtual IEnvelope ^get()
				{
					IEnvelope ^env = gcnew Envelope();
					if (Count == 0)
					{
						return env;
					}
					for each (T lyr in this)
					{
						env->ExpandToInclude(lyr->Envelope);
					}
					return env;
				}
			}









			#pragma endregion


			/// <summary>
			/// Extends the event listeners to include events like ZoomToLayer and VisibleChanged
			/// </summary>
			/// <param name="item"></param>
		protected:
			virtual void OnInclude(T item) override
			{
				item->ZoomToLayer += Layer_ZoomToLayer;
				item->VisibleChanged += Layer_VisibleChanged;
				item->FinishedLoading += item_FinishedLoading;
				item->SelectionChanging += selectable_SelectionChanging;
				item->SelectionChanged += selectable_SelectionChanged;
				ChangeEventList<T>::OnInclude(item);
				OnListChanged();
			}

			/// <summary>
			/// 
			/// </summary>
			/// <param name="sender"></param>
			/// <param name="e"></param>
		private:
			void selectable_SelectionChanged(Object ^sender, EventArgs ^e)
			{
				OnSelectionChanged();
			}

			/// <summary>
			/// Occurs when the selection is changed
			/// </summary>
		protected:
			virtual void OnSelectionChanged()
			{
				SelectionChanged(this, gcnew EventArgs());
			}


			/// <summary>
			/// Ensures that we re-draw the content when inserting new layers
			/// </summary>
			/// <param name="item"></param>
			virtual void OnIncludeComplete(T item) override
			{
				ILayer ^layer = item;
				if (layer->IsFinishedLoading)
				{
					OnLayerAdded(this, gcnew LayerEventArgs(layer));
				}
			}

			/// <summary>
			/// Removes the extended event listeners once a layer is removed from this list.
			/// </summary>
			/// <param name="item"></param>
			virtual void OnExclude(T item) override
			{
				item->ZoomToLayer -= Layer_ZoomToLayer;
				item->VisibleChanged -= Layer_VisibleChanged;
				item->FinishedLoading -= item_FinishedLoading;
				item->SelectionChanging -= selectable_SelectionChanged;
				item->SelectionChanged -= selectable_SelectionChanged;

				ChangeEventList<T>::OnExclude(item);
				OnListChanged();
			}


			/// <summary>
			/// Handles the default selection behavior and fires the LayerSelected event.
			/// </summary>
			/// <param name="index">The integer index of the layer being selected</param>
			virtual void OnLayerSelected(int index)
			{
				_selectedLayer = ChangeEventList<T>::default[index];
				_selectedLayer->IsSelected = true;
				LayerSelected(this, gcnew LayerEventArgs(_selectedLayer));
			}
			/// <summary>
			/// Fires the LayerSelected event and adjusts the selected state of the layer.
			/// </summary>
			/// <param name="layer">The layer to select</param>
			virtual void OnLayerSelected(ILayer ^layer)
			{
				_selectedLayer = layer;
				_selectedLayer->IsSelected = true;
				LayerSelected(this, gcnew LayerEventArgs(_selectedLayer));
			}


			/// <summary>
			/// Fires the ItemChanged event and the MembersChanged event and resets any cached lists
			/// </summary>
			virtual void OnListChanged() override
			{
				if (ChangesSuspended)
				{
					ChangeEventList<T>::OnListChanged();
					return;
				}
				if (_isInitialized == false)
				{
					if (Count > 0)
					{
						_isInitialized = true;
					}
				}
				else
				{
					if (Count == 0)
					{
						_isInitialized = false;
					}
				}

				// reset cached extra lists if any

				ChangeEventList<T>::OnListChanged();
			}



			/// <summary>
			/// Fires the ZoomToLayer method when one of the layers fires its ZoomTo event
			/// </summary>
			/// <param name="sender">The layer to zoom to</param>
			/// <param name="e">The extent of the layer</param>
			virtual void OnZoomToLayer(Object ^sender, EnvelopeArgs ^e)
			{
				// Just forward the event
				ZoomToLayer(sender, e);
			}

			/// <summary>
			/// Fires the LayerAdded event
			/// </summary>
			/// <param name="sender">The layer that was added</param>
			/// <param name="e">LayerEventArgs</param>
			virtual void OnLayerAdded(Object ^sender, LayerEventArgs ^e)
			{
				if (ChangesSuspended)
				{
					_layerAddedFired = true;
					return;
				}
				LayerAdded(sender, e);
			}



			/// <summary>
			/// This occurs when the Resume events method is fired.
			/// </summary>
			virtual void OnResumeEvents() override
			{
				if (_layerAddedFired)
				{
					OnLayerAdded(this, gcnew LayerEventArgs(nullptr));
				}
				ChangeEventList<T>::OnResumeEvents();
			}

			/// <summary>
			/// Fires the selection changed event
			/// </summary>
			/// <param name="sender">the object sender of the event</param>
			/// <param name="args">The FeatureLayerSelectionEventArgs of the layer</param>
			virtual void OnSelectionChanging(Object ^sender, FeatureLayerSelectionEventArgs ^args)
			{
				SelectionChanging(sender, args);
			}




		private:
			void item_FinishedLoading(Object ^sender, EventArgs ^e)
			{
				OnLayerAdded(this, gcnew LayerEventArgs(dynamic_cast<ILayer^>(sender)));
			}

			void Layer_VisibleChanged(Object ^sender, EventArgs ^e)
			{
				LayerVisibleChanged(sender, e);
			}

			void Layer_ZoomToLayer(Object ^sender, EnvelopeArgs ^e)
			{
				OnZoomToLayer(sender, e);
			}

			void selectable_SelectionChanging(Object ^sender, FeatureLayerSelectionEventArgs ^e)
			{
				OnSelectionChanging(sender, e);
			}





		};
	}
}
