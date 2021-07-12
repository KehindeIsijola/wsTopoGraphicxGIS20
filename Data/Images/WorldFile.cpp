#include "WorldFile.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Drawing::Imaging;
using namespace System::Text;
using namespace System::IO;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Data
	{

		WorldFile::WorldFile()
		{

		}

		WorldFile::WorldFile(String ^imageFilename)
		{
			_filename = GenerateFilename(imageFilename);
			if (System::IO::File::Exists(imageFilename))
			{
				Open();
			}
		}

		String ^WorldFile::GetExtension(ImageFormat ^format)
		{

		   if (format == ImageFormat::Bmp)
		   {
			   return ".bpw";
		   }
		   if (format == ImageFormat::Emf)
		   {
			   return ".efw";
		   }
		   if (format == ImageFormat::Exif)
		   {
			   return ".exw";
		   }
		   if (format == ImageFormat::Gif)
		   {
			   return ".gfw";
		   }
		   if (format == ImageFormat::Icon)
		   {
			   return ".iow";
		   }
		   if (format == ImageFormat::Jpeg)
		   {
			   return ".jgw";
		   }
		   if (format == ImageFormat::MemoryBmp)
		   {
			   return ".mpw";
		   }
		   if (format == ImageFormat::Png)
		   {
			   return ".pgw";
		   }
		   if (format == ImageFormat::Tiff)
		   {
			   return ".tfw";
		   }
		   if (format == ImageFormat::Wmf)
		   {
			   return ".wfw";
		   }
		   return ".wld";
		}

		String ^WorldFile::GenerateFilename(String ^imageFilename)
		{
			String ^ext = System::IO::Path::GetExtension(imageFilename);
			String ^result = ".wld";
//C# TO C++ CONVERTER NOTE: The following 'switch' operated on a string variable and was converted to C++ 'if-else' logic:
//			switch (ext)
//ORIGINAL LINE: case ".bmp":
			if (ext == ".bmp")
			{
					result = ".bpw";
			}
//ORIGINAL LINE: case ".emf":
			else if (ext == ".emf")
			{
					result = ".efw";
			}
//ORIGINAL LINE: case ".exf":
			else if (ext == ".exf")
			{
					result = ".exw";
			}
//ORIGINAL LINE: case ".gif":
			else if (ext == ".gif")
			{
					result = ".gfw";
			}
//ORIGINAL LINE: case ".ico":
			else if (ext == ".ico")
			{
					result = ".iow";
			}
//ORIGINAL LINE: case ".jpg":
			else if (ext == ".jpg")
			{
					result = ".jgw";
			}
//ORIGINAL LINE: case ".mbp":
			else if (ext == ".mbp")
			{
					result = ".mww";
			}
//ORIGINAL LINE: case ".png":
			else if (ext == ".png")
			{
					result = ".pgw";
			}
//ORIGINAL LINE: case ".tif":
			else if (ext == ".tif")
			{
					result = ".tfw";
			}
//ORIGINAL LINE: case ".wmf":
			else if (ext == ".wmf")
			{
					result = ".wft";
			}
			return System::IO::Path::ChangeExtension(imageFilename, result);
		}

		void WorldFile::Open()
		{
			if (System::IO::File::Exists(_filename))
			{
				StreamReader ^sr = gcnew StreamReader(_filename);
				_affine = gcnew array<double>(6);
				_affine[1] = double::Parse(sr->ReadLine()); // Dx
				_affine[2] = double::Parse(sr->ReadLine()); // Skew X
				_affine[4] = double::Parse(sr->ReadLine()); // Skew Y
				_affine[5] = double::Parse(sr->ReadLine()); // Dy
				_affine[0] = double::Parse(sr->ReadLine()); // Top Left X
				_affine[3] = double::Parse(sr->ReadLine()); // Top Left Y
				sr->Close();
			}


		}

		void WorldFile::Open(String ^filename)
		{
			_filename = filename;
			Open();
		}

		void WorldFile::Save()
		{
			if (System::IO::File::Exists(_filename))
			{
				System::IO::File::Delete(_filename);
			}
			StreamWriter ^sw = gcnew StreamWriter(_filename);
			sw->WriteLine(_affine[1].ToString()); // Dx
			sw->WriteLine(_affine[2].ToString()); // Skew X
			sw->WriteLine(_affine[4].ToString()); // Skew Y
			sw->WriteLine(_affine[5].ToString()); // Dy
			sw->WriteLine(_affine[0].ToString()); // Top Left X
			sw->WriteLine(_affine[3].ToString()); // Top Left Y
			sw->Close();
		}

		void WorldFile::SaveAs(String ^filename)
		{
			_filename = filename;
			Save();
		}

		Matrix ^WorldFile::ToMatrix()
		{
			float m11 = Convert::ToSingle(_affine[1]);
			float m12 = Convert::ToSingle(_affine[2]);
			float m21 = Convert::ToSingle(_affine[4]);
			float m22 = Convert::ToSingle(_affine[5]);
			float dx = Convert::ToSingle(_affine[0]);
			float dy = Convert::ToSingle(_affine[3]);
			return gcnew Matrix(m11, m12, m21, m22, dx, dy);
		}

		array<double> ^WorldFile::Affine::get()
		{
			return _affine;
		}

		void WorldFile::Affine::set(array<double> ^value)
		{
			_affine = value;
		}

		String ^WorldFile::Filename::get()
		{
			return _filename;
		}

		void WorldFile::Filename::set(String ^value)
		{
			_filename = value;
		}

		double WorldFile::CellHeight::get()
		{
			return _affine[5];
		}

		void WorldFile::CellHeight::set(double value)
		{
			_affine[5] = value;
		}

		double WorldFile::CellWidth::get()
		{
			return _affine[1];
		}

		void WorldFile::CellWidth::set(double value)
		{
			_affine[1] = value;
		}

		double WorldFile::TopLeftX::get()
		{
			return _affine[0];
		}

		void WorldFile::TopLeftX::set(double value)
		{
			_affine[0] = value;
		}

		double WorldFile::TopLeftY::get()
		{
			return _affine[3];
		}

		void WorldFile::TopLeftY::set(double value)
		{
			_affine[3] = value;
		}

		double WorldFile::HorizontalSkew::get()
		{
			return _affine[2];
		}

		void WorldFile::HorizontalSkew::set(double value)
		{
			_affine[2] = value;
		}

		double WorldFile::VerticalSkew::get()
		{
			return _affine[4];
		}

		void WorldFile::VerticalSkew::set(double value)
		{
			_affine[4] = value;
		}

		String ^WorldFile::DialogFilter::get()
		{
			return "generic (*.wld)|*.wld|Bitmap (*.bpw)|*.bpw|EMF (*.efw)|*efw|Exif (*.exw)|GIF (*.gif)|*.gif|Icon (*.iow)|*.iow|JPEG (*.jgw)|*.jgw|Memory Bitmap (*.mpw)|*.mpw|PNG (*.pgw)|*.pgw|Tif (*.tfw)|*.tfw|WMF (*.wfw)|*.wfw";
		}
	}
}
