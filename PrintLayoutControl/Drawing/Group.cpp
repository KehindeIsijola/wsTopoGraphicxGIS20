#include "Group.h"
#include "ILayerCollection.h"
#include "IFrame.h"
#include "ILayer.h"
#include "LayerCollection.h"
#include "ILegendItem.h"
#include "EnvelopeArgs.h"
#include "Vectors/FeatureLayerSelectionEventArgs.h"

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

		Group::Group()
		{
			Configure();
		}

		Group::Group(System::Collections::Generic::ICollection<ILayer^> ^container, IFrame ^frame, IProgressHandler ^progressHandler) : Layer(container, progressHandler)
		{
			MapFrame = frame;
			Configure();
		}

		void Group::Configure()
		{
			Layers = gcnew LayerCollection(MapFrame, this);
			_stateLocked = false;
			IsDragable = true;
			Layer::IsExpanded = true;
			ContextMenuItems = gcnew List<MenuItem^>();
			ContextMenuItems->Add(gcnew MenuItem("Remove Group", Remove_Click));
			ContextMenuItems->Add(gcnew MenuItem("Zoom to Group", ZoomToGroup_Click));
			ContextMenuItems->Add(gcnew MenuItem("Create new Group", CreateGroup_Click));
			_selectionEnabled = true;
		}

		Size ^Group::GetLegendSymbolSize()
		{
			return gcnew Size(16, 16);
		}

		bool Group::CanReceiveItem(ILegendItem ^item)
		{
			ILayer ^lyr = dynamic_cast<ILayer^>(item);
			if (lyr != nullptr)
			{
				if (lyr != this)
				{
					return true; // don't allow groups to add to themselves
				}
			}
			return false;
		}

		Bitmap ^Group::Legend_SnapShot(int imgWidth)
		{
			bool TO_DO_GROUP_LEGEND_SNAPSHOT;
			return gcnew Bitmap(100, 100);
		}

		void Group::Invalidate(IEnvelope ^region)
		{
			for each (ILayer ^layer in Layers)
			{
				layer->Invalidate(region);
			}
		}

		void Group::Invalidate()
		{
			for each (ILayer ^layer in Layers)
			{
				layer->Invalidate();
			}
		}

		bool Group::ClearSelection([System::Runtime::InteropServices::Out] IEnvelope ^%affectedAreas)
		{
			affectedAreas = gcnew Envelope();
			bool changed = false;
			if (!_selectionEnabled)
			{
				return false;
			}
			for each (ILayer ^layer in Layers)
			{
				IEnvelope ^layerArea;
				if (layer->ClearSelection(layerArea))
				{
					changed = true;
				}
				affectedAreas->ExpandToInclude(layerArea);
			}
			OnSelectionChanged(); // fires only AFTER the individual layers have fired their events.
			return changed;
		}

		bool Group::Select(IEnvelope ^tolerant, IEnvelope ^strict, SelectionModes mode, [System::Runtime::InteropServices::Out] IEnvelope ^%affectedArea)
		{

			affectedArea = gcnew Envelope();
			if (!_selectionEnabled)
			{
				return false;
			}
			bool somethingChanged = false;
			MapFrame->Layers.SuspendEvents();

			for each (ILayer ^s in Layers)
			{
				if (s->SelectionEnabled == false)
				{
					continue;
				}
				IEnvelope ^layerArea;

				if (s->Select(tolerant, strict, mode, layerArea))
				{
					somethingChanged = true;
				}


				affectedArea->ExpandToInclude(layerArea);

			}
			Stopwatch ^sw = gcnew Stopwatch();
			sw->Start();
			MapFrame->Layers.ResumeEvents();
			sw->Stop();
			Debug::WriteLine("ResumeEvents: " + sw->ElapsedMilliseconds);
			OnSelectionChanged(); // fires only AFTER the individual layers have fired their events.

			return somethingChanged;
		}

		bool Group::InvertSelection(IEnvelope ^tolerant, IEnvelope ^strict, SelectionModes mode, [System::Runtime::InteropServices::Out] IEnvelope ^%affectedArea)
		{
			affectedArea = gcnew Envelope();
			if (!_selectionEnabled)
			{
				return false;
			}
			bool somethingChanged = false;
			MapFrame->Layers.SuspendEvents();
			for each (ILayer ^s in Layers)
			{
				IEnvelope ^layerArea;
				if (s->InvertSelection(tolerant, strict, mode, layerArea))
				{
					somethingChanged = true;
				}
				affectedArea->ExpandToInclude(layerArea);
			}
			MapFrame->Layers.ResumeEvents();
			OnSelectionChanged(); // fires only AFTER the individual layers have fired their events.
			return somethingChanged;
		}

		bool Group::UnSelect(IEnvelope ^tolerant, IEnvelope ^strict, SelectionModes mode, [System::Runtime::InteropServices::Out] IEnvelope ^%affectedArea)
		{
			affectedArea = gcnew Envelope();
			if (!_selectionEnabled)
			{
				return false;
			}
			bool somethingChanged = false;
			MapFrame->Layers.SuspendEvents();
			for each (ILayer ^s in Layers)
			{
				IEnvelope ^layerArea;
				if (s->UnSelect(tolerant, strict, mode, layerArea))
				{
					somethingChanged = true;
				}
				affectedArea->ExpandToInclude(layerArea);
			}
			MapFrame->Layers.ResumeEvents();
			OnSelectionChanged(); // fires only AFTER the individual layers have fired their events.
			return somethingChanged;
		}

		bool Group::IsVisible::get()
		{
			for each (ILayer ^lyr in Layers)
			{
				if (lyr->IsVisible)
				{
					return true;
				}
			}
			return false;
		}

		void Group::IsVisible::set(bool value)
		{
			for each (ILayer ^lyr in Layers)
			{
				lyr->IsVisible = value;
			}
			Layer::IsVisible = value;

		}

		IEnvelope ^Group::Envelope::get()
		{
			if (Layers == nullptr || Layers->Count == 0)
			{
				return nullptr;
			}

			IEnvelope ^env = Layers[0].Envelope;
			for each (ILayer ^layer in Layers)
			{
				env->ExpandToInclude(layer->Envelope);
			}

			return env;
		}

		int Group::Handle::get()
		{
			return _handle;
		}

		void Group::Handle::set(int value)
		{
			_handle = value;
		}

		Image ^Group::Icon::get()
		{
			return _image;
		}

		void Group::Icon::set(Image ^value)
		{
			_image = value;
		}

		IEnvelope ^Group::InvalidRegion::get()
		{
			IEnvelope ^result = gcnew Envelope();
			for each (ILayer ^lyr in Layers)
			{
				if (lyr->InvalidRegion != nullptr)
				{
					result->ExpandToInclude(lyr->InvalidRegion);
				}
			}
			return result;
		}

		int Group::LayerHandle(int PositionInGroup)
		{
			throw gcnew NotSupportedException();
		}

		ILayerCollection ^Group::Layers::get()
		{
			return _layers;
		}

		void Group::Layers::set(ILayerCollection ^value)
		{
			if (Layers != nullptr)
			{
				Ignore_Layer_Events(dynamic_cast<ILayerCollection^>(_layers));
			}
			Handle_Layer_Events(value);
			_layers = value;


		}

		int Group::LayerCount::get()
		{
			return _layers->Count;
		}

		bool Group::LayersVisible::get()
		{
			for each (ILayer ^layer in Layers)
			{
				if (layer->IsVisible)
				{
					return true;
				}
			}
			return false;
		}

		void Group::LayersVisible::set(bool value)
		{
			for each (ILayer ^layer in Layers)
			{
				layer->IsVisible = value;
			}
		}

		ILegend ^Group::Legend::get()
		{
			return _legend;
		}

		void Group::Legend::set(ILegend ^value)
		{
			_legend = value;
		}

		IEnumerable<ILegendItem^> ^Group::LegendItems::get()
		{
			return _layers->Cast<ILegendItem^>();
		}

		IGroup ^Group::ParentGroup::get()
		{
			return _parentGroup;
		}

		void Group::ParentGroup::set(IGroup ^value)
		{
			_parentGroup = value;
		}

		IProgressHandler ^Group::ProgressHandler::get()
		{
			return Layer::ProgressHandler;
		}

		void Group::ProgressHandler::set(IProgressHandler ^value)
		{
			Layer::ProgressHandler = value;
			for each (ILayer ^layer in Layers)
			{
				layer->ProgressHandler = value;
			}
		}

		bool Group::StateLocked::get()
		{
			return _stateLocked;
		}

		void Group::StateLocked::set(bool value)
		{
			_stateLocked = value;
		}

		void Group::Remove_Click(Object ^sender, EventArgs ^e)
		{
			OnRemoveItem();

		}

		void Group::ZoomToGroup_Click(Object ^sender, EventArgs ^e)
		{
			OnZoomToLayer(Envelope);
		}

		void Group::CreateGroup_Click(Object ^sender, EventArgs ^e)
		{
			OnCreateGroup();
		}

		void Group::OnCreateGroup()
		{
			Group ^grp = gcnew Group(Layers, MapFrame, ProgressHandler);
			grp->LegendText = "New Group";
		}

		void Group::Layers_ItemChanged(Object ^sender, EventArgs ^e)
		{
			OnItemChanged(sender);
		}

		void Group::Layers_LayerVisibleChanged(Object ^sender, EventArgs ^e)
		{
			OnVisibleChanged(sender, e);
		}

		void Group::Layers_ZoomToLayer(Object ^sender, EnvelopeArgs ^e)
		{
			OnZoomToLayer(e->Envelope);

		}

		void Group::Handle_Layer_Events(ILayerCollection ^collection)
		{
			if (collection == nullptr)
			{
				return;
			}
			collection->LayerVisibleChanged += Layers_LayerVisibleChanged;
			collection->ItemChanged += Layers_ItemChanged;
			collection->ZoomToLayer += Layers_ZoomToLayer;
			collection->SelectionChanging += collection_SelectionChanging;


		}

		void Group::collection_SelectionChanging(Object ^sender, FeatureLayerSelectionEventArgs ^e)
		{
			OnSelectionChanged();
		}

		void Group::Ignore_Layer_Events(ILayerCollection ^collection)
		{
			if (collection == nullptr)
			{
				return;
			}
			collection->LayerVisibleChanged -= Layers_LayerVisibleChanged;
			collection->ItemChanged -= Layers_ItemChanged;
			collection->ZoomToLayer -= Layers_ZoomToLayer;
			collection->SelectionChanging -= collection_SelectionChanging;
		}
	}
}
