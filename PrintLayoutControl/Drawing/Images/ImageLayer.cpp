#include "ImageLayer.h"
#include "IImageSymbolizer.h"
#include "../ILayer.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Components;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		ImageLayer::ImageLayer(String ^filename)
		{
			DataSet = DataManager::DefaultDataManager::OpenImage(filename);
			Configure();
		}

		ImageLayer::ImageLayer(String ^filename, IProgressHandler ^progressHandler, ICollection<ILayer^> ^container) : Layer(container)
		{
			DataSet = DataManager::DefaultDataManager::OpenImage(filename, progressHandler);
			Configure();
		}

		ImageLayer::ImageLayer(String ^filename, IProgressHandler ^progressHandler)
		{
			DataSet = DataManager::DefaultDataManager::OpenImage(filename, progressHandler);
			Configure();
		}

		ImageLayer::ImageLayer(IImageData ^baseImage)
		{
			DataSet = baseImage;
			Configure();
		}

		ImageLayer::ImageLayer(IImageData ^baseImage, ICollection<ILayer^> ^container) : Layer(container)
		{
			DataSet = baseImage;
			Configure();
		}

		void ImageLayer::Configure()
		{
			Layer::IsVisible = true;
			Envelope = DataSet->Bounds.Envelope;
			Layer::LegendText = System::IO::Path::GetFileName(DataSet->Filename);
		}

		IImageData ^ImageLayer::DataSet::get()
		{
			return dynamic_cast<IImageData^>(Layer::DataSet);
		}

		void ImageLayer::DataSet::set(IImageData ^value)
		{
			Layer::DataSet = value;
		}

		IEnvelope ^ImageLayer::Envelope::get()
		{
			if (DataSet == nullptr)
			{
				return nullptr;
			}
			return DataSet->Bounds.Envelope;
		}

		void ImageLayer::Envelope::set(IEnvelope ^value)
		{
			if (DataSet == nullptr)
			{
				return;
			}
			DataSet->Bounds->Envelope = value;
		}

		IImageSymbolizer ^ImageLayer::Symbolizer::get()
		{
			return _symbolizer;
		}

		void ImageLayer::Symbolizer::set(IImageSymbolizer ^value)
		{
			_symbolizer = value;
		}

		IImageData ^ImageLayer::Image::get()
		{
			return DataSet;
		}

		void ImageLayer::Image::set(IImageData ^value)
		{
			DataSet = value;
		}
	}
}
