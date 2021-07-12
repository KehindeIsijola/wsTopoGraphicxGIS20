using namespace System;

#include "DotNetImageProvider.h"
#include "IImageData.h"
#include "MWImageData.h"
#include "../IDataSet.h"

using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::PluginInterfaces;
namespace TopoGraphicxGIS
{
	namespace Data
	{

		DotNetImageProvider::DotNetImageProvider()
		{

		}

		IImageData ^DotNetImageProvider::Create(String ^filename, int width, int height, bool inRam, IProgressHandler ^progHandler)
		{
			MWImageData ^img = gcnew MWImageData();
			img->CreateNew(filename, width, height);
			return img;
		}

		IImageData ^DotNetImageProvider::Open(String ^filename)
		{
			MWImageData ^img = gcnew MWImageData();
			img->Open(filename);
			return img;
		}

		IDataSet ^DotNetImageProvider::IDataProvider_Open(String ^filename)
		{
			MWImageData ^img = gcnew MWImageData();
			img->Open(filename);
			return img;
		}

		String ^DotNetImageProvider::DialogReadFilter::get()
		{
			return "Images|*.bmp;*.emf;*.exf;*.gif;*.ico;*.jpg;*.mbp;*.png;*.tif;*.wmf" +
					 "|Bitmap | *.bmp";
		}

		String ^DotNetImageProvider::DialogWriteFilter::get()
		{
			return "Images|*.bmp;*.emf;*.exf;*.gif;*.ico;*.jpg;*.mbp;*.png;*.tif;*.wmf" +
				"|Bitmap | *.bmp";
		}

		String ^DotNetImageProvider::Name::get()
		{
			return "DotNet Image";
		}

		String ^DotNetImageProvider::Description::get()
		{
			return "A Dot Net Image object driven image handling system.";
		}

		IProgressHandler ^DotNetImageProvider::ProgressHandler::get()
		{
			return _prog;
		}

		void DotNetImageProvider::ProgressHandler::set(IProgressHandler ^value)
		{
			_prog = value;
		}
	}
}
