using namespace System;

#include "ShapefileLayerProvider.h"
#include "../ILayer.h"
#include "IFeatureLayer.h"

using namespace System::Collections::Generic;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Map;
using namespace TopoGraphicxGIS::PluginInterfaces;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		IFeatureLayer ^ShapefileLayerProvider::CreateNew(String ^filename, FeatureTypes ^featureType, bool inRam, ICollection<ILayer^> ^container, IProgressHandler ^progressHandler)
		{
			ShapefileDataProvider ^dp = gcnew ShapefileDataProvider();
			IFeatureSet ^fs = dp->CreateNew(filename, featureType, inRam, progressHandler);
			if (progressHandler == nullptr)
			{
				progressHandler = Components->LayerManager.DefaultLayerManager.ProgressHandler;
			}

			if (fs->FeatureType == FeatureTypes::Line)
			{
				return gcnew MapLineLayer(fs, container);
			}
			if (fs->FeatureType == FeatureTypes::Polygon)
			{
				return gcnew MapPolygonLayer(fs, container);
			}
			if (fs->FeatureType == FeatureTypes::Point || fs->FeatureType == FeatureTypes::MultiPoint)
			{
				return gcnew MapPointLayer(fs, container);
			}
			return nullptr;



		}

		ILayer ^ShapefileLayerProvider::OpenLayer(String ^filename, bool inRam, ICollection<ILayer^> ^container, IProgressHandler ^progressHandler)
		{
			ShapefileDataProvider ^dp = gcnew ShapefileDataProvider();
			IFeatureSet ^fs = dp->Open(filename);

			if (fs != nullptr)
			{
				if (fs->FeatureType == FeatureTypes::Line)
				{
					return gcnew MapLineLayer(fs, container);
				}
				if (fs->FeatureType == FeatureTypes::Polygon)
				{
					return gcnew MapPolygonLayer(fs, container);
				}
				if (fs->FeatureType == FeatureTypes::Point || fs->FeatureType == FeatureTypes::MultiPoint)
				{
					return gcnew MapPointLayer(fs, container);
				}
			}
			return nullptr;
		}

		String ^ShapefileLayerProvider::DialogReadFilter::get()
		{
			return "Shapefiles (*.shp)|*.shp";
		}

		String ^ShapefileLayerProvider::DialogWriteFilter::get()
		{
			return "Shapefiles (*.shp)|*.shp";
		}

		String ^ShapefileLayerProvider::Name::get()
		{
			return "TopoGraphicxGIS";
		}

		String ^ShapefileLayerProvider::Description::get()
		{
			return "This data provider gives a simple version of .shp reading for now.";
		}
	}
}
