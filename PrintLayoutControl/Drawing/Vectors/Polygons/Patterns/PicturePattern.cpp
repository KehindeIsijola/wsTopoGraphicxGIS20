using namespace System;

#include "PicturePattern.h"
#include "../../../Position2D.h"

using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		PicturePattern::PicturePattern()
		{
			_scale = gcnew Position2D(1, 1);
			_wrapMode = WrapMode->Tile;
			_dialogFilter = "Image Files|*.bmp;*.gif;*.jpg;*.png;*.tif;*.ico";
		}

		PicturePattern::PicturePattern(Image ^picture, WrapMode ^wrap, double angle)
		{
			_picture = picture;
			_wrapMode = wrap;
			_angle = angle;
			_dialogFilter = "Image Files|*.bmp;*.gif;*.jpg;*.png;*.tif;*.ico";
		}

		void PicturePattern::Open(String ^filename)
		{
			if (System::IO::Path::GetExtension(filename)->ToLower() == ".ico")
			{
				Icon ^ico = gcnew Icon(filename);
				_picture = ico->ToBitmap();
			}
			else
			{
				_picture = Image::FromFile(filename);
			}
			_pictureFilename = filename;
		}

		PicturePattern::~PicturePattern()
		{
			delete _picture;
		}

		double PicturePattern::Angle::get()
		{
			return _angle;
		}

		void PicturePattern::Angle::set(double value)
		{
			_angle = value;
		}

		String ^PicturePattern::DialogFilter::get()
		{
			return _dialogFilter;
		}

		void PicturePattern::DialogFilter::set(String ^value)
		{
			_dialogFilter = value;
		}

		Image ^PicturePattern::Picture::get()
		{
			return _picture;
		}

		void PicturePattern::Picture::set(Image ^value)
		{
			_picture = value;
		}

		String ^PicturePattern::PictureFilename::get()
		{
			return _pictureFilename;
		}

		void PicturePattern::PictureFilename::set(String ^value)
		{
			_pictureFilename = value;
			Open(value);
		}

		Position2D ^PicturePattern::Scale::get()
		{
			return _scale;
		}

		void PicturePattern::Scale::set(Position2D ^value)
		{
			_scale = value;
		}

		WrapMode ^PicturePattern::WrapMode::get()
		{
			return _wrapMode;
		}

		void PicturePattern::WrapMode::set(WrapMode ^value)
		{
			_wrapMode = value;
		}

		void PicturePattern::FillPath(Graphics ^g, GraphicsPath ^gp)
		{
			if (_picture == nullptr)
			{
				return;
			}
			if (_scale->X == 0 || _scale->Y == 0)
			{
				return;
			}
			if (_scale->X * _picture->Width * _scale->Y * _picture->Height > 8000 * 8000)
			{
				return; // The scaled image is too large, will cause memory exceptions.
			}
			Bitmap ^scaledBitmap = gcnew Bitmap(safe_cast<int>(_picture->Width * _scale->X), safe_cast<int>(_picture->Height * _scale->Y));
			Graphics ^scb = Graphics::FromImage(scaledBitmap);
			scb->DrawImage(_picture, gcnew Rectangle(0, 0, scaledBitmap->Width, scaledBitmap->Height), gcnew Rectangle(0, 0, _picture->Width, _picture->Height), GraphicsUnit::Pixel);

			TextureBrush ^tb = gcnew TextureBrush(scaledBitmap, _wrapMode);
			tb->RotateTransform(-safe_cast<float>(_angle));
			g->FillPath(tb, gp);
			delete tb;
			delete scb;
			Pattern::FillPath(g, gp);

		}
	}
}
