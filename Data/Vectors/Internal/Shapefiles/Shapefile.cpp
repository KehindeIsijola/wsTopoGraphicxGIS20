#include "Shapefile.h"
#include "ShapefileHeader.h"
#include "AttributeTable.h"
#include "PointShapefile.h"
#include "LineShapefile.h"
#include "PolygonShapefile.h"
#include "MultiPointShapefile.h"
#include "../../ShapeType.h"
#include "../../IFeature.h"
#include "ShapeHeader.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Data;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Projections;
namespace TopoGraphicxGIS
{
	namespace Data
	{

		Shapefile::Shapefile()
		{
			Configure();
		}

		Shapefile::Shapefile(FeatureTypes ^featureType) : FeatureSet(featureType)
		{
		}

		Shapefile::Shapefile(String ^filename)
		{
			FeatureSet::Filename = filename;
			Configure();
		}

		void Shapefile::Configure()
		{
			Attributes = gcnew AttributeTable();
			_header = gcnew ShapefileHeader();
		}

		int Shapefile::BufferSize::get()
		{
			return _bufferSize;
		}

		void Shapefile::BufferSize::set(int value)
		{
			_bufferSize = value;
		}

		DataTable ^Shapefile::DataTable::get()
		{
			return _attributeTable->Table;

		}

		void Shapefile::DataTable::set(DataTable ^value)
		{
			_attributeTable->Table = value;
		}

		void Shapefile::AttributeTableAttributesFilled(Object ^sender, EventArgs ^e)
		{
			for (int fid = 0; fid < Features->Count; fid++)
			{
				Features[fid]->DataRow = _attributeTable->Table->Rows[fid];
			}
			SetupFeatureLookup();
		}

		ShapefileHeader ^Shapefile::Header::get()
		{
			return _header;
		}

		void Shapefile::Header::set(ShapefileHeader ^value)
		{
			_header = value;
		}

		Shapefile ^Shapefile::OpenFile()
		{
			System::Windows::Forms::OpenFileDialog ^ofd = gcnew System::Windows::Forms::OpenFileDialog();
			ofd->Filter = "Shapefiles (*.shp) |*.shp|All Files|*.*";
			if (ofd->ShowDialog() != System::Windows::Forms::DialogResult::OK)
			{
				return nullptr;
			}
			return OpenFile(ofd->FileName);
		}

		Shapefile ^Shapefile::OpenFile(String ^filename)
		{
			return OpenFile(filename, Components->DataManager.DefaultDataManager.ProgressHandler);
		}

		Shapefile ^Shapefile::OpenFile(String ^filename, IProgressHandler ^progressHandler)
		{

			ShapefileHeader ^head = gcnew ShapefileHeader();
			head->Open(filename);
			PointShapefile ^psf;
			LineShapefile ^lsf;
			PolygonShapefile ^pgsf;
			MultiPointShapefile ^mpsf;
			switch (head->ShapeType)
			{
				case ShapeTypes::MultiPatch:
					throw gcnew NotImplementedException("This shape type is not yet supported.");
				   // break;
				case ShapeTypes::MultiPoint:
					mpsf = gcnew MultiPointShapefile();
					mpsf->Open(filename, progressHandler);
					return mpsf;
				case ShapeTypes::MultiPointM:
					mpsf = gcnew MultiPointShapefile();
					mpsf->Open(filename, progressHandler);
					return mpsf;
				case ShapeTypes::MultiPointZ:
					mpsf = gcnew MultiPointShapefile();
					mpsf->Open(filename, progressHandler);
					return mpsf;
				case ShapeTypes::NullShape:
					throw gcnew NotImplementedException("This shape type is not yet supported.");
				  //  break;
				case ShapeTypes::Point:

					// Instantiate a new object to handle the point shapefile
					psf = gcnew PointShapefile();

					// Open the geometric components of the data (but not the dbf components)
					psf->Open(filename, progressHandler);

					return psf;



				case ShapeTypes::PointM:
					// Instantiate a new object to handle the point shapefile
					psf = gcnew PointShapefile();

					// Open the geometric components of the data (but not the dbf components)
					psf->Open(filename, progressHandler);

					return psf;



				case ShapeTypes::PointZ:

					// Instantiate a new object to handle the point shapefile
					psf = gcnew PointShapefile();

					// Open the geometric components of the data (but not the dbf components)
					psf->Open(filename, progressHandler);

					return psf;



				case ShapeTypes::Polygon:
					pgsf = gcnew PolygonShapefile();
					pgsf->Open(filename, progressHandler);
					return pgsf;

				case ShapeTypes::PolygonM:
					pgsf = gcnew PolygonShapefile();
					pgsf->Open(filename, progressHandler);
					return pgsf;

				case ShapeTypes::PolygonZ:
					pgsf = gcnew PolygonShapefile();
					pgsf->Open(filename, progressHandler);
					return pgsf;

				case ShapeTypes::PolyLine:
					lsf = gcnew LineShapefile();
					lsf->Open(filename, progressHandler);
					return lsf;

				case ShapeTypes::PolyLineM:
					lsf = gcnew LineShapefile();
					lsf->Open(filename, progressHandler);
					return lsf;

				case ShapeTypes::PolyLineZ:
					lsf = gcnew LineShapefile();
					lsf->Open(filename, progressHandler);
					return lsf;
			}


			return nullptr;
		}

