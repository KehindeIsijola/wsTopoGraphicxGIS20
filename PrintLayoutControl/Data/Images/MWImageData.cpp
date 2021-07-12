#include "MWImageData.h"
#include "../Rasters/RasterBounds.h"
#include "WorldFile.h"
#include "IImageData.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Drawing::Imaging;
using namespace System::Runtime::InteropServices;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Data
	{

		MWImageData::MWImageData()
		{

		}

		MWImageData::MWImageData(String ^filename)
		{
			Filename = filename;
			Open(filename);
		}

		MWImageData::MWImageData(Bitmap ^rawImage, IEnvelope ^bounds)
		{
			_myImage = rawImage;
			Bounds = gcnew RasterBounds(_myImage->Height, _myImage->Width, bounds);
			MemorySetup();
		}

		MWImageData::MWImageData(int width, int height)
		{
			WorldFile = gcnew WorldFile();
			array<double> ^aff = gcnew array<double> {1.0, 0, 0, -1.0, 0, height};
			Bounds = gcnew RasterBounds(height, width, aff);
			_myImage = gcnew Bitmap(width, height);
			MemorySetup();
		}

		void MWImageData::MemorySetup()
		{
			System::IO::MemoryStream ^ms = gcnew System::IO::MemoryStream();
			_myImage->Save(ms, ImageFormat::Bmp);
			ms->Position = 0;
			NumBands = 4;
			BytesPerPixel = 4;
			Rectangle bnds = Rectangle(0, 0, _myImage->Width, _myImage->Height);
			BitmapData ^bData = _myImage->LockBits(bnds, ImageLockMode::ReadWrite, PixelFormat::Format32bppArgb);
			Stride = bData->Stride;
			ImageData::Values = gcnew array<Byte>(bData->Height * bData->Stride);
			Marshal::Copy(bData->Scan0, ImageData::Values, 0, bData->Height * bData->Stride);
			_myImage->UnlockBits(bData);
		}

		void MWImageData::Close()
		{
			// This doesn't need to do anything
		}

		void MWImageData::CopyValues(IImageData ^source)
		{
			Values = safe_cast<array<Byte>^>(source->Values->Clone());
			NumBands = source->NumBands;
			BytesPerPixel = source->BytesPerPixel;
		}

		void MWImageData::CreateNew(String ^filename, int width, int height)
		{
			Filename = filename;
			WorldFile = gcnew WorldFile();
			array<double> ^aff = gcnew array<double> {1.0, 0, 0, -1.0, 0, height};
			Bounds = gcnew RasterBounds(height, width, aff);
			WorldFile->Filename = WorldFile->GenerateFilename(filename);
			_myImage = gcnew Bitmap(width, height);
			String ^ext = System::IO::Path::GetExtension(filename);
//C# TO C++ CONVERTER NOTE: The following 'switch' operated on a string variable and was converted to C++ 'if-else' logic:
//			switch (ext)
//ORIGINAL LINE: case ".bmp":
			if (ext == ".bmp")
			{
					_myImage->Save(filename, ImageFormat::Bmp);
			}
//ORIGINAL LINE: case ".emf":
			else if (ext == ".emf")
			{
					_myImage->Save(filename, ImageFormat::Emf);
			}
//ORIGINAL LINE: case ".exf":
			else if (ext == ".exf")
			{
					_myImage->Save(filename, ImageFormat::Exif);
			}
//ORIGINAL LINE: case ".gif":
			else if (ext == ".gif")
			{
					_myImage->Save(filename, ImageFormat::Gif);
			}
//ORIGINAL LINE: case ".ico":
			else if (ext == ".ico")
			{
					_myImage->Save(filename, ImageFormat::Icon);
			}
//ORIGINAL LINE: case ".jpg":
			else if (ext == ".jpg")
			{
					_myImage->Save(filename, ImageFormat::Jpeg);
			}
//ORIGINAL LINE: case ".mbp":
			else if (ext == ".mbp")
			{
					_myImage->Save(filename, ImageFormat::MemoryBmp);
			}
//ORIGINAL LINE: case ".png":
			else if (ext == ".png")
			{
					_myImage->Save(filename, ImageFormat::Png);
			}
//ORIGINAL LINE: case ".tif":
			else if (ext == ".tif")
			{
					_myImage->Save(filename, ImageFormat::Tiff);
			}
//ORIGINAL LINE: case ".wmf":
			else if (ext == ".wmf")
			{
					_myImage->Save(filename, ImageFormat::Wmf);
			}
			NumBands = 4;
			BytesPerPixel = 4;
			ReadBytes();
		}

		MWImageData::~MWImageData()
		{
			delete _myImage;
		}

		Bitmap ^MWImageData::GetBitmap()
		{
			return _myImage;
		}

		Bitmap ^MWImageData::GetBitmap(IEnvelope ^envelope, Rectangle window)
		{
			if (window.Width == 0 || window.Height == 0)
			{
				return nullptr;
			}
			Bitmap ^result = gcnew Bitmap(window.Width, window.Height);
			//if (_bounds.Envelope.Intersects(envelope) == false) return result;
			Graphics ^g = Graphics::FromImage(result);

			double imageToWorldW = WorldFile->Affine[1];
			double imageToWorldH = WorldFile->Affine[5];

			float cw = safe_cast<float>(imageToWorldW * (window.Width / envelope->Width)); // cell width
			float ch = -safe_cast<float>(imageToWorldH * (window.Height / envelope->Height)); // cell height
			//float sx = cw * (float)(_worldFile.Affine[2] / _worldFile.Affine[1]);
			//float sy = ch * (float)(_worldFile.Affine[4] / _worldFile.Affine[5]);
			constexpr float sx = 0;
			constexpr float sy = 0;
			float l = safe_cast<float>(WorldFile->Affine[0]);
			float t = safe_cast<float>(WorldFile->Affine[3]);
			float dx = safe_cast<float>((l - envelope->Minimum.X) * (window.Width / envelope->Width));
			float dy = safe_cast<float>((envelope->Maximum.Y - t) * (window.Height / envelope->Height));
			g->Transform = gcnew Matrix(cw, sx, sy, ch, dx, dy);
			g->PixelOffsetMode = PixelOffsetMode::Half;
			if (cw > 1 || ch > 1)
			{
				g->InterpolationMode = InterpolationMode::NearestNeighbor;
			}
			g->DrawImage(_myImage, PointF(0, 0));
			delete g;
			return result;

		}

		void MWImageData::Open()
		{
			if (_myImage != nullptr)
			{
				delete _myImage;
			}
			Image ^temp;
			try
			{
				temp = Image::FromFile(Filename);
			}
			catch (Exception ^ex)
			{
				System::Windows::Forms::MessageBox::Show("The Dot Net Image object threw the following exception: " + ex->Message);
				return;
			}
			_myImage = gcnew Bitmap(temp->Width, temp->Height, PixelFormat::Format32bppArgb);
			Graphics ^g = Graphics::FromImage(_myImage);
			g->DrawImage(temp, Rectangle(0, 0, temp->Width, temp->Height));
			delete g;
			delete temp;
			WorldFile = gcnew WorldFile(Filename);
			if (WorldFile->Affine == nullptr)
			{
				WorldFile->Affine = gcnew array<double> {.5, 1.0, 0, _myImage->Height - .5, 0, -1.0};
			}

			Bounds = gcnew RasterBounds(_myImage->Height, _myImage->Width, WorldFile->Affine);
			NumBands = 4;
			BytesPerPixel = 4;
			ReadBytes();
		}

		void MWImageData::Save()
		{
			_myImage->Save(Filename);
			WorldFile->Save();

		}

		void MWImageData::SaveAs(String ^filename)
		{
			Filename = filename;
			if (WorldFile != nullptr)
			{
				WorldFile->Filename = WorldFile->GenerateFilename(filename);
			}
			Save();
		}

		int MWImageData::Height::get()
		{
			if (_myImage != nullptr)
			{
				return _myImage->Height;
			}
			return 0;
		}

		int MWImageData::Width::get()
		{
			if (_myImage != nullptr)
			{
				return _myImage->Width;
			}
			return 0;
		}

		void MWImageData::ReadBytes()
		{
			Rectangle bnds = Rectangle(0, 0, Width, Height);
			BitmapData ^bData = nullptr;
			if (NumBands == 4)
			{
				bData = _myImage->LockBits(bnds, ImageLockMode::ReadWrite, PixelFormat::Format32bppArgb);

			}
			if (NumBands == 3)
			{
				bData = _myImage->LockBits(bnds, ImageLockMode::ReadWrite, PixelFormat::Format24bppRgb);
			}
			if (NumBands == 1)
			{
				bData = _myImage->LockBits(bnds, ImageLockMode::ReadWrite, PixelFormat::Format16bppGrayScale);
			}
			if (bData == nullptr)
			{
				throw gcnew ApplicationException("The specified number of bands is not supported.");
			}
			Stride = bData->Stride;

			Values = gcnew array<Byte>(bData->Height * bData->Stride);
			Marshal::Copy(bData->Scan0, Values, 0, bData->Height * bData->Stride);
			_myImage->UnlockBits(bData);
		}

		void MWImageData::WriteBytes()
		{
			Rectangle bnds = Rectangle(0, 0, Width, Height);
			BitmapData ^bData = nullptr;
			if (NumBands == 4)
			{
				bData = _myImage->LockBits(bnds, ImageLockMode::ReadWrite, PixelFormat::Format32bppArgb);
			}
			if (NumBands == 3)
			{
				bData = _myImage->LockBits(bnds, ImageLockMode::ReadWrite, PixelFormat::Format24bppRgb);
			}
			if (NumBands == 1)
			{
				bData = _myImage->LockBits(bnds, ImageLockMode::ReadWrite, PixelFormat::Format16bppGrayScale);
			}
			if (bData == nullptr)
			{
				throw gcnew ApplicationException("The specified number of bands is not supported.");
			}
			Marshal::Copy(Values, 0, bData->Scan0, Values->Length);
			_myImage->UnlockBits(bData);
		}
	}
}
