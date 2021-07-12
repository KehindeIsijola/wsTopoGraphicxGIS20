#include "PictureSymbol.h"
#include "SymbolTypes.h"
#include "../../../Size2D.h"
#include "../../../Descriptor.h"
#include "../../../RandomEM.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace System::Drawing::Drawing2D;
using namespace System::Drawing::Imaging;
using namespace System::Xml::Serialization;
using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		PictureSymbol::PictureSymbol()
		{
			OutlinedSymbol::SymbolType = SymbolTypes::Picture;
			_opacity = 1.0F;
		}

		PictureSymbol::PictureSymbol(Image ^image)
		{
			OutlinedSymbol::SymbolType = SymbolTypes::Picture;
			_opacity = 1.0F;
			this->Image = image;


		}

		PictureSymbol::PictureSymbol(Image ^image, double size)
		{
			OutlinedSymbol::SymbolType = SymbolTypes::Picture;
			_opacity = 1.0F;
			this->Image = image;
			if (image == nullptr)
			{
				return;
			}
			double scale = 1;
			if (image->Width > image->Height)
			{
				scale = size / safe_cast<double>(image->Width);
			}
			else
			{
				scale = size / safe_cast<double>(image->Height);
			}
			OutlinedSymbol::Size = gcnew Size2D(scale * image->Width, scale * image->Height);
		}

		PictureSymbol::PictureSymbol(Icon ^icon)
		{
			OutlinedSymbol::SymbolType = SymbolTypes::Picture;
			_opacity = 1.0F;
			_original = icon->ToBitmap();
			_image = MakeTransparent(_original, _opacity);
		}

		PictureSymbol::PictureSymbol(IImageData ^imageData)
		{
			OutlinedSymbol::SymbolType = SymbolTypes::Picture;
			_opacity = 1.0F;
			_image = imageData->GetBitmap();
			_original = _image;
			_imageFilename = imageData->Filename;
		}

		void PictureSymbol::SetColor(Color ^color)
		{

			Bitmap ^bm = gcnew Bitmap(_image->Width, _image->Height);
			Graphics ^g = Graphics::FromImage(bm);

			float r = (color->R / 255.0f) / 2;
			float gr = (color->G / 255.0f) / 2;
			float b = (color->B / 255.0f) / 2;
			// GrayScale first

			//ColorMatrix cm = new ColorMatrix(new float[][]{   new float[]{0.229f,0.229f,0.229f,0,0},
			//                      new float[]{0.587f,0.587f,0.587f,0,0},
			//                      new float[]{0.114f,0.144f,0.144f,0,0},
			//                      new float[]{0,0,0,1,0,0},
			//                      new float[]{0,0,0,0,1,0},
			//                      new float[]{0,0,0,0,0,1}});

			ColorMatrix ^cm = gcnew ColorMatrix(gcnew array<array<float>^>
			{
				gcnew array<float>{r, gr, b, 0, 0},
				gcnew array<float>{r, gr, b, 0, 0},
				gcnew array<float>{r, gr, b, 0, 0},
				gcnew array<float>{0, 0, 0, 1, 0, 0},
				gcnew array<float>{0, 0, 0, 0, 1, 0},
				gcnew array<float>{0, 0, 0, 0, 0, 1}
			});




			ImageAttributes ^ia = gcnew ImageAttributes();
			ia->SetColorMatrix(cm);
			g->DrawImage(_image, gcnew Rectangle(0, 0, _image->Width, _image->Height), 0, 0, _image->Width, _image->Height, GraphicsUnit::Pixel, ia);
			delete g;
			_image = bm;


		}

		PictureSymbol::~PictureSymbol()
		{
			OnDisposing();
			_disposed = true;
		}

		bool PictureSymbol::IsDisposed::get()
		{
			return _disposed;
		}

		void PictureSymbol::IsDisposed::set(bool value)
		{
			_disposed = value;
		}

		Image ^PictureSymbol::Image::get()
		{
			return _image;
		}

		void PictureSymbol::Image::set(Image ^value)
		{
			if (_original != nullptr && _original != value)
			{
				delete _original;
				_original = nullptr;
			}
			if (_image != nullptr && _image != _original && _image != value)
			{
				delete _image;
				_image = nullptr;
			}
			_original = value;
			_image = MakeTransparent(value, _opacity);
			if (_original != nullptr)
			{
				_disposed = false;
			}
		}

		String ^PictureSymbol::ImageFilename::get()
		{
			return _imageFilename;
		}

		void PictureSymbol::ImageFilename::set(String ^value)
		{
			_imageFilename = value;
			if (_original != nullptr)
			{
				delete _original;
			}
			_original = nullptr;
			if (_image != nullptr)
			{
				delete _image;
			}
			_image = nullptr;
			if (_imageFilename == nullptr)
			{
				return;
			}
			if (System::IO::File::Exists(_imageFilename) == false)
			{
				return;
			}
			if (System::IO::Path::GetExtension(_imageFilename) == ".ico")
			{
				_original = (gcnew Icon(_imageFilename))->ToBitmap();
			}
			else
			{
				_original = Image->FromFile(_imageFilename);
			}
			_image = MakeTransparent(_original, _opacity);
		}

		float PictureSymbol::Opacity::get()
		{
			return _opacity;
		}

		void PictureSymbol::Opacity::set(float value)
		{
			_opacity = value;
			if (_image != nullptr && _image != _original)
			{
				delete _image;
			}
			_image = MakeTransparent(_original, _opacity);
		}

		void PictureSymbol::OnCopy(Descriptor ^copy)
		{
			// Setting the image property has a built in check to dispose the older reference.
			// After a MemberwiseClone, however, this older reference is still in use in the original PictureSymbol.
			// We must, therefore, set the private variables to null before doing the cloning.
			PictureSymbol ^duplicate = dynamic_cast<PictureSymbol^>(copy);
			if (duplicate != nullptr)
			{
				duplicate->_image = nullptr;
				duplicate->_original = nullptr;
			}
			OutlinedSymbol::OnCopy(copy);
			if (duplicate != nullptr)
			{
				duplicate->_image = _image->Copy();
				duplicate->_original = _original->Copy();
			}
		}

		void PictureSymbol::OnDraw(Graphics ^g, double scaleSize)
		{
			float dx = safe_cast<float>(scaleSize * Size->Width / 2);
			float dy = safe_cast<float>(scaleSize * Size->Height / 2);
			GraphicsPath ^gp = gcnew GraphicsPath();
			gp->AddRectangle(gcnew RectangleF(-dx, -dy, dx * 2, dy * 2));
			if (_image != nullptr)
			{
				g->DrawImage(_image, gcnew RectangleF(-dx, -dy, dx * 2, dy * 2));
			}
			OutlinedSymbol::OnDrawOutline(g, scaleSize, gp);
			delete gp;
		}

		void PictureSymbol::OnRandomize(Random ^generator)
		{
			OutlinedSymbol::OnRandomize(generator);
			Opacity = TopoGraphicxGIS::Drawing::RandomEM::NextFloat(generator);

		}

		void PictureSymbol::OnDisposing()
		{
			delete _image;
			delete _original;
		}

		Image ^PictureSymbol::MakeTransparent(Image ^image, float opacity)
		{
			if (image == nullptr)
			{
				return nullptr;
			}
			if (opacity == 1.0F)
			{
				return dynamic_cast<Image^>(image->Clone());
			}
			Bitmap ^bmp = gcnew Bitmap(image->Width, image->Height);
			Graphics ^g = Graphics::FromImage(bmp);
			array<array<float>^> ^ptsArray =
			{
				gcnew array<float> {1, 0, 0, 0, 0},
				gcnew array<float> {0, 1, 0, 0, 0},
				gcnew array<float> {0, 0, 1, 0, 0},
				gcnew array<float> {0, 0, 0, opacity, 0},
				gcnew array<float> {0, 0, 0, 0, 1}
			};
			ColorMatrix ^clrMatrix = gcnew ColorMatrix(ptsArray);
			ImageAttributes ^att = gcnew ImageAttributes();
			att->SetColorMatrix(clrMatrix);
			g->DrawImage(image, gcnew Rectangle(0, 0,image->Width, image->Height), 0, 0, image->Width, image->Height, GraphicsUnit::Pixel, att);
			delete g;
			return bmp;
		}
	}
}