		AttributeTable ^Shapefile::Attributes::get()
		{
			return _attributeTable;
		}

		void Shapefile::Attributes::set(AttributeTable ^value)
		{
			_attributeTable = value;
			_attributeTable->AttributesFilled += gcnew System::EventHandler(this, &Shapefile::AttributeTableAttributesFilled);
		}

		List<IFeature^> ^Shapefile::SelectByAttribute(String ^filterExpression)
		{
			if (!_attributeTable->AttributesPopulated)
			{
				_attributeTable->Fill(_attributeTable->NumRecords);
			}
			if (FeatureLookup == nullptr || FeatureLookup->Count == 0)
			{
				SetupFeatureLookup();
			}
			return FeatureSet::SelectByAttribute(filterExpression);
		}

		void Shapefile::FillAttributes()
		{
			_attributeTable->Fill(Features->Count);
			DataTable = _attributeTable->Table;
			// Link the data rows to the vectors in this object

		}

		void Shapefile::SetupFeatureLookup()
		{
			int i = 0;
			for each (DataRow ^dr in _attributeTable->Table->Rows)
			{
				Features[i]->DataRow = dr;
				if (FeatureLookup->ContainsKey(dr))
				{
					FeatureLookup[dr] = Features[i];
				}
				else
				{
					FeatureLookup->Add(dr, Features[i]);
				}

				i++;
			}
		}

		void Shapefile::WriteFileLength(String ^filename, int length)
		{
			array<Byte> ^headerData = gcnew array<Byte>(28);

			WriteBytes(headerData, 0, 9994, false); //  Byte 0          File Code       9994        Integer     Big
			// Bytes 4 - 20 are unused
			WriteBytes(headerData, 24, length, false); //  Byte 24         File Length     File Length Integer     Big

			// Create a new file stream for a .SHP file
			System::IO::FileStream ^fs = gcnew System::IO::FileStream(filename, System::IO::FileMode::Open);

			// Create a binary writer in order to write the byte values to the file
			System::IO::BinaryWriter ^bw = gcnew System::IO::BinaryWriter(fs);

			// Actnaully write our byte array to the file
			bw->Write(headerData);

			// Close the file, which we are now finished writing the header to.
			bw->Close();

		}

		int Shapefile::ToInt(array<Byte> ^value, int %startIndex, bool isLittleEndian)
		{
			// Some systems run BigEndian by default, others run little endian.
			// The parameter specifies the byte order that should exist on the file.
			// The BitConverter tells us what our system will do by default.
			if (isLittleEndian != BitConverter::IsLittleEndian)
			{
				// The byte order of the value to post doesn't match our system, so reverse the byte order.
				array<Byte> ^flipBytes = gcnew array<Byte>(4);
				Array::Copy(value, startIndex, flipBytes, 0, 4);
				Array::Reverse(flipBytes);
				startIndex += 4;
				return BitConverter::ToInt32(flipBytes, 0);
			}
			startIndex += 4;
			return BitConverter::ToInt32(value, startIndex);
		}

		double Shapefile::ToDouble(array<Byte> ^value, int %startIndex, bool isLittleEndian)
		{
			// Some systems run BigEndian by default, others run little endian.
			// The parameter specifies the byte order that should exist on the file.
			// The BitConverter tells us what our system will do by default.
			if (isLittleEndian != BitConverter::IsLittleEndian)
			{
				array<Byte> ^flipBytes = gcnew array<Byte>(8);
				Array::Copy(value, startIndex, flipBytes, 0, 8);
				Array::Reverse(flipBytes);
				startIndex += 8;
				return BitConverter::ToDouble(flipBytes, 0);
			}
			startIndex += 8;
			return BitConverter::ToDouble(value, startIndex);
		}

