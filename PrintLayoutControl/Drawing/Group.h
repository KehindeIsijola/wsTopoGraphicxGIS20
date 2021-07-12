#pragma once

#include "Layer.h"
#include "Vectors/SelectionModes.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class ILayerCollection; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IFrame; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ILayer; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ILegendItem; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class EnvelopeArgs; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class FeatureLayerSelectionEventArgs; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/9/2009 5:59:10 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Diagnostics;
using namespace System::Drawing;
using namespace System::Linq;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Components;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Serialization;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// Group
		/// </summary>
		public ref class Group : Layer, IGroup
		{


			#pragma region Private Variables

		private:
			int _handle = 0;
			Image ^_image;
			ILegend ^_legend;
			IGroup ^_parentGroup;
			bool _stateLocked = false;
			bool _selectionEnabled = false;
			ILayerCollection ^_layers;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of Group
			/// </summary>
		public:
			Group();



			/// <summary>
			/// Creates a group that sits in a layer list and uses the specified progress handler
			/// </summary>
			/// <param name="container">the layer list</param>
			/// <param name="frame"></param>
			/// <param name="progressHandler">the progress handler</param>
			Group(System::Collections::Generic::ICollection<ILayer^> ^container, IFrame ^frame, IProgressHandler ^progressHandler);

		private:
			void Configure();



			#pragma endregion

			#pragma region Methods

		public:
			virtual Size ^GetLegendSymbolSize() override;

			/// <summary>
			/// As a group, MapFrames can either receive layers or groups, but not
			/// sub-members like symbolizers or icons.
			/// </summary>
			/// <param name="item">The ILegendItem to receive</param>
			/// <returns>Boolean that is true if the item can be received</returns>
			virtual bool CanReceiveItem(ILegendItem ^item) override;


			/// <summary>
			/// Returns a snapshot image of this group
			/// </summary>
			/// <param name="imgWidth">Width in pixels of the returned image (height is determined by the number of layers in the group)</param>
			/// <returns>Bitmap of the group and sublayers (expanded)</returns>
			Bitmap ^Legend_SnapShot(int imgWidth);

			/// <summary>
			/// Invalidates the specified region in each of the layers in this group.
			/// </summary>
			/// <param name="region">The envelope region</param>
			virtual void Invalidate(IEnvelope ^region) override;

			/// <summary>
			/// Overrides the basic behavior for Invalidation to ensure that each of the
			/// sub layers also are invalidated.
			/// </summary>
			virtual void Invalidate() override;

			/// <summary>
			/// Removes any members from existing in the selected state
			/// </summary>
			/// <param name="affectedAreas">The region of the selection that was cleared</param>
			/// <returns>Boolean, true if any sub-members of the group were changed by the clear method</returns>
			virtual bool ClearSelection([System::Runtime::InteropServices::Out] IEnvelope ^%affectedAreas) override;



			/// <summary>
			/// Adds any members found in the specified region to the selected state as long as SelectionEnabled is set to true.
			/// </summary>
			/// <param name="tolerant">The geographic region where selection occurs</param>
			/// <param name="mode">The selection mode</param>
			/// <param name="affectedArea">The envelope affected area</param>
			/// <returns>Boolean, true if any members were added to the selection</returns>
			virtual bool Select(IEnvelope ^tolerant, IEnvelope ^strict, SelectionModes mode, [System::Runtime::InteropServices::Out] IEnvelope ^%affectedArea) override;

			/// <summary>
			/// Inverts the selected state of any members in the specified region.
			/// </summary>
			/// <param name="tolerant">The geographic region to invert the selected state of members</param>
			/// <param name="mode">The selection mode determining how to test for intersection</param>
			/// <param name="affectedArea">The geographic region encapsulating the changed members</param>
			/// <returns>boolean, true if members were changed by the selection process.</returns>
			virtual bool InvertSelection(IEnvelope ^tolerant, IEnvelope ^strict, SelectionModes mode, [System::Runtime::InteropServices::Out] IEnvelope ^%affectedArea) override;

			/// <summary>
			/// Adds any members found in the specified region to the selected state as long as SelectionEnabled is set to true.
			/// </summary>
			/// <param name="tolerant">The geographic region where selection occurs</param>
			/// <param name="mode">The selection mode</param>
			/// <param name="affectedArea">The envelope affected area</param>
			/// <returns>Boolean, true if any members were added to the selection</returns>
			virtual bool UnSelect(IEnvelope ^tolerant, IEnvelope ^strict, SelectionModes mode, [System::Runtime::InteropServices::Out] IEnvelope ^%affectedArea) override;

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Boolean, true if any sub-layers in the group are visible.  Setting this
			/// will force all the layers in this group to become visible.
			/// </summary>
			property bool IsVisible
			{
				virtual bool get() override;
				virtual void set(bool value) override;
			}

			/// <summary>
			/// The envelope that contains all of the layers for this data frame.  Essentially this would be
			/// the extents to use if you want to zoom to the world view.
			/// </summary>
			property IEnvelope ^Envelope
			{
				virtual IEnvelope ^get() override;

			}

			/// <summary>
			/// Gets the integer handle for this group
			/// </summary>
			property int Handle
			{
				int get();
			protected:
				void set(int value);
			}

			/// <summary>
			/// Gets or sets the icon
			/// </summary>
			property Image ^Icon
			{
				Image ^get();
				void set(Image ^value);
			}

			/// <summary>
			/// Gets the currently invalidated region as a union of all the 
			/// invalidated regions of individual layers in this group.
			/// </summary>
			property IEnvelope ^InvalidRegion
			{
				virtual IEnvelope ^get() override;

			}


			/// <summary>
			/// Gets the layer handle of the specified layer
			/// </summary>
			/// <param name="PositionInGroup">0 based index into list of layers</param>
			/// <returns>Layer's handle on success, -1 on failure</returns>
			int LayerHandle(int PositionInGroup);



			/// <summary>
			/// gets or sets the list of layers.
			/// </summary>
			[ShallowCopy]
			property ILayerCollection ^Layers
			{
				ILayerCollection ^get();
			protected:
				void set(ILayerCollection ^value);
			}

			/// <summary>
			/// Returns the count of the layers that are currently stored in this map frame.
			/// </summary>
			property int LayerCount
			{
				int get();
			}

			/// <summary>
			/// Gets a boolean that is true if any of the immediate layers or groups contained within this
			/// control are visible.  Setting this will set the visibility for each of the members of this
			/// map frame.
			/// </summary>
			property bool LayersVisible
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Gets the legend that this group belongs to... regardless of how deep the item is.
			/// </summary>
			property ILegend ^Legend
			{
				ILegend ^get();
			protected:
				void set(ILegend ^value);
			}

			/// <summary>
			/// This is a different view of the layers cast as legend items.  This allows
			/// easier cycling in recursive legend code.
			/// </summary>
			property IEnumerable<ILegendItem^> ^LegendItems
			{
				virtual IEnumerable<ILegendItem^> ^get() override;
			}


			/// <summary>
			/// Gets the parent group of this group. 
			/// </summary>
			property IGroup ^ParentGroup
			{
				IGroup ^get();
			protected:
				void set(IGroup ^value);
			}

			/// <summary>
			/// Gets or sets the progress handler to use.  Setting this will set the progress handler for
			/// each of the layers in this map frame.
			/// </summary>
			property IProgressHandler ^ProgressHandler
			{
				virtual IProgressHandler ^get() override;
				virtual void set(IProgressHandler ^value) override;
			}



			/// <summary>
			/// gets or sets the locked property, which prevents the user from changing the visual state 
			/// except layer by layer
			/// </summary>
			property bool StateLocked
			{
				bool get();
				void set(bool value);
			}



			#pragma endregion





			#pragma region Private Methods

		private:
			void Remove_Click(Object ^sender, EventArgs ^e);

			void ZoomToGroup_Click(Object ^sender, EventArgs ^e);

			void CreateGroup_Click(Object ^sender, EventArgs ^e);

			/// <summary>
			/// Creates an overrideable method when sub-groups are being created
			/// </summary>
		protected:
			virtual void OnCreateGroup();

		private:
			void Layers_ItemChanged(Object ^sender, EventArgs ^e);

			void Layers_LayerVisibleChanged(Object ^sender, EventArgs ^e);

			void Layers_ZoomToLayer(Object ^sender, EnvelopeArgs ^e);

			/// <summary>
			/// Given a new LayerCollection, we need to be sensitive to certain events
			/// </summary>
		protected:
			virtual void Handle_Layer_Events(ILayerCollection ^collection);



		private:
			void collection_SelectionChanging(Object ^sender, FeatureLayerSelectionEventArgs ^e);


			/// <summary>
			/// When setting an old layer collection it is advisable to not only add
			/// new handlers to the new collection, but remove the handlers related
			/// to the old collection.
			/// </summary>
			/// <param name="collection"></param>
		protected:
			virtual void Ignore_Layer_Events(ILayerCollection ^collection);

			#pragma endregion


		};
	}
}
