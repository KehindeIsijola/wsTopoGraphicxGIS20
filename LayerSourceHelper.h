#pragma once
#include "InterfaceClass.h"

public ref class LayerSourceHelper
{
public:
	static ILayerSource^ Open(System::String^ filename, LayerType^ layerType);

	static bool Save(IDatasource^ ds, System::SByte^tring^ filename);
	static IDatasource^ Convert(Object^ source);

	static ILayerSource^ ConvertToLayer(Object^ source);

	static IEnumerable<ILayerSource>^ GetLayers(/*this */IDatasource^ ds);

	/// <summary>
	/// Gets the geometry type for vector datasource. GeometryType.None will be returned for raster datasource.
	/// </summary>
	static GeometryType GetGeometryType(ILayerSource^ source);
};
