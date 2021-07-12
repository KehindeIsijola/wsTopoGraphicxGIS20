using namespace System;

#include "ShapefileDataProvider.h"
#include "Internal/Shapefiles/ShapefileHeader.h"
#include "ShapeType.h"
#include "IFeatureSet.h"
#include "Internal/Shapefiles/Shapefile.h"
#include "../IDataSet.h"
#include "Internal/Shapefiles/PointShapefile.h"
#include "Internal/Shapefiles/LineShapefile.h"
#include "Internal/Shapefiles/PolygonShapefile.h"
#include "Internal/Shapefiles/MultiPointShapefile.h"

using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::PluginInterfaces;
namespace TopoGraphicxGIS
{
	namespace Data
	{

		ShapefileDataProvider::ShapefileDataProvider()
		{

		}

		FeatureTypes ^ShapefileDataProvider::GetFeatureType(String ^filename)
		{
			ShapefileHeader ^sh = gcnew ShapefileHeader(filename);
			if (sh->ShapeType == ShapeTypes::Polygon || sh->ShapeType == ShapeTypes::PolygonM || sh->ShapeType == ShapeTypes::PolygonZ)
			{
				return FeatureTypes::Polygon;
			}
			if (sh->ShapeType == ShapeTypes::PolyLine || sh->ShapeType == ShapeTypes::PolyLineM || sh->ShapeType == ShapeTypes::PolyLineZ)
			{
				return FeatureTypes::Line;
			}
			if (sh->ShapeType == ShapeTypes::Point || sh->ShapeType == ShapeTypes::PointM || sh->ShapeType == ShapeTypes::PointZ)
			{
				return FeatureTypes::Point;
			}
			if (sh->ShapeType == ShapeTypes::MultiPoint || sh->ShapeType == ShapeTypes::MultiPointM || sh->ShapeType == ShapeTypes::MultiPointZ)
			{
				return FeatureTypes::MultiPoint;
			}
			return FeatureTypes::Unspecified;
		}

		IFeatureSet ^ShapefileDataProvider::Open(String ^filename)
		{
			return Shapefile::OpenFile(filename);
		}

		IDataSet ^ShapefileDataProvider::IDataProvider_Open(String ^filename)
		{
			return Open(filename);
		}

		IFeatureSet ^ShapefileDataProvider::CreateNew(String ^filename, FeatureTypes ^featureType, bool inRam, IProgressHandler ^progressHandler)
		{
			if (featureType == FeatureTypes::Point)
			{
				PointShapefile ^ps = gcnew PointShapefile();
				ps->Filename = filename;
				return ps;
			}
			else if (featureType == FeatureTypes::Line)
			{
				LineShapefile ^ls = gcnew LineShapefile();
				ls->Filename = filename;
				return ls;
			}
			else if (featureType == FeatureTypes::Polygon)
			{
				PolygonShapefile ^ps = gcnew PolygonShapefile();
				ps->Filename = filename;
				return ps;
			}
			else if (featureType == FeatureTypes::MultiPoint)
			{
				MultiPointShapefile ^mps = gcnew MultiPointShapefile();
				mps->Filename = filename;
				return mps;
			}

			return nullptr;


		}

		String ^ShapefileDataProvider::DialogReadFilter::get()
		{
			return "Shapefiles (*.shp)|*.shp";
		}

		String ^ShapefileDataProvider::DialogWriteFilter::get()
		{
			return "Shapefiles (*.shp)|*.shp";
		}

		String ^ShapefileDataProvider::Name::get()
		{
			return "TopoGraphicxGIS";
		}

		String ^ShapefileDataProvider::Description::get()
		{
			return "This data provider gives a simple version of .shp reading for now.";
		}

		IProgressHandler ^ShapefileDataProvider::ProgressHandler::get()
		{
			return _progressHandler;
		}

		void ShapefileDataProvider::ProgressHandler::set(IProgressHandler ^value)
		{
			_progressHandler = value;
		}
	}
}
