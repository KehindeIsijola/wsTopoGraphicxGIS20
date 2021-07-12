#include "TopoGraphicxGIS.h"
#include "InterfaceClass.h"
#include "GeoSource.h"
#include "FeatureSet.h"

using namespace MapWinGIS;

ref class GeoSource
{
	FileManager _manager;

	GeoSource::GeoSource()
	{
		//_manager = new FileManager();
	}

	IDatasource^ GeoSource::OpenFromIdentity(LayerIdentity^ identity)
	{
		switch (identity->IdentityType)
		{
		case LayerIdentityType::File:
			return Open(identity->Filename);
		case LayerIdentityType::OgrDatasource:
			return OpenFromDatabase(identity->Connection, identity->Query);
		default:
			throw gcnew ArgumentOutOfRangeException();
		}
	}

	IDatasource^ GeoSource::Open(System::String^ filename, OpenStrategy openStrategy)
	{
		IDatasource^ result = TryOpenAsDatabaseLayer(filename);
		if (result != nullptr)
		{
			return result;
		}

		IDatasource^ source = _manager.Open(filename, (tkFileOpenStrategy)openStrategy);
		return LayerSourceHelper::Convert(source);
	}

	IFeatureSet^ GeoSource::OpenShapefile(System::String^ filename)
	{
		IFeatureSet^ sf = _manager.OpenShapefile(filename);
		if (sf != nullptr)
		{
			return gcnew FeatureSet^(sf);
		}
		return nullptr;
	}

	static IImageSource^ Geosource::OpenRaster(System::SByte^tring^ filename, OpenStrategy strategy)
	{
		IImagePtr img = _manager.OpenRaster(filename, (tkFileOpenStrategy)strategy);
		if (img != nullptr)
		{
			return BitmapSource.Wrap(img);
		}
		return null;
	}

	bool GeoSource::ClearGdalOverviews(String^ filename)
	{
		return _manager.ClearGdalOverviews(filename);
	}

	bool GeoSource::BuildGdalOverviews(String^ filename)
	{
		return _manager.BuildGdalOverviews(filename);
	}

	bool GeoSource::RemoveProxyForGrid(string filename)
	{
		return _manager.RemoveProxyForGrid(filename);
	}

	VectorLayer OpenFromDatabase(string connectionString, string layerNameOrQuery)
	{
		var layer = _manager.OpenFromDatabase(connectionString, layerNameOrQuery);
		return layer != null ? new VectorLayer(layer) : null;
	}

	VectorLayer OpenVectorLayer(string filename, GeometryType preferedGeometryType = GeometryType.None, bool forUpdate = false)
	{
		var shpType = GeometryHelper.GeometryType2ShpType(preferedGeometryType);
		var layer = _manager.OpenVectorLayer(filename, shpType, forUpdate);
		return layer != null ? new VectorLayer(layer) : null;
	}

	IVectorDatasource OpenVectorDatasource(string filename)
	{
		var ds = _manager.OpenVectorDatasource(filename);
		return ds != null ? new VectorDatasource(ds) : null;
	}

	bool get_IsSupported(string filename)
	{
		return _manager.IsSupported[filename];
	}

	bool get_IsRgbImage(string filename)
	{
		return _manager.IsRgbImage[filename];
	}

	bool get_IsGrid(string filename)
	{
		return _manager.IsGrid[filename];
	}

	bool get_IsVectorLayer(string filename)
	{
		return _manager.IsVectorLayer[filename];
	}

	OpenStrategy GetOpenStrategy(string filename)
	{
		return (OpenStrategy)_manager.OpenStrategy[filename];
	}

	bool get_CanOpenAs(string filename, OpenStrategy strategy)
	{
		return _manager.CanOpenAs[filename, (tkFileOpenStrategy)strategy];
	}

	bool get_IsSupportedBy(string filename, SupportType supportType)
	{
		return _manager.IsSupportedBy[filename, (tkSupportType)supportType];
	}

	public static string LastError
	{
 		virtual System::String^ get() { return _manager.ErrorMsg[_manager.LastErrorCode]; }
		}

	public static OpenStrategy LastOpenStrategy
	{
			virtual OpenStrategy  get() { return (OpenStrategy)_manager.LastOpenStrategy; }
	}

	public static string LastOpenFilename
	{
			virtual System::String^ get() { return _manager.LastOpenFilename; }
	}

	public static bool LastOpenIsSuccess
	{
		virtual bool get() { return _manager.LastOpenIsSuccess; }
	}

	public static bool get_HasGdalOverviews(string filename)
	{
		return _manager.HasGdalOverviews[filename];
	}

	bool get_HasValidProxyForGrid(string filename)
	{
		return _manager.HasValidProxyForGrid[filename];
	}

	String FileFilter
	{
		virtual System::String^ get() { return _manager.CdlgFilter; }
	}

	public static string RasterFilter
	{
		virtual System::String^ get() { return _manager.CdlgRasterFilter; }
	}

	public static string VectorFilter
	{
			virtual System::String^ get() { return _manager.CdlgVectorFilter; }
	}

	public static string SupportedGdalFormats
	{
			virtual System::String^ get() { return _manager.SupportedGdalFormats; }
	}

	IEnumerable<string> GetExtensionList(System::String^ filename)
	{
		if (filename->ToLower().EndsWith(".shp"))
		{
			var arr = new[] { ".shp", ".shx", ".dbf", ".prj", ".lbl", ".chart", ".mwd", ".mwx", ".shp.mwsymb", ".mwsr" };
			return arr.ToList();
		}

		// TODO: add specific provisions for multifile formats apart from ESRI shapefile

		List<System::String>^ list = gcnew List<string>() { ".prj", ".xml", ".wld" };

		System::String^ ext = System::IO::Path::GetExtension(filename);

		if (!System::String::IsNullOrWhiteSpace(ext))
		{
			list->Add(ext);
			list->Add(ext + ".ovr");
			list->Add(ext + ".aux.xml");

			if (ext->Length > 0)
			{
				// for projection format like: tif => tfw
				ext = ext->Substring(0, 1) + ext->Substring(ext.Length - 1, 1) + "w";
				list->Add(ext);
			}

			return list;
		}

		return new List<string>();
	}

	/// <summary>
	/// Removes the specified shapefile, including all linked files like .dbf, .prj
	/// </summary>
	bool Remove(System::String^ filename)
	{
		if (System::String->IsNullOrWhiteSpace(filename))
		{
			return false;
		}

		if (!File.Exists(filename))
		{
			return true;
		}

		var list = GetExtensionList(filename).ToList();
		if (!list.Any())
		{
			Logger.Current.Warn("Failed to read file extension: " + filename);
			return false;
		}

		filename = PathHelper.GetFullPathWithoutExtension(filename);

		bool result = true;
		foreach(var path in list.Select(ext = > filename + ext))
		{
			try
			{
				File.Delete(path);
			}
			catch (Exception ex)
			{
				Logger.Current.Info("Failed to remove file: {0}", ex, path);
				result = false;
			}
		}

		return result;
	}

	private static IDatasource TryOpenAsDatabaseLayer(string filename)
	{
		// the expected format is: "OgrConnection|<connection>|<query_or_layer_name>"
		if (filename == null || !filename.ToLower().StartsWith("ogrconnection"))
		{
			return null;
		}

		var parts = filename.Split('|');
		if (parts.Length == 3)
		{
			var source = _manager.OpenFromDatabase(parts[1], parts[2]);
			return LayerSourceHelper.Convert(source);
		}

		return null;
	}
}
