#include "LayerSourceHelper.h"

using namespace System;

public ref class LayerSourceHelper
{
	ILayerSource^ LayerSourceHelper::Open(System::String^ filename, LayerType^ layerType)
	{
		switch (layerType)
		{
		case LayerType::Shapefile:
			FeatureSet^ fs = gcnew FeatureSet(filename);
			return fs;
		case LayerType::Image:
			MapWinGIS::Image^ img = BitmapSource.Open(filename, false);
			return img;
		case LayerType::VectorLayer:
			OgrLayer^ ogr = gcnew OgrLayer();
			VectorLayer^ vector = gcnew VectorLayer(ogr);
			return vector;
		default:
			throw gcnew ArgumentOutOfRangeException("layerType");
		}
	}

	bool LayerSourceHelper::Save(IDatasource^ ds, System::String^ filename)
	{
		IFeatureSet^ fs = (IFeatureSet^)ds;
		if (fs != nullptr)
		{
			return fs->SaveAsEx(filename, true);
		}

		IRasterSource^ raster =(IRasterSource^)ds;
		if (raster != nullptr)
		{
			return raster->Save(filename);
		}

		throw gcnew ApplicationException("Failed to save. Unsupported format.");
	}

	IDatasource^ LayerSourceHelper::Convert(Object^ source)
	{
		if (source == OgrDatasource)
		{
			return gcnew VectorDatasource((OgrDatasource)source);
		}
		return ConvertToLayer(source);
	}

	ILayerSource^ LayerSourceHelper::ConvertToLayer(Object^ source)
	{
		if (source == Shapefile)
		{
			return gcnew FeatureSet((Shapefile)source);
		}

		if (source == Image)
		{
			return BitmapSource::Wrap((Image)source);
		}

		if (source == OgrLayer)
		{
			return gcnew VectorLayer((OgrLayer)source);
		}

		if (source == Grid)
		{
			return gcnew GridSource((Grid)source);
		}

		if (source == WmsLayer)
		{
			return gcnew WmsSource((WmsLayer)source);
		}

		return nullptr;
	}

	IEnumerable<ILayerSource>^ LayerSourceHelper::GetLayers(/*this*/ IDatasource^ ds)
	{
		VectorDatasource^ vs = (VectorDatasource)ds;
		if (vs != nullptr)
		{
			foreach(var layer in vs)
			{
				yield return layer;
			}
		}
		else
		{
			yield return ds as ILayerSource;
		}
	}

	/// <summary>
	/// Gets the geometry type for vector datasource. GeometryType.None will be returned for raster datasource.
	/// </summary>
	GeometryType LayerSourceHelper::GetGeometryType(ILayerSource^ source)
	{
		if (!source->IsVector)
		{
			return GeometryType::None;
		}

		IVectorLayer^ vector = (IVectorLayer)source;
		if (vector != null)
		{
			return vector->GeometryType;
		}

		IFeatureSet^ fs = (IFeatureSet)source;
		if (fs != null)
		{
			return fs->GeometryType;
		}

		return GeometryType::None;
	}
}
