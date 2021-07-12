#include "BinaryLayerProvider.h"
#include "IRasterLayer.h"
#include "RasterLayer.h"
#include "../ILayer.h"

using namespace System;
using namespace System::ComponentModel;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::PluginInterfaces;
using namespace System::Collections::Generic;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		BinaryLayerProvider::BinaryLayerProvider()
		{

		}

		IRasterLayer ^BinaryLayerProvider::Create(String ^name, String ^driverCode, int xSize, int ySize, int numBands, Type ^dataType, array<String^> ^options)
		{
			IRaster ^raster = Raster::Create(name, driverCode, xSize, ySize, numBands, dataType, options);
			return gcnew RasterLayer(raster);
		}

		ILayer ^BinaryLayerProvider::OpenLayer(String ^filename, bool inRam, ICollection<ILayer^> ^container, IProgressHandler ^progressHandler)
		{

			IRaster ^raster = Raster::OpenFile(filename, inRam, progressHandler);
			return gcnew RasterLayer(raster, progressHandler, container);
		}

		String ^BinaryLayerProvider::DialogReadFilter::get()
		{
			return "Binary Files (*.bgd)|*.bgd";
		}

		String ^BinaryLayerProvider::DialogWriteFilter::get()
		{
			return "Binary Files (*.bgd)|*.bgd";
		}

		String ^BinaryLayerProvider::Name::get()
		{
			return "TopoGraphicxGIS";
		}

		String ^BinaryLayerProvider::Description::get()
		{
			return "This layer provider opens a new binary raster and returns an appropriate ILayer";
		}
	}
}
