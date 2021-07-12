using namespace System;

#include "LegendItemEM.h"
#include "ILegendItem.h"
#include "IFrame.h"

using namespace System::Collections::Generic;
using namespace System::Linq;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		ILegendItem ^LegendItemEM::GetValidContainerFor(ILegendItem ^startItem, ILegendItem ^dropItem)
		{
			if (startItem == nullptr)
			{
				return nullptr;
			}
			if (dropItem == nullptr)
			{
				return nullptr;
			}
			if (startItem->CanReceiveItem(dropItem))
			{
				return startItem;
			}
			ILegendItem ^item = startItem;
			while ((item = item->GetParentItem()) != nullptr)
			{
				if (item->CanReceiveItem(dropItem))
				{
					return item;
				}
			}
			return nullptr;
		}

		int LegendItemEM::InsertIndex(ILegendItem ^startItem, ILegendItem ^dropItem)
		{
			ILegendItem ^container = GetValidContainerFor(startItem, dropItem);
			if (container == nullptr)
			{
				return -1;
			}
			ILegendItem ^insertTarget = GetInsertTarget(startItem, dropItem);
			if (insertTarget == nullptr)
			{
				return container->LegendItems->Count();
			}
			if (insertTarget == container)
			{
				return container->LegendItems->Count();
			}
			List<ILegendItem^> ^items = container->LegendItems->ToList();
			if (items->Contains(insertTarget))
			{
				return items->IndexOf(insertTarget);
			}
			return container->LegendItems->Count();
		}

		ILegendItem ^LegendItemEM::GetInsertTarget(ILegendItem ^startItem, ILegendItem ^dropItem)
		{
			if (startItem == nullptr)
			{
				return nullptr;
			}
			if (dropItem == nullptr)
			{
				return nullptr;
			}
			if (startItem->CanReceiveItem(dropItem))
			{
				return startItem;
			}
			ILegendItem ^item = startItem;
			while (item->GetParentItem() != nullptr)
			{
				if (item->GetParentItem().CanReceiveItem(dropItem))
				{
					return item;
				}
				item = item->GetParentItem();
			}
			return nullptr;
		}

		ILegendItem ^LegendItemEM::BottomMember(ILegendItem ^self)
		{
			if (self->LegendItems != nullptr && self->LegendItems->Count() > 0)
			{
				return BottomMember(self->LegendItems->First());
			}
			return self;
		}

		IFrame ^LegendItemEM::ParentMapFrame(ILegendItem ^self)
		{
			ILegendItem ^current = self;
			IFrame ^frame = dynamic_cast<IFrame^>(current);
			while (current != nullptr)
			{
				if (frame != nullptr)
				{
					return frame;
				}
				current = current->GetParentItem();
				frame = dynamic_cast<IFrame^>(current);
			}
			return nullptr;
		}
	}
}
