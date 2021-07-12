using namespace System;

#include "MapGroup.h"
#include "IMapFrame.h"
#include "MapLayerCollection.h"
#include "MapArgs.h"
#include "IMapLayer.h"
#include "IMapLayerCollection.h"

using namespace System::Collections::Generic;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Map
	{

		MapGroup::MapGroup()
		{
			Configure();
		}

		MapGroup::MapGroup(ICollection<ILayer^> ^container, IMapFrame ^frame, IProgressHandler ^progressHandler) : Group(container, frame, progressHandler)
		{
			Layers = gcnew MapLayerCollection(MapFrame, this, progressHandler);
			Configure();
		}

		void MapGroup::Configure()
		{

		}

		void MapGroup::DrawRegions(MapArgs ^args, List<IEnvelope^> ^regions)
		{
			if (Layers == nullptr)
			{
				return;
			}
			for each (IMapLayer ^layer in Layers)
			{
				if (!layer->IsVisible)
				{
					continue;
				}
				if (layer->UseDynamicVisibility)
				{
					if (MapFrame->Extents->Width > layer->DynamicVisibilityWidth)
					{
						continue; // skip the geoLayer if we are zoomed out too far.
					}
				}
				layer->DrawRegions(args, regions);
			}
		}

		IMapLayerCollection ^MapGroup::Layers::get()
		{
			return dynamic_cast<IMapLayerCollection^>(Group::Layers);
		}

		void MapGroup::Layers::set(IMapLayerCollection ^value)
		{
			Group::Layers = value;
		}

		IMapFrame ^MapGroup::MapFrame::get()
		{
			return dynamic_cast<IMapFrame^>(Group::MapFrame);
		}

		void MapGroup::MapFrame::set(IMapFrame ^value)
		{
			Group::MapFrame = value;
		}

		void MapGroup::OnCreateGroup()
		{
			MapGroup ^grp = gcnew MapGroup(Layers, MapFrame, ProgressHandler);
			grp->LegendText = "New Group";
		}
	}
}
