#include "MultiPointShapefile.h"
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

		MultiPointShapefile::MultiPointShapefile() : Shapefile(FeatureTypes::MultiPoint)
		{
			_geometryFactory = gcnew GeometryFactory();
			Attributes = gcnew AttributeTable();
			Header = gcnew ShapefileHeader();
			Header->FileLength = 100;
			Header->ShapeType = ShapeTypes::MultiPoint;

		}

		MultiPointShapefile::MultiPointShapefile(String ^filename) : MultiPointShapefile()
		{
			Open(filename, nullptr);
		}

		void MultiPointShapefile::Open(String ^filename, IProgressHandler ^progressHandler)
		{
			Filename = filename;
			FeatureType = FeatureTypes::Line;
			Header = gcnew ShapefileHeader(filename);
			CoordinateType = CoordinateTypes::Regular;
			if (Header->ShapeType == ShapeTypes::MultiPointM)
			{
				CoordinateType = CoordinateTypes::M;
			}
			if (Header->ShapeType == ShapeTypes::MultiPointZ)
			{
				CoordinateType = CoordinateTypes::Z;
			}
			Name = Path::GetFileNameWithoutExtension(filename);
			FillPoints(filename, progressHandler);
			ReadProjection();
		}

		void MultiPointShapefile::FillPoints(String ^filename, IProgressHandler ^progressHandler)
		{
			Features = gcnew FeatureList(this);
			Features->IncludeAttributes = false; // load these on demand later.
			// Check to ensure the filename is not null
			if (filename == nullptr)
			{
				throw gcnew NullReferenceException(MessageStrings::ArgumentNull_S->Replace("%S", filename));
			}

			if (File::Exists(filename) == false)
			{
				throw gcnew FileNotFoundException(MessageStrings::FileNotFound_S->Replace("%S", filename));
			}

			// Get the basic header information.  
			ShapefileHeader ^header = gcnew ShapefileHeader(filename);

			// Check to ensure that the filename is the correct shape type
			if (header->ShapeType != ShapeTypes::MultiPoint && header->ShapeType != ShapeTypes::MultiPointM && header->ShapeType != ShapeTypes::MultiPointZ)
			{
				throw gcnew ArgumentException(MessageStrings::FileNotLines_S->Replace("%S", filename));

			}

			// Reading the headers gives us an easier way to track the number of shapes and their overall length etc.
			List<ShapeHeader> ^shapeHeaders = ReadIndexFile(filename);


			// This will set up a reader so that we can read values in huge chunks, which is much faster than one value at a time.
			IO::BufferedBinaryReader ^bbReader = gcnew IO::BufferedBinaryReader(filename, progressHandler);

			if (bbReader->FileLength == 100)
			{
				// The shapefile is empty so we can simply return here
				bbReader->Close();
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
				bbReader->Seek(offset, SeekOrigin::Begin); // Position     Value               Type        Number      Byte Order
				Feature ^feature = gcnew Feature(); //--------------------------------------------------------------------
				feature->RecordNumber = bbReader->ReadInt32(false); // Byte 0       Record Number       Integer     1           Big
				feature->ContentLength = bbReader->ReadInt32(false); // Byte 4       Content Length      Integer     1           Big
				feature->ShapeType = safe_cast<ShapeTypes>(bbReader->ReadInt32()); // Byte 8       Shape Type          Integer     1           Little
				if (feature->ShapeType == ShapeTypes::NullShape)
				{
					feature->BasicGeometry = nullptr;
					feature->ParentFeatureSet = this;
					Features->Add(feature);
					continue;
				}
				double xMin = bbReader->ReadDouble(); // Byte 12      Xmin                Double      1           Little
				double yMin = bbReader->ReadDouble(); // Byte 20      Ymin                Double      1           Little
				double xMax = bbReader->ReadDouble(); // Byte 28      Xmax                Double      1           Little
				double yMax = bbReader->ReadDouble(); // Byte 36      Ymax                Double      1           Little
				feature->NumParts = 1;
				//feature.NumPoints = bbReader.ReadInt32();             // Byte 44      NumPoints           Integer     1           Little
				int numPoints = bbReader->ReadInt32();

				// Create an envelope from the extents box in the file.
				feature->Envelope = gcnew Envelope(xMin, xMax, yMin, yMax);



				// Next, each point is listed in an array of doubles for the XY values.
				// NullShapes will simply have 0 points and read nothing here.
				array<Coordinate^> ^points = gcnew array<Coordinate^>(numPoints);
				for (int point = 0; point < numPoints; point++)
				{
					if (Header->ShapeType == ShapeTypes::MultiPoint || Header->ShapeType == ShapeTypes::MultiPointM)
					{
						double x = bbReader->ReadDouble();
						double y = bbReader->ReadDouble();
						points[point] = gcnew Coordinate(x, y);
					}
					else
					{
						// Every part has a "starting" part index.
						// There is always at least one part.\
						points[point] = gcnew Coordinate();
						points[point]->X = bbReader->ReadDouble();
						points[point]->Y = bbReader->ReadDouble();
					}
				}

				if (header->ShapeType == ShapeTypes::MultiPointM)
				{
					// These are listed as "optional" but there isn't a good indicator of how to determine if they were added.
					// To handle the "optional" M values, check the contentLength for the feature.
					// The content length does not include the 8-byte record header and is listed in 16-bit words.
					if (feature->ContentLength * 2 > 40 + 16 * numPoints)
					{
						feature->Envelope->Minimum->M = bbReader->ReadDouble();
						feature->Envelope->Maximum->M = bbReader->ReadDouble();
						for (int point = 0; point < feature->NumParts; point++)
						{
							// Every part has a "starting" part index.
							// There is always at least one part.
							points[point]->M = bbReader->ReadDouble();
						}
					}
				}

				if (header->ShapeType == ShapeTypes::MultiPointZ)
				{
					// For Z shapefiles, the Z part is not optional.  
					feature->Envelope->Minimum->Z = bbReader->ReadDouble();
					feature->Envelope->Maximum->Z = bbReader->ReadDouble();
					for (int point = 0; point < feature->NumParts; point++)
					{
						// Every part has a "starting" part index.
						// There is always at least one part.
						points[point]->Z = bbReader->ReadDouble();
					}


					// These are listed as "optional" but there isn't a good indicator of how to determine if they were added.
					// To handle the "optional" M values, check the contentLength for the feature.
					// The content length does not include the 8-byte record header and is listed in 16-bit words.
					if (feature->ContentLength * 2 > 56 + 24 * feature->NumPoints)
					{
						feature->Envelope->Minimum->M = bbReader->ReadDouble();
						feature->Envelope->Maximum->M = bbReader->ReadDouble();
						for (int point = 0; point < feature->NumParts; point++)
						{
							// Every part has a "starting" part index.
							// There is always at least one part.
							points[point]->M = bbReader->ReadDouble();
						}
					}
				}

				// Now that we have read all the values, create the geometries from the points and parts arrays.
				// Inspite of polymorphism, I think it will be smarter to simply force all of these shapes to 
				// be MultiPoint shapes since we have a specific shapefile format for it.

				feature->BasicGeometry = _geometryFactory->CreateMultiPoint(points);
				// feature.FID = feature.RecordNumber; FID is now dynamic
				feature->ParentFeatureSet = this;
				Features->Add(feature);



			}
			delete bbReader;
			Features->IncludeAttributes = true; // from this point on, any features that get added will also add a datarow to the data-table.

		}

		void MultiPointShapefile::SaveAs(String ^filename, bool overwrite)
		{

			if (File::Exists(filename) && filename != Filename && overwrite == false)
			{
				if (System::Windows::Forms::MessageBox::Show("The file already exists.  Do you wish to overwrite it?", "File Exists", System::Windows::Forms::MessageBoxButtons::YesNo) == System::Windows::Forms::DialogResult::No)
				{
					return;
				}
				File::Delete(filename);
			}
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
				Header->ShapeType = ShapeTypes::MultiPoint;
			}
			if (CoordinateType == CoordinateTypes::M)
			{
				Header->ShapeType = ShapeTypes::MultiPointM;
			}
			if (CoordinateType == CoordinateTypes::Z)
			{
				Header->ShapeType = ShapeTypes::MultiPointZ;
			}

			if (Header->ShapeType == ShapeTypes::MultiPoint || Header->ShapeType == ShapeTypes::MultiPointM)
			{
				// test to see if the coordinates have added z or m values in the first coordinate
				Coordinate ^c = Features[0].BasicGeometry::Coordinates[0];
				if (!double::IsNaN(c->Z))
				{
					Header->ShapeType = ShapeTypes::MultiPointZ;
				}
			}
			if (Header->ShapeType == ShapeTypes::MultiPointM || Header->ShapeType == ShapeTypes::MultiPointZ)
			{
				Header->Mmin = Envelope->Minimum.M;
				Header->Mmax = Envelope->Maximum.M;
			}
			if (Header->ShapeType == ShapeTypes::MultiPointZ)
			{
				Header->Zmin = Envelope->Minimum.Z;
				Header->Zmax = Envelope->Maximum.Z;
			}


			Header->ShxLength = 50 + 4 * Features->Count;
			Header->SaveAs(filename);

			IO::BufferedBinaryWriter ^bbWriter = gcnew IO::BufferedBinaryWriter(filename);
			IO::BufferedBinaryWriter ^indexWriter = gcnew IO::BufferedBinaryWriter(Header->ShxFilename);
			int fid = 0;
			int offset = 50; // the shapefile header starts at 100 bytes, so the initial offset is 50 words
			int contentLength = 0;

			for each (IFeature ^f in Features)
			{
				offset += contentLength; // adding the previous content length from each loop calculates the word offset
				List<Coordinate^> ^points = gcnew List<Coordinate^>();
				contentLength = 20;
				for (int iPart = 0; iPart < f->NumGeometries; iPart++)
				{
					IList<Coordinate^> ^coords = f->BasicGeometry->GetBasicGeometryN(iPart).Coordinates;
					for each (Coordinate ^coord in coords)
					{
						points->Add(coord);
					}
				}

				if (Header->ShapeType == ShapeTypes::MultiPoint)
				{

					contentLength += points->Count * 8;
				}
				if (Header->ShapeType == ShapeTypes::MultiPointM)
				{
					contentLength += 8; // mmin, mmax
					contentLength += points->Count * 12;
				}
				if (Header->ShapeType == ShapeTypes::MultiPointZ)
				{
					contentLength += 16; // mmin, mmax, zmin, zmax
					contentLength += points->Count * 16;
				}

				//                                              Index File
				//                                              ---------------------------------------------------------
				//                                              Position     Value               Type        Number      Byte Order
				//                                              ---------------------------------------------------------
				indexWriter->Write(offset, false); // Byte 0       Offset       Integer     1           Big
				indexWriter->Write(contentLength, false); // Byte 4       Content Length       Integer     1           Big

				//                                              X Y Poly Lines
				//                                              ---------------------------------------------------------
				//                                              Position     Value               Type        Number      Byte Order
				//                                              ---------------------------------------------------------
				bbWriter->Write(fid + 1, false); // Byte 0       Record Number       Integer     1           Big
				bbWriter->Write(contentLength, false); // Byte 4       Content Length      Integer     1           Big
				bbWriter->Write(safe_cast<int>(Header->ShapeType)); // Byte 8       Shape Type 3        Integer     1           Little
				if (Header->ShapeType == ShapeTypes::NullShape)
				{
					continue;
				}
				bbWriter->Write(f->Envelope->Minimum.X); // Byte 12      Xmin                Double      1           Little
				bbWriter->Write(f->Envelope->Minimum.Y); // Byte 20      Ymin                Double      1           Little
				bbWriter->Write(f->Envelope->Maximum.X); // Byte 28      Xmax                Double      1           Little
				bbWriter->Write(f->Envelope->Maximum.Y); // Byte 36      Ymax                Double      1           Little

				bbWriter->Write(points->Count); // Byte 44      NumPoints           Integer     1           Little


				for each (Coordinate ^coord in points) // Byte X       Points              Point       NumPoints   Little
				{
					bbWriter->Write(coord->X);
					bbWriter->Write(coord->Y);


					if (Header->ShapeType == ShapeTypes::MultiPointZ)
					{
						bbWriter->Write(coord->Z);
					}
				}

				if (Header->ShapeType == ShapeTypes::MultiPointZ)
				{
					bbWriter->Write(f->Envelope->Minimum.Z);
					bbWriter->Write(f->Envelope->Maximum.Z);
					for each (Coordinate ^coord in points) // Byte X       Points              Point       NumPoints   Little
					{
						bbWriter->Write(coord->M);
					}
				}
				if (Header->ShapeType == ShapeTypes::MultiPointM)
				{
					bbWriter->Write(f->Envelope->Minimum.M);
					bbWriter->Write(f->Envelope->Maximum.M);
					for each (Coordinate ^coord in points) // Byte X       Points              Point       NumPoints   Little
					{
						bbWriter->Write(coord->M);
					}
				}


				fid++;
				offset += 4;
			}

			bbWriter->Close();
			indexWriter->Close();

			offset += contentLength;
			WriteFileLength(Filename, offset);
			UpdateAttributes();

		}
	}
}