		void Shapefile::WriteBytes(array<Byte> ^destArray, int startIndex, double value, bool isLittleEndian)
		{
			// Some systems run BigEndian by default, others run little endian.
			// The parameter specifies the byte order that should exist on the file.
			// The BitConverter tells us what our system will do by default.
			if (isLittleEndian != BitConverter::IsLittleEndian)
			{

				array<Byte> ^flipBytes = BitConverter::GetBytes(value);
				Array::Reverse(flipBytes);
				Array::Copy(flipBytes, 0, destArray, startIndex, 8);
			}
			else
			{
				array<Byte> ^flipBytes = BitConverter::GetBytes(value);
				Array::Copy(flipBytes, 0, destArray, startIndex, 8);
			}
		}

		void Shapefile::WriteBytes(array<Byte> ^destArray, int startIndex, int value, bool isLittleEndian)
		{
			// Some systems run BigEndian by default, others run little endian.
			// The parameter specifies the byte order that should exist on the file.
			// The BitConverter tells us what our system will do by default.
			if (isLittleEndian != BitConverter::IsLittleEndian)
			{

				array<Byte> ^flipBytes = BitConverter::GetBytes(value);
				Array::Reverse(flipBytes);
				Array::Copy(flipBytes, 0, destArray, startIndex, 4);
			}
			else
			{
				array<Byte> ^flipBytes = BitConverter::GetBytes(value);
				Array::Copy(flipBytes, 0, destArray, startIndex, 4);
			}
		}

		List<ShapeHeader> ^Shapefile::ReadIndexFile(String ^filename)
		{
			String ^shxFilename = filename;
			String ^ext = System::IO::Path::GetExtension(filename);

			if (ext != ".shx")
			{
				shxFilename = System::IO::Path::ChangeExtension(filename, ".shx");
			}
			if (shxFilename == nullptr)
			{
				throw gcnew NullReferenceException(MessageStrings::ArgumentNull_S->Replace("%S",filename));
			}

			if (System::IO::File::Exists(shxFilename) == false)
			{
				throw gcnew System::IO::FileNotFoundException(MessageStrings::FileNotFound_S->Replace("%S",filename));
			}

			// This will store the header elements that we read from the file.
			List<ShapeHeader> ^result = gcnew List<ShapeHeader>();


			// Use a the length of the file to dimension the byte array
			IO::BufferedBinaryReader ^bbReader = gcnew IO::BufferedBinaryReader(shxFilename);

			if (bbReader->FileLength == 100)
			{
				// the file is empty, so we are done
				bbReader->Close();
				return result;
			}

			// Skip the header and begin reading from the first record
			bbReader->Seek(100, System::IO::SeekOrigin::Begin);

			_header->ShxLength = safe_cast<int>(bbReader->FileLength) / 2;
			Int64 length = bbReader->FileLength - 100;

			Int64 numRecords = length / 8; // Each record consists of 2 Big-endian integers for a total of 8 bytes.
			for (Int64 I = 0; I < numRecords; I++)
			{
				ShapeHeader sh = ShapeHeader();
				sh.Offset = bbReader->ReadInt32(false);
				sh.ContentLength = bbReader->ReadInt32(false);
				result->Add(sh);
			}
			bbReader->Close();
			return result;
		}

		void Shapefile::UpdateAttributes()
		{
			if (Attributes != nullptr && Attributes->Table != nullptr && Attributes->Table->Columns->Count > 0)
			{
				// The attributes have been loaded and will now replace the ones in the file.
			}
			else
			{
				// Only add an FID field if there are no attributes at all.
				DataTable ^newTable = gcnew DataTable();
				newTable->Columns->Add("FID");
				for (int i = 0; i < Features->Count; i++)
				{
					DataRow ^dr = newTable->NewRow();
					dr["FID"] = i;
					newTable->Rows->Add(dr);
				}
				if (Attributes != nullptr)
				{
					Attributes->Table = newTable;
				}
			}

			//System.Data.DataRow drtemp = Attributes.Table.Rows[0];

			if (Attributes != nullptr)
			{
				Attributes->SaveAs(System::IO::Path::ChangeExtension(Filename, "dbf"), true);
			}
		}

		void Shapefile::ReadProjection()
		{
			Projection = gcnew ProjectionInfo();
			String ^prjFile = System::IO::Path::ChangeExtension(Filename, ".prj");
			if (System::IO::File::Exists(prjFile))
			{
				Projection->Open(prjFile);
			}
		}

		void Shapefile::SaveProjection()
		{
			String ^prjFile = System::IO::Path::ChangeExtension(Filename, ".prj");
			if (System::IO::File::Exists(prjFile))
			{
				System::IO::File::Delete(prjFile);
			}
			Projection->SaveAs(prjFile);
		}
	}
}
