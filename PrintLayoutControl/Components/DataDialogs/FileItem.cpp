#include "FileItem.h"
#include "../Managers/DataManager.h"
#include "../Managers/IDataManager.h"
#include "../Managers/DataFormats.h"
#include "ItemTypes.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace System::IO;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		FileItem::FileItem()
		{

		}

		FileItem::FileItem(String ^path) : DirectoryItem(path)
		{
			IDataManager ^defDM = DataManager::DefaultDataManager;
			DataFormats df = defDM->GetFileFormat(path);
			if (df == DataFormats::Vector)
			{
				FeatureTypes ^ft = defDM->GetFeatureType(path);
				switch (ft)
				{
					case FeatureTypes::Polygon:
						ItemType = ItemTypes::Polygon;
						break;
					case FeatureTypes::Line:
						ItemType = ItemTypes::Line;
						break;
					case FeatureTypes::Point:
						ItemType = ItemTypes::Point;
						break;
					case FeatureTypes::MultiPoint:
						ItemType = ItemTypes::Point;
						break;
					default:
						ItemType = ItemTypes::Custom;
						break;
				}
			}
			if (df == DataFormats::Raster)
			{
				ItemType = ItemTypes::Raster;
			}
			if (df == DataFormats::Image)
			{
				ItemType = ItemTypes::Image;
			}
			if (df == DataFormats::Custom)
			{
				ItemType = ItemTypes::Custom;
			}
		}

		FileInfo ^FileItem::Info::get()
		{
			return _info;
		}

		void FileItem::Info::set(FileInfo ^value)
		{
			_info = value;
		}
	}
}
