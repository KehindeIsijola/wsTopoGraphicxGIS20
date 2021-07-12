using namespace System;

#include "LayerCollection.h"
#include "ILayer.h"
#include "IFrame.h"
#include "ILegendItem.h"

using namespace System::Collections::Generic;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		LayerCollection::LayerCollection(IFrame ^containerFrame)
		{
			_mapFrame = containerFrame;
			_parentGroup = containerFrame;
		}

		LayerCollection::LayerCollection(IFrame ^frame, IGroup ^parent)
		{
			_mapFrame = frame;
			_parentGroup = parent;
		}

		LayerCollection::LayerCollection()
		{

		}

		void LayerCollection::OnInclude(ILayer ^item)
		{
			item->SetParentItem(_parentGroup);
			item->MapFrame = _mapFrame;
			LayerEventList<ILayer^>::OnInclude(item);
		}

		void LayerCollection::OnExclude(ILayer ^item)
		{
			item->SetParentItem(nullptr);
			item->MapFrame = nullptr;
			LayerEventList<ILayer>::OnExclude(item);
		}

		int LayerCollection::Count::get()
		{
			return LayerEventList<ILayer>::Count;
		}

		IFrame ^LayerCollection::MapFrame::get()
		{
			return _mapFrame;
		}

		void LayerCollection::MapFrame::set(IFrame ^value)
		{
			_mapFrame = value;
		}

		ILayer ^LayerCollection::SelectedLayer::get()
		{
			return _selectedLayer;
		}

		void LayerCollection::SelectedLayer::set(ILayer ^value)
		{
			_selectedLayer = value;
			OnLayerSelected(_selectedLayer);
			OnListChanged();
		}

		int LayerCollection::IndexOf(ILegendItem ^item)
		{
			ILayer ^layer = dynamic_cast<ILayer^>(item);
			if (layer == nullptr)
			{
				return -1;
			}
			return LayerEventList<ILayer>::IndexOf(dynamic_cast<ILayer^>(item));
		}

		void LayerCollection::Insert(int index, ILegendItem ^item)
		{
			ILayer ^layer = dynamic_cast<ILayer^>(item);
			if (layer == nullptr)
			{
				return;
			}
			LayerEventList<ILayer>::Insert(index, layer);
		}

		IGroup ^LayerCollection::ParentGroup::get()
		{
			return _parentGroup;
		}

		void LayerCollection::ParentGroup::set(IGroup ^value)
		{
			_parentGroup = value;
		}

		void LayerCollection::AddRange(IEnumerable<ILegendItem^> ^collection)
		{
			for each (ILegendItem ^item in collection)
			{
				Add(dynamic_cast<ILayer^>(item));
			}
		}

		String ^LayerCollection::UnusedName(String ^baseName)
		{
			int i = 1;
			String ^name = baseName;
			bool duplicateExists = false;
			for (int j = 0; i < this->Count; i++)
			{
				if (this[j].LegendText != name)
				{
					continue;
				}
				duplicateExists = true;
				break;
			}
			while (duplicateExists)
			{
				duplicateExists = false;
				name = baseName + i;
				for (int j = 0; i < this->Count; i++)
				{
					if (this[j].LegendText != name)
					{
						continue;
					}
					duplicateExists = true;
					break;
				}
				i++;
			}
			return name;
		}
	}
}
