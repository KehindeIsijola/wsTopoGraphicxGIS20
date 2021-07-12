using namespace System;

#include "ImageData.h"
#include "WorldFile.h"
#include "../Rasters/RasterBounds.h"

using namespace System::Drawing;
using namespace TopoGraphicxGIS::Components;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Data
	{

		ImageData::ImageData()
		{
			TypeName = "Image";
			_bounds = gcnew RasterBounds(0, 0, gcnew array<double> {0, 1, 0, 0, 0, -1});
			_worldFile = gcnew WorldFile();
		}

		ImageData::ImageData(String ^filename)
		{
			Open(filename);
		}

		void ImageData::CopyValues(IImageData ^source)
		{
			if (InternalDataSet != nullptr)
			{
				InternalDataSet->CopyValues(source);
			}
		}

		void ImageData::CreateNew(String ^filename, int width, int height)
		{
			if (InternalDataSet != nullptr)
			{
				delete InternalDataSet;
			}
			InternalDataSet = DataManager::DefaultDataManager::CreateImage(filename, height, width);
		}

		ImageData::~ImageData()
		{
			if (InternalDataSet != nullptr)
			{
				delete InternalDataSet;
			}
		}

		Bitmap ^ImageData::GetBitmap()
		{
			if (InternalDataSet != nullptr)
			{
				return InternalDataSet->GetBitmap();
			}
			return nullptr;
		}

		Bitmap ^ImageData::GetBitmap(IEnvelope ^envelope, Rectangle window)
		{
			if (InternalDataSet != nullptr)
			{
				return InternalDataSet->GetBitmap(envelope, window);
			}
			return nullptr;
		}

		void ImageData::Open()
		{
			String ^filename = Filename; // in case we have an internal image, record this now.
			if (InternalDataSet != nullptr)
			{
				delete InternalDataSet;
			}
			InternalDataSet = DataManager::DefaultDataManager::OpenImage(filename);
		}

		void ImageData::Open(String ^filename)
		{
			Filename = filename;
			Open();
		}

		void ImageData::ReadBytes()
		{
			if (InternalDataSet != nullptr)
			{
				InternalDataSet->ReadBytes();
			}
		}

		void ImageData::Save()
		{
			if (InternalDataSet != nullptr)
			{
				InternalDataSet->Save();
			}
		}

		void ImageData::SaveAs(String ^filename)
		{
			DataManager::DefaultDataManager::CreateImage(filename, Height, Width);
		}

		void ImageData::WriteBytes()
		{
			if (InternalDataSet != nullptr)
			{
				InternalDataSet->WriteBytes();
			}
		}

		int ImageData::BytesPerPixel::get()
		{
			if (InternalDataSet != nullptr)
			{
				return InternalDataSet->BytesPerPixel;
			}
			return _bytesPerPixel;
		}

		void ImageData::BytesPerPixel::set(int value)
		{
			if (InternalDataSet != nullptr)
			{
				InternalDataSet->BytesPerPixel = value;
			}
			_bytesPerPixel = value;
		}

		RasterBounds ^ImageData::Bounds::get()
		{
			if (InternalDataSet != nullptr)
			{
				return InternalDataSet->Bounds;
			}
			return _bounds;
		}

		void ImageData::Bounds::set(RasterBounds ^value)
		{
			if (InternalDataSet != nullptr)
			{
				InternalDataSet->Bounds = value;
				return;
			}
			_bounds = value;
			_worldFile->Affine = _bounds->AffineCoefficients;

		}

		String ^ImageData::Filename::get()
		{
			if (InternalDataSet != nullptr)
			{
				return InternalDataSet->Filename;
			}
			return _filename;
		}

		void ImageData::Filename::set(String ^value)
		{
			if (InternalDataSet != nullptr)
			{
				InternalDataSet->Filename = value;
				return;
			}
			_filename = value;
		}

		Color ImageData::GetColor(int row, int column)
		{
			if (InternalDataSet != nullptr)
			{
				return InternalDataSet->GetColor(row, column);
			}
			int bpp = BytesPerPixel;
			int strd = Stride;
			int b = Values[row * strd + column * bpp];
			int g = Values[row * strd + column * bpp + 1];
			int r = Values[row * strd + column * bpp + 2];
			int a = 255;
			if (BytesPerPixel == 4)
			{
				a = Values[row * strd + column * bpp + 3];
			}
			return Color::FromArgb(a, r, g, b);
		}

		void ImageData::SetColor(int row, int column, Color col)
		{
			if (InternalDataSet != nullptr)
			{
				InternalDataSet->SetColor(row, column, col);
				return;
			}
			int bpp = BytesPerPixel;
			int strd = Stride;
			Values[row * strd + column * bpp] = col.B;
			Values[row * strd + column * bpp + 1] = col.G;
			Values[row * strd + column * bpp + 2] = col.R;
			if (BytesPerPixel == 4)
			{
				Values[row * strd + column * bpp + 3] = col.A;
			}
		}

		int ImageData::Height::get()
		{
			if (InternalDataSet != nullptr)
			{
				return InternalDataSet->Height;
			}
			return _height;
		}

		void ImageData::Height::set(int value)
		{
			if (InternalDataSet != nullptr)
			{
				InternalDataSet->Height = value;
				return;
			}
			_height = value;
		}

		int ImageData::NumBands::get()
		{
			if (InternalDataSet != nullptr)
			{
				return InternalDataSet->NumBands;
			}
			return _numBands;
		}

		void ImageData::NumBands::set(int value)
		{
			if (InternalDataSet != nullptr)
			{
				InternalDataSet->NumBands = value;
				return;
			}
			_numBands = value;
		}

		int ImageData::Stride::get()
		{
			if (InternalDataSet != nullptr)
			{
				return InternalDataSet->Stride;
			}
			return _stride;
		}

		void ImageData::Stride::set(int value)
		{
			if (InternalDataSet != nullptr)
			{
				InternalDataSet->Stride = value;
				return;
			}
			_stride = value;
		}

		array<Byte> ^ImageData::Values::get()
		{
			if (InternalDataSet != nullptr)
			{
				return InternalDataSet->Values;
			}
			return _values;
		}

		void ImageData::Values::set(array<Byte> ^value)
		{
			if (InternalDataSet != nullptr)
			{
				InternalDataSet->Values = value;
				return;
			}
			_values = value;

		}

		int ImageData::Width::get()
		{
			if (InternalDataSet != nullptr)
			{
				return InternalDataSet->Width;
			}
			return _width;
		}

		void ImageData::Width::set(int value)
		{
			if (InternalDataSet != nullptr)
			{
				InternalDataSet->Width = value;
				return;
			}
			_width = value;
		}

		TopoGraphicxGIS::Data::WorldFile ^ImageData::WorldFile::get()
		{
			if (InternalDataSet != nullptr)
			{
				return InternalDataSet->WorldFile;
			}
			return _worldFile;
		}

		void ImageData::WorldFile::set(TopoGraphicxGIS::Data::WorldFile ^value)
		{
			if (InternalDataSet != nullptr)
			{
				InternalDataSet->WorldFile = value;
				return;
			}
			_worldFile = value;
		}

		IImageData ^ImageData::InternalDataSet::get()
		{
			return dynamic_cast<IImageData^>(DataSet::InternalDataSet);
		}

		void ImageData::InternalDataSet::set(IImageData ^value)
		{
			DataSet::InternalDataSet = value;
		}
	}
}
