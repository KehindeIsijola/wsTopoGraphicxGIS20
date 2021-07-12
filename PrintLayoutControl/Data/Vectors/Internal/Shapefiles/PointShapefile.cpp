#include "PointShapefile.h"
#include "AttributeTable.h"
#include "ShapefileHeader.h"
#include "../../ShapeType.h"
#include "../../../CoordinateTypes.h"
#include "../../FeatureList.h"
#include "ShapeHeader.h"
#include "../../Feature.h"
#include "../../IFeature.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::IO;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Data
	{

		PointShapefile::PointShapefile() : Shapefile(FeatureTypes::Point)
		{
			_geometryFactory = gcnew GeometryFactory();
			Attributes = gcnew AttributeTable();
			Header = gcnew ShapefileHeader();
			Header->FileLength = 100;
			Header->ShapeType = ShapeTypes::Point;

		}

		PointShapefile::PointShapefile(String ^filename) : PointShapefile()
		{
			Open(filename, nullptr);
		}

		void PointShapefile::Open(String ^filename, IProgressHandler ^progressHandler)
		{
			Filename = filename;
			Header = gcnew ShapefileHeader(filename);
			CoordinateType = CoordinateTypes::Regular;
			if (Header->ShapeType == ShapeTypes::PointM)
			{
				CoordinateType = CoordinateTypes::M;
			}
			if (Header->ShapeType == ShapeTypes::PointZ)
			{
				CoordinateType = CoordinateTypes::Z;
			}
			Shapefile::Envelope = Header->ToEnvelope();
			Name = Path::GetFileNameWithoutExtension(filename);
			Attributes->Open(filename);
			FillPoints(filename, progressHandler);
			ReadProjection();
		}

		void PointShapefile::FillPoints(String ^filename, IProgressHandler ^progressHandler)
		{
			Features = gcnew FeatureList(this);
			Features->IncludeAttributes = false; // load these on demand later.

			// Check to ensure the filename is not null
			if (filename == nullptr)
			{
				throw gcnew NullReferenceException(MessageStrings::ArgumentNull_S->Replace("%S",filename));
			}

			if (File::Exists(filename) == false)
			{
				throw gcnew FileNotFoundException(MessageStrings::FileNotFound_S->Replace("%S", filename));
			}

			// Reading the headers gives us an easier way to track the number of shapes and their overall length etc.
			List<ShapeHeader> ^shapeHeaders = ReadIndexFile(filename);

			// Get the basic header information.  
			ShapefileHeader ^header = gcnew ShapefileHeader(filename);

			// Check to ensure that the filename is the correct shape type
			if (header->ShapeType != ShapeTypes::Point && header->ShapeType != ShapeTypes::PointM && header->ShapeType != ShapeTypes::PointZ)
			{
				throw gcnew ApplicationException(MessageStrings::FileNotPoints_S->Replace("%S", filename));
			}

			// This will set up a reader so that we can read values in huge chunks, which is much faster than one value at a time.
			IO::BufferedBinaryReader ^bbReader = gcnew IO::BufferedBinaryReader(filename, progressHandler);

			if (bbReader->FileLength == 100)
			{
				bbReader->Close();
				// the file is empty so we are done reading
				return;
			}

			// Skip the shapefile header by skipping the first 100 bytes in the shapefile
			bbReader->Seek(100, SeekOrigin::Begin);
			int numShapes = shapeHeaders->Count;
			for (int shp = 0; shp < numShapes; shp++)
			{
				// Read from the index file because some deleted records
				// might still exist in the .shp file.
				Int64 offset = (shapeHeaders[shp].ByteOffset);
				bbReader->Seek(offset, SeekOrigin::Begin);

				Feature ^feature = gcnew Feature();
				Point pointGeometry = Point(_geometryFactory);
				feature->RecordNumber = bbReader->ReadInt32(false);
				feature->ContentLength = bbReader->ReadInt32(false);
				feature->ShapeType = safe_cast<ShapeTypes>(bbReader->ReadInt32());
				if (feature->ShapeType == ShapeTypes::NullShape)
				{
					feature->BasicGeometry = nullptr;
				}
				else
				{
					if (feature->ShapeType == ShapeTypes::Point || feature->ShapeType == ShapeTypes::PointM || feature->ShapeType == ShapeTypes::PointZ) // and not a Null shape
					{
						pointGeometry.X = bbReader->ReadDouble();
						pointGeometry.Y = bbReader->ReadDouble();

					}
					if (feature->ShapeType == ShapeTypes::PointZ)
					{
						pointGeometry.Z = bbReader->ReadDouble();
						pointGeometry.M = bbReader->ReadDouble();
					}
					if (feature->ShapeType == ShapeTypes::PointM)
					{
						pointGeometry.M = bbReader->ReadDouble();
					}
					feature->BasicGeometry = pointGeometry;
				}
				feature->ParentFeatureSet = this;
				Features->Add(feature);
			}

			delete bbReader;
			Features->IncludeAttributes = true; // from this point on, any features that get added will also add a datarow to the data-table.



		}

		void PointShapefile::SaveAs(String ^filename, bool overwrite)
		{
			Filename = filename;
			//string indexFilename = System.IO.Path.ChangeExtension(filename, ".shx");
			//if (System.IO.File.Exists(filename) && filename != Filename && overwrite == false)
			//{
			//    if (System.Windows.Forms.MessageBox.Show("The file already exists.  Do you wish to overwrite it?","File Exists", System.Windows.Forms.MessageBoxButtons.YesNo) == System.Windows.Forms.DialogResult.No) return;
			//    System.IO.File.Delete(filename);
			//}
			//else if (System.IO.File.Exists(filename))
			//{
			//    System.IO.File.Delete(filename);
			//}
			//if (System.IO.File.Exists(indexFilename)) System.IO.File.Delete(indexFilename);
			String ^dir = Path::GetDirectoryName(filename);
			if (!Directory::Exists(dir))
			{
				if (MessageBox::Show("Directory " + dir + " does not exist.  Do you want to create it?", "Create Directory?", MessageBoxButtons::YesNo) != DialogResult::OK)
				{
					return;
				}
				Directory::CreateDirectory(dir);
			}
			InvalidateEnvelope();
			Header->Xmin = Envelope->Minimum.X;
			Header->Xmax = Envelope->Maximum.X;
			Header->Ymin = Envelope->Minimum.Y;
			Header->Ymax = Envelope->Maximum.Y;
			if (CoordinateType == CoordinateTypes::Regular)
			{
				Header->ShapeType = ShapeTypes::Point;
			}
			if (CoordinateType == CoordinateTypes::M)
			{
				Header->ShapeType = ShapeTypes::PointM;
			}
			if (CoordinateType == CoordinateTypes::Z)
			{
				Header->ShapeType = ShapeTypes::PointZ;
			}
			if (Header->ShapeType == ShapeTypes::Point || Header->ShapeType == ShapeTypes::PointM)
			{
				// test to see if the coordinates have added z or m values in the first coordinate
				int numOrdinates = 2;
				if (Features->Count > 0)
				{
					Coordinate ^c = Features[0].BasicGeometry::Coordinates[0];
					numOrdinates = 2;
					if (!double::IsNaN(c->Z))
					{
						numOrdinates = 3;
					}
				}
				if (numOrdinates > 2)
				{
					Header->ShapeType = ShapeTypes::PointZ;
					Header->FileLength = 18 * Features->Count + 50;
				}
			}
			if (Header->ShapeType == ShapeTypes::PointZ)
			{
				Header->Zmin = Envelope->Minimum.Z;
				Header->Zmax = Envelope->Maximum.Z;
			}

			if (Header->ShapeType == ShapeTypes::PointM || Header->ShapeType == ShapeTypes::PointZ)
			{
				Header->Mmin = Envelope->Minimum.M;
				Header->Mmax = Envelope->Maximum.M;
			}


			Header->ShxLength = Features->Count * 4 + 50;
			Header->SaveAs(filename);

			IO::BufferedBinaryWriter ^bbWriter = gcnew IO::BufferedBinaryWriter(filename, nullptr, Header->FileLength);
			IO::BufferedBinaryWriter ^indexWriter = gcnew IO::BufferedBinaryWriter(Header->ShxFilename);

			int fid = 0;
			int len = 10;
			if (Header->ShapeType == ShapeTypes::PointM)
			{
				len = 14;
			}
			if (Header->ShapeType == ShapeTypes::PointZ)
			{
				len = 18;
			}
			for each (IFeature ^f in Features)
			{
				Coordinate ^c = f->BasicGeometry->Coordinates[0];
				bbWriter->Write(fid + 1, false);
				bbWriter->Write(len, false);
				indexWriter->Write(50 + fid * (len + 4), false);
				indexWriter->Write(len, false);
				bbWriter->Write(safe_cast<int>(Header->ShapeType));
				if (Header->ShapeType == ShapeTypes::NullShape)
				{
					continue;
				}

				bbWriter->Write(c->X);
				bbWriter->Write(c->Y);
				if (Header->ShapeType == ShapeTypes::PointZ)
				{
					bbWriter->Write(c->Z);
				}
				if (Header->ShapeType == ShapeTypes::PointM || Header->ShapeType == ShapeTypes::PointZ)
				{
					bbWriter->Write(c->M);
				}
				fid++;
			}
			bbWriter->Close();
			indexWriter->Close();
			UpdateAttributes();


		}
	}
}
