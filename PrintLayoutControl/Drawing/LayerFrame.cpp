#include "LayerFrame.h"
#include "C:/TopoGraphicxGIS20/TopoImages.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		LayerFrame::LayerFrame()
		{
			Configure();

		}

		LayerFrame::LayerFrame(IContainer ^container)
		{
			_parent = container;
			Configure();
		}

		void LayerFrame::Configure()
		{
			Layers = gcnew LayerCollection(this);
			Group::LegendText = "Map Layers";
			ContextMenuItems = gcnew List<MenuItem^>();
			ContextMenuItems->Add(gcnew MenuItem("Remove Map Frame",  this->Remove_Click));
			ContextMenuItems->Add(gcnew MenuItem("Zoom to Map Frame", this->ZoomToMapFrame_Click));
			ContextMenuItems->Add(gcnew MenuItem("Create Group", this->CreateGroup_Click));
			Group::LegendSymbolMode = SymbolModes::GroupSymbol;
			LegendType = LegendTypes::Group;
			MapFrame = this;
			ParentGroup = this;
			_drawingLayers = gcnew List<ILayer^>();
		}

		void LayerFrame::CreateGroup_Click(Object ^sender, EventArgs ^e)
		{
			OnCreateGroup();
		}

		List<ILayer^> ^LayerFrame::DrawingLayers::get()
		{
			return _drawingLayers;
		}

		void LayerFrame::DrawingLayers::set(List<ILayer^> ^value)
		{
			_drawingLayers = value;
		}

		void LayerFrame::LegendSymbol_Painted(Graphics ^g, Rectangle box)
		{
			g->DrawIcon(TopoGraphicxGIS::Images::Layers, box);
		}

		Envelope ^LayerFrame::Envelope::get()
		{
			if (Group::Envelope == nullptr)
			{
				return gcnew Geometries::Envelope(-180, 180, -90, 90);
			}
			return Group::Envelope;
		}

		void LayerFrame::Remove_Click(Object ^sender, EventArgs ^e)
		{
			OnRemoveItem();

		}

		void LayerFrame::ZoomToMapFrame_Click(Object ^sender, EventArgs ^e)
		{
			Extents = Envelope;
		}

		IContainer ^LayerFrame::Parent::get()
		{
			return _parent;
		}

		Envelope ^LayerFrame::Extents::get()
		{
			return _extents;
		}

		void LayerFrame::Extents::set(Geometries::Envelope ^value)
		{
			_extents = value;
			OnExtentsChanged(this, gcnew EnvelopeArgs(_extents));
		}

		bool LayerFrame::IsVisible::get()
		{
			return Group::IsVisible;
		}

		void LayerFrame::IsVisible::set(bool value)
		{
			if (Group::IsVisible != value)
			{
				// switching values
				Group::IsVisible = value;
				OnItemChanged();
			}

		}

		bool LayerFrame::PreventExtentsChanged::get()
		{
			return _preventExtentsChanged;
		}

		void LayerFrame::PreventExtentsChanged::set(bool value)
		{
			_preventExtentsChanged = value;
		}

		ILayer ^LayerFrame::SelectedLayer::get()
		{
			if (Layers != nullptr)
			{
				return Layers->SelectedLayer;
			}
			return nullptr;
		}

		System::Drawing::Drawing2D::SmoothingMode ^LayerFrame::SmoothingMode::get()
		{
			return _smoothingMode;
		}

		void LayerFrame::SmoothingMode::set(System::Drawing::Drawing2D::SmoothingMode ^value)
		{
			_smoothingMode = value;
		}

		Envelope ^LayerFrame::ViewExtents::get()
		{
			if (Extents != nullptr)
			{
				Geometries::Envelope ^view = Extents->Copy();
				view->ExpandBy(-Extents->Width / 3, -Extents->Height / 3);
				return view;
			}
			return gcnew TopoGraphicxGIS::Geometries::Envelope();
		}

		void LayerFrame::Layer_ZoomToLayer(Object ^sender, EnvelopeArgs ^e)
		{

			Extents = e->Envelope;

		}

		void LayerFrame::OnExtentsChanged(Object ^sender, EnvelopeArgs ^e)
		{
			if (_preventExtentsChanged)
			{
				return;
			}
			ExtentsChanged(sender, e);
		}

		void LayerFrame::OnUpdateMap()
		{
			UpdateMap(this, gcnew EventArgs());
		}

		void LayerFrame::Handle_Layer_Events(ILayerCollection ^collection)
		{
			collection->ZoomToLayer += Layer_ZoomToLayer;
			Group::Handle_Layer_Events(collection);
		}

		void LayerFrame::Ignore_Layer_Events(ILayerCollection ^collection)
		{
			if (collection == nullptr)
			{
				return;
			}
			collection->ZoomToLayer -= Layer_ZoomToLayer;
			Group::Ignore_Layer_Events(collection);
		}
	}
}
