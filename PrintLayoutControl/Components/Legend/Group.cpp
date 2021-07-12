#include "Group.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		Group::Group()
		{
			LegendItem::LegendSymbolMode = SymbolModes::GroupSymbol;
			_layers = gcnew LayerCollection();
			LegendItem::ContextMenuItems = gcnew List<MenuItem^>();
			_children = gcnew List<IGroup^>();
			IsDragable = true;
		}

		Size ^Group::GetLegendSymbolSize()
		{
			return gcnew Size(16, 16);
		}

		bool Group::CanReceiveItem(ILegendItem ^item)
		{
			// Groups can receive other groups or layers.
			ILayer ^lyr = dynamic_cast<ILayer^>(item);
			if (lyr != nullptr)
			{
				return true;
			}
			IGroup ^grp = dynamic_cast<IGroup^>(item);
			if (grp != nullptr)
			{
				return true;
			}
			return false;
		}

		int Group::LayerHandle(int PositionInGroup)
		{
			// potentially obsolete
			return 0;
		}

		void Group::LegendSymbol_Painted(Graphics ^g, Rectangle ^box)
		{
			bool TO_DO_DRAW_GROUP_SYMBOLS_TO_LEGEND = true;

		}

		Bitmap ^Group::SnapShot(int imgWidth)
		{
			// TO DO: Draw Code
			bool TO_DO_DRAW_GROUP_LEGEND_SNAPSHOT;
			return gcnew Bitmap(100, 100);
		}

		TopoGraphicxGIS::Drawing::ILegendItem ^ Group::GetParentItem()
		{
			throw gcnew System::NotImplementedException();
			// TODO: insert return statement here
		}

		void Group::SetParentItem(TopoGraphicxGIS::Drawing::ILegendItem ^value)
		{
			throw gcnew System::NotImplementedException();
		}

		int Group::Handle::get()
		{
			return _handle;
		}

		void Group::Handle::set(int value)
		{
			_handle = value;
		}

		int Group::LayerCount::get()
		{
			return _layers->Count;
		}

		ILayerCollection ^Group::Layers::get()
		{
			return _layers;
		}

		void Group::Layers::set(ILayerCollection ^value)
		{
			_layers = value;
		}

		bool Group::LayersVisible::get()
		{
			for each (ILayer ^layer in _layers)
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
			for each (ILayer ^layer in _layers)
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

		Image ^Group::Icon::get()
		{
			return _image;
		}

		void Group::Icon::set(Image ^value)
		{
			_image = value;
		}

		IGroup ^Group::ParentGroup::get()
		{
			return _parent;
		}

		void Group::ParentGroup::set(IGroup ^value)
		{
			_parent = value;
		}

		bool Group::StateLocked::get()
		{
			return _stateLocked;
		}

		void Group::StateLocked::set(bool value)
		{
			_stateLocked = value;
		}

		String ^Group::Tag::get()
		{
			return _tag;
		}

		void Group::Tag::set(String ^value)
		{
			_tag = value;
		}
	}
}
