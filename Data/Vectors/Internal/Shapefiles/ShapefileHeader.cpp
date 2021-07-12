using namespace System;

#include "ShapefileHeader.h"

using namespace System::IO;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Data::IO;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Data
	{

		ShapefileHeader::ShapefileHeader()
		{
			Clear();
		}

		ShapefileHeader::ShapefileHeader(String ^inFilename)
		{
			Open(inFilename);
		}

		void ShapefileHeader::Clear()
		{
			_version = 1000;
			_fileCode = 9994;
			_xMin = 0.0;
			_xMax = 0.0;
			_yMin = 0.0;
			_yMax = 0.0;
			_zMin = 0.0;
			_zMax = 0.0;
			_mMin = 0.0;
			_mMax = 0.0;
		}

		void ShapefileHeader::Open(String ^inFilename)
		{
			_filename = inFilename;

			//  Position        Field           Value       Type        ByteOrder
			//  --------------------------------------------------------------
			//  Byte 0          File Code       9994        Integer     Big
			//  Byte 4          Unused          0           Integer     Big
			//  Byte 8          Unused          0           Integer     Big
			//  Byte 12         Unused          0           Integer     Big
			//  Byte 16         Unused          0           Integer     Big
			//  Byte 20         Unused          0           Integer     Big
			//  Byte 24         File Length     File Length Integer     Big
			//  Byte 28         Version         1000        Integer     Little
			//  Byte 32         Shape Type      Shape Type  Integer     Little
			//  Byte 36         Bounding Box    Xmin        Double      Little
			//  Byte 44         Bounding Box    Ymin        Double      Little
			//  Byte 52         Bounding Box    Xmax        Double      Little
			//  Byte 60         Bounding Box    Ymax        Double      Little
			//  Byte 68         Bounding Box    Zmin        Double      Little
			//  Byte 76         Bounding Box    Zmax        Double      Little
			//  Byte 84         Bounding Box    Mmin        Double      Little
			//  Byte 92         Bounding Box    Mmax        Double      Little

			BufferedBinaryReader ^bbReader = gcnew BufferedBinaryReader(inFilename);

			bbReader->FillBuffer(100); // we only need to read 100 bytes from the header.

			bbReader->Close(); // Close the internal readers connected to the file, but don't close the file itself.



			// Reading BigEndian simply requires us to reverse the byte order.
			_fileCode = bbReader->ReadInt32(false);

			// Skip the next 20 bytes because they are unused
			bbReader->Seek(20, System::IO::SeekOrigin::Current);

			// Read the file length in reverse sequence
			_fileLength = bbReader->ReadInt32(false);

			// From this point on, all the header values are in little endian

			// Read the version 
			_version = bbReader->ReadInt32();

			// Read in the shapetype that should be the shapetype for the whole shapefile
			_shapeType = safe_cast<ShapeTypes>(bbReader->ReadInt32());

			// Get the extents, each of which are double values.
			_xMin = bbReader->ReadDouble();
			_yMin = bbReader->ReadDouble();
			_xMax = bbReader->ReadDouble();
			_yMax = bbReader->ReadDouble();
			_zMin = bbReader->ReadDouble();
			_zMax = bbReader->ReadDouble();
			_mMin = bbReader->ReadDouble();
			_mMax = bbReader->ReadDouble();

			delete bbReader;
		}

		void ShapefileHeader::Save()
		{
			SaveAs(_filename);
		}

		void ShapefileHeader::SaveAs(String ^outFilename)
		{
			_filename = outFilename;
			Write(_filename, _fileLength);
			Write(ShxFilename, _shxLength);
		}

		void ShapefileHeader::Write(String ^destFilename, int destFileLength)
		{
			String ^dir = Path::GetDirectoryName(destFilename);
			if (!Directory::Exists(dir))
			{
				if (MessageBox::Show("Directory " + dir + " does not exist.  Do you want to create it?", "Create Directory?", MessageBoxButtons::YesNo) != DialogResult::OK)
				{
					return;
				}
				Directory::CreateDirectory(dir);
			}
			if (System::IO::File::Exists(destFilename))
			{
				System::IO::File::Delete(destFilename);
			}

			BufferedBinaryWriter ^bbWriter = gcnew BufferedBinaryWriter(destFilename, nullptr, 100);

			bbWriter->Write(_fileCode, false); //  Byte 0          File Code       9994        Integer     Big

			array<Byte> ^bt = gcnew array<Byte>(20);
			bbWriter->Write(bt); //  Bytes 4 - 20 are unused

			bbWriter->Write(destFileLength, false); //  Byte 24         File Length     File Length Integer     Big

			bbWriter->Write(_version); //  Byte 28         Version         1000        Integer     Little

			bbWriter->Write(safe_cast<int>(_shapeType)); //  Byte 32         Shape Type      Shape Type  Integer     Little

			bbWriter->Write(_xMin); //  Byte 36         Bounding Box    Xmin        Double      Little

			bbWriter->Write(_yMin); //  Byte 44         Bounding Box    Ymin        Double      Little

			bbWriter->Write(_xMax); //  Byte 52         Bounding Box    Xmax        Double      Little

			bbWriter->Write(_yMax); //  Byte 60         Bounding Box    Ymax        Double      Little

			bbWriter->Write(_zMin); //  Byte 68         Bounding Box    Zmin        Double      Little

			bbWriter->Write(_zMax); //  Byte 76         Bounding Box    Zmax        Double      Little

			bbWriter->Write(_mMin); //  Byte 84         Bounding Box    Mmin        Double      Little

			bbWriter->Write(_mMax); //  Byte 92         Bounding Box    Mmax        Double      Little

			// ------------ WRITE TO SHP FILE -------------------------


			bbWriter->Close();

		}

		IEnvelope ^ShapefileHeader::ToEnvelope()
		{
			IEnvelope ^env = gcnew Envelope(_xMin, _xMax, _yMin, _yMax, Zmin, Zmax);
			env->Minimum->M = _mMin;
			env->Maximum->M = _mMax;
			return env;
		}

		int ShapefileHeader::FileCode::get()
		{
			return _fileCode;
		}

		void ShapefileHeader::FileCode::set(int value)
		{
			_fileCode = value;

		}

		int ShapefileHeader::FileLength::get()
		{
			return _fileLength;
		}

		void ShapefileHeader::FileLength::set(int value)
		{
			_fileLength = value;

		}

		String ^ShapefileHeader::Filename::get()
		{
			return _filename;
		}

		void ShapefileHeader::Filename::set(String ^value)
		{
			_filename = value;
		}

		ShapeTypes ShapefileHeader::ShapeType::get()
		{
			return _shapeType;
		}

		void ShapefileHeader::ShapeType::set(ShapeTypes value)
		{
			_shapeType = value;

		}

		String ^ShapefileHeader::ShxFilename::get()
		{
			return System::IO::Path::ChangeExtension(_filename, ".shx");
		}

		int ShapefileHeader::Version::get()
		{
			return _version;
		}

		void ShapefileHeader::Version::set(int value)
		{
			_version = value;

		}

		double ShapefileHeader::Xmin::get()
		{
			return _xMin;
		}

		void ShapefileHeader::Xmin::set(double value)
		{
			_xMin = value;

		}

		double ShapefileHeader::Xmax::get()
		{
			return _xMax;
		}

		void ShapefileHeader::Xmax::set(double value)
		{
			_xMax = value;

		}

		double ShapefileHeader::Ymin::get()
		{
			return _yMin;
		}

		void ShapefileHeader::Ymin::set(double value)
		{
			_yMin = value;

		}

		double ShapefileHeader::Ymax::get()
		{
			return _yMax;
		}

		void ShapefileHeader::Ymax::set(double value)
		{
			_yMax = value;

		}

		double ShapefileHeader::Zmin::get()
		{
			return _zMin;
		}

		void ShapefileHeader::Zmin::set(double value)
		{
			_zMin = value;

		}

		double ShapefileHeader::Zmax::get()
		{
			return _zMax;
		}

		void ShapefileHeader::Zmax::set(double value)
		{
			_zMax = value;

		}

		double ShapefileHeader::Mmin::get()
		{
			return _mMin;
		}

		void ShapefileHeader::Mmin::set(double value)
		{
			_mMin = value;

		}

		double ShapefileHeader::Mmax::get()
		{
			return _mMax;
		}

		void ShapefileHeader::Mmax::set(double value)
		{
			_mMax = value;

		}

		int ShapefileHeader::ShxLength::get()
		{
			return _shxLength;
		}

		void ShapefileHeader::ShxLength::set(int value)
		{
			_shxLength = value;
		}
	}
}
