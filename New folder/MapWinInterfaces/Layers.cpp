#include "Layers.h"
#include "Legend.h"
#include "Layer.h"
#include "globals.h"
#include "Group.h"

namespace LegendControl
{

	Layers::Layers(Legend *leg) : legend(leg)
	{
		// The next line MUST GO FIRST in the constructor

		// The previous line MUST GO FIRST in the constructor
	}

	int Layers::getCount() const
	{
		if (this->legend == nullptr)
		{
			return 0;
		}

		return this->legend->m_Map == nullptr ? 0 : this->legend->m_Map.NumLayers;
	}

	Layer *Layers::operator [](int position)
	{
		if (position >= 0 && position < this->getCount())
		{
			auto handle = this->legend->m_Map.get_LayerHandle(position);
			return this->legend->FindLayerByHandle(handle);
		}

		globals::LastError = L"Invalid Layer Position";
		return nullptr;
	}

	int Layers::Add(std::any newLayer, bool visible)
	{
		return this->legend->AddLayer(newLayer, visible);
	}

	int Layers::Add(std::any newLayer, bool visible, bool placeAboveCurrentlySelected)
	{
		return this->legend->AddLayer(newLayer, visible, placeAboveCurrentlySelected);
	}

	int Layers::Add(std::any newLayer, bool visible, int targetGroupHandle)
	{
		return this->legend->AddLayer(newLayer, visible, targetGroupHandle);
	}

	int Layers::Add(bool legendVisible, std::any newLayer, bool mapVisible)
	{
		return this->legend->AddLayer(newLayer, mapVisible, -1, legendVisible);
	}

	void Layers::Clear()
	{
		this->legend->ClearLayers();
	}

	void Layers::CollapseAll()
	{
		this->legend->Lock();
		int i;

		auto count = this->getCount();
		for (i = 0; i < count; i++)
		{
			this->operator[](i)->setExpanded(false);
		}

		this->legend->Unlock();
	}

	void Layers::ExpandAll()
	{
		this->legend->Lock();
		int i;

		auto count = this->getCount();
		for (i = 0; i < count; i++)
		{
			this->operator[](i)->setExpanded(true);
		}

		this->legend->Unlock();
	}

	int Layers::GroupOf(int layerHandle)
	{
		int layerIndex, groupIndex;
		auto lyr = this->legend->FindLayerByHandle(layerHandle, groupIndex, layerIndex);

		if (lyr != nullptr)
		{
			auto grp = static_cast<Group*>(this->legend->m_AllGroups[groupIndex]);
			return grp->getHandle();
		}

		globals::LastError = L"Invalid Layer Handle";
		return -1;
	}

	bool Layers::IsValidHandle(int handle)
	{
		return this->legend->m_Map.get_LayerPosition(handle) >= 0;
	}

	Layer *Layers::ItemByHandle(int handle)
	{
		return this->legend->FindLayerByHandle(handle);
	}

	bool Layers::MoveLayer(int layerHandle, int targetGroupHandle, int positionInGroup)
	{
		return this->legend->MoveLayer(targetGroupHandle, layerHandle, positionInGroup);
	}

	bool Layers::MoveLayerWithinGroup(int lyrHandle, int newPosition)
	{
		int groupIndex, layerIndex;

		if (this->legend->FindLayerByHandle(lyrHandle, groupIndex, layerIndex) != nullptr)
		{
			auto grp = static_cast<Group*>(this->legend->m_AllGroups[groupIndex]);
			return this->legend->MoveLayer(grp->getHandle(), lyrHandle, newPosition);
		}

		globals::LastError = L"Invalid Layer Handle";
		return false;
	}

	int Layers::PositionInGroup(int layerHandle)
	{
		int layerIndex, groupIndex;
		auto lyr = this->legend->FindLayerByHandle(layerHandle, groupIndex, layerIndex);

		if (lyr != nullptr)
		{
			return layerIndex;
		}

		globals::LastError = L"Invalid Layer Handle";
		return -1;
	}

	bool Layers::Remove(int layerHandle)
	{
		return this->legend->RemoveLayer(layerHandle);
	}
}
