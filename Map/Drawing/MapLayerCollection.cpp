#include "MapLayerCollection.h"
#include "Vectors/ClipArgs.h"
#include "IMapFrame.h"
#include "IMapGroup.h"
#include "IMapLayer.h"
#include "Vectors/IMapFeatureLayer.h"
#include "Vectors/IMapPointLayer.h"
#include "Vectors/MapPointLayer.h"
#include "Vectors/IMapLineLayer.h"
#include "Vectors/MapLineLayer.h"
#include "Vectors/IMapPolygonLayer.h"
#include "Vectors/MapPolygonLayer.h"
#include "Rasters/IMapRasterLayer.h"
#include "Rasters/MapRasterLayer.h"
#include "Images/IMapImageLayer.h"
#include "Images/MapImageLayer.h"
#include "MapLayerEnumerator.h"

using namespace System::Collections::Generic;
using namespace System::Diagnostics;
using namespace System::IO;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Main;
using namespace System;
using namespace System::Drawing;
namespace TopoGraphicxGIS
{
	namespace Map
	{

		MapLayerCollection::MapLayerCollection(IMapFrame ^containerFrame, IProgressHandler ^progressHandler)
		{
			LayerCollection::MapFrame = containerFrame;
			ParentGroup = containerFrame;
			_progressHandler = progressHandler;
		}

		MapLayerCollection::MapLayerCollection(IMapFrame ^frame, IMapGroup ^group, IProgressHandler ^progressHandler)
		{
			LayerCollection::MapFrame = frame;
			ParentGroup = group;
			_progressHandler = progressHandler;
		}

		MapLayerCollection::MapLayerCollection(IMapFrame ^containerFrame)
		{
			LayerCollection::MapFrame = containerFrame;
			ParentGroup = containerFrame;
		}

		MapLayerCollection::MapLayerCollection()
		{

		}

		IMapFrame ^MapLayerCollection::MapFrame::get()
		{
			return dynamic_cast<IMapFrame^>(LayerCollection::MapFrame);
		}

		void MapLayerCollection::Add(IMapLayer ^layer)
		{
			LayerCollection::Add(layer);

		}

		void MapLayerCollection::AddRange(IEnumerable<IMapLayer^> ^collection)
		{
			for each (IMapLayer ^layer in collection)
			{
				LayerCollection::Add(layer);
			}
		}

		IMapFeatureLayer ^MapLayerCollection::Add(IFeatureSet ^featureSet)
		{
			if (featureSet == nullptr)
			{
				return nullptr;
			}
			if (featureSet->FeatureType == FeatureTypes::Point)
			{

				IMapPointLayer ^pl = gcnew MapPointLayer(featureSet);

				LayerCollection::Add(pl);
				return pl;
			}
			if (featureSet->FeatureType == FeatureTypes::Line)
			{
				IMapLineLayer ^ll = gcnew MapLineLayer(featureSet);
				LayerCollection::Add(ll);
				return ll;
			}
			if (featureSet->FeatureType == FeatureTypes::Polygon)
			{
				IMapPolygonLayer ^pl = gcnew MapPolygonLayer(featureSet);
				LayerCollection::Add(pl);
				return pl;
			}

			return nullptr;
			//throw new NotImplementedException("Right now only point types are supported.");
		}

		IMapRasterLayer ^MapLayerCollection::Add(IRaster ^raster)
		{
			raster->ProgressHandler = ProgressHandler;

			String ^imageFile = Path::ChangeExtension(raster->Filename, ".bmp");
			if (File::Exists(imageFile))
			{
				File::Delete(imageFile);
			}

			IRasterSymbolizer ^rs = gcnew RasterSymbolizer();
			rs->Raster = raster;
			rs->Scheme->ApplyScheme(ColorSchemes::FallLeaves, raster);
			Bitmap ^bmp = gcnew Bitmap(raster->NumColumns, raster->NumRows);
			bmp->Save(imageFile);
			raster->PaintColorSchemeToBitmap(rs, bmp, ProgressHandler);
			bmp->Save(imageFile);
			delete bmp;

			ImageData ^id = gcnew ImageData(imageFile);
			id->Bounds->AffineCoefficients = raster->Bounds.AffineCoefficients;
			id->WorldFile->Affine = raster->Bounds.AffineCoefficients;
			MapRasterLayer ^gr = gcnew MapRasterLayer(raster, id, this);
			gr->LegendText = Path::GetFileNameWithoutExtension(raster->Filename);
			return gr;
		}

		IMapImageLayer ^MapLayerCollection::Add(IImageData ^image)
		{
			if (image->Height == 0 || image->Width == 0)
			{
				return nullptr;
			}
			MapImageLayer ^il = gcnew MapImageLayer(image);
			LayerCollection::Add(il);
			return il;
		}

		void MapLayerCollection::CopyTo(array<IMapLayer^> ^inArray, int arrayIndex)
		{
			int index = arrayIndex;
			for each (IMapLayer ^layer in this)
			{
				if (layer != nullptr)
				{
					inArray[index] = layer;
					index++;
				}
			}
		}

		bool MapLayerCollection::Contains(IMapLayer ^item)
		{
			return Contains(dynamic_cast<ILayer^>(item));
		}

		int MapLayerCollection::IndexOf(IMapLayer ^item)
		{
			return IndexOf(dynamic_cast<ILayer^>(item));
		}

		void MapLayerCollection::Insert(int index, IMapLayer ^item)
		{
			LayerCollection::Insert(index, item);
		}

		void MapLayerCollection::InsertRange(int index, IEnumerable<IMapLayer^> ^collection)
		{
			int I = index;
			for each (IMapLayer ^gl in collection)
			{
				Insert(I, dynamic_cast<ILayer^>(gl));
				I++;
			}

		}

		bool MapLayerCollection::Remove(IMapLayer ^item)
		{
			return LayerCollection::Remove(item);
		}

		IMapLayer ^MapLayerCollection::default::get(int index)
		{
			return dynamic_cast<IMapLayer^>(LayerCollection::default[index]);
		}

		void MapLayerCollection::default::set(int index, IMapLayer ^value)
		{
			LayerCollection::default[index] = value;
		}

		IProgressHandler ^MapLayerCollection::ProgressHandler::get()
		{
			return _progressHandler;
		}

		void MapLayerCollection::ProgressHandler::set(IProgressHandler ^value)
		{
			_progressHandler = value;
		}

		IEnumerator<IMapLayer^> ^MapLayerCollection::GetEnumerator()
		{
			return gcnew GeoLayerEnumerator(LayerCollection::GetEnumerator());
		}

		void MapLayerCollection::OnBufferChanged(Object ^sender, ClipArgs ^e)
		{
			BufferChanged(sender, e);
		}
	}
}
