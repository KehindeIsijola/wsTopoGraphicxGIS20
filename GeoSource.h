#pragma once
#include "TopoGraphicxGIS.h"
#include "InterfaceClass.h"
#include "TopoGraphicxGISView.h"

using namespace System;
using namespace MapWinGIS;

public ref class GeoSource
{
//private:
	//static readonly FileManager _manager;

	GeoSource()
	{
		//_manager = new FileManager();
	}

public:
	static IDatasource^ OpenFromIdentity(MapWinGIS::LayerIdentity identity);
	
	static IDatasource^ Open(System::String^ filename, OpenStrategy openStrategy = OpenStrategy::AutoDetect);


	static IFeatureSet OpenShapefile(System::String^ filename);

	static IImageSource OpenRaster(System::String^ filename, OpenStrategy strategy);

	static bool ClearGdalOverviews(System::String^ filename);

	static bool BuildGdalOverviews(System::String^ filename);

	static bool RemoveProxyForGrid(System::String^ filename);

	static VectorLayer OpenFromDatabase(System::String^ connectionString, System::String^ layerNameOrQuery);

	static VectorLayer OpenVectorLayer(System::String^ filename, GeometryType preferedGeometryType = GeometryType::None, bool forUpdate = false);

	static IVectorDatasource OpenVectorDatasource(System::String^ filename);

	static bool get_IsSupported(System::String^ filename);

	static bool get_IsRgbImage(System::String^ filename);

	static bool get_IsGrid(System::String^ filename);

	static bool get_IsVectorLayer(System::String^ filename);

	static OpenStrategy GetOpenStrategy(System::String^ filename);

	static bool get_CanOpenAs(System::String^ filename, OpenStrategy strategy);

	static bool get_IsSupportedBy(System::String^ filename, SupportType supportType);

	property System::String^ LastError;

	property OpenStrategy LastOpenStrategy;

	property System::String^ LastOpenFilename;
//	{
//		virtual System::String^ get()// { return _manager.LastOpenFilename; }
//	}

	property bool LastOpenIsSuccess;

	static bool get_HasGdalOverviews(System::String^ filename)
	{
		return _manager.HasGdalOverviews[filename];
	}

	static bool get_HasValidProxyForGrid(string filename)
	{
		return _manager.HasValidProxyForGrid[filename];
	}

	property System::String^ FileFilter;

	property System::String^ RasterFilter;

	property System::String^ VectorFilter;

	property System::String^ SupportedGdalFormats;

//private:
	static IEnumerable<string> GetExtensionList(string filename);

	/// <summary>
	/// Removes the specified shapefile, including all linked files like .dbf, .prj
	/// </summary>
	public:
		static bool Remove(System::String^ filename);

//	private:
		static IDatasource^ TryOpenAsDatabaseLayer(System::String^ filename);
};
