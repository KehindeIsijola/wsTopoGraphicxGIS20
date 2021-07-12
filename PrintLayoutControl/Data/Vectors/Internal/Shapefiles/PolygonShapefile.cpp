#include "PolygonShapefile.h"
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
using namespace System::Linq;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Analysis::Topology::Algorithm;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Data
	{

		PolygonShapefile::PolygonShapefile() : Shapefile(FeatureTypes::Polygon)
		{
			_geometryFactory = gcnew GeometryFactory();
			Attributes = gcnew AttributeTable();
			Header = gcnew ShapefileHeader();
			Header->FileLength = 100;
			Header->ShapeType = ShapeTypes::Polygon;
			FeatureType = FeatureTypes::Polygon;
		}

		PolygonShapefile::PolygonShapefile(String ^filename) : PolygonShapefile()
		{
			Open(filename, nullptr);
		}

		void PolygonShapefile::Open(String ^filename, IProgressHandler ^progressHandler)
		{
			Filename = filename;
			Header = gcnew ShapefileHeader(filename);
			CoordinateType = CoordinateTypes::Regular;
			if (Header->ShapeType == ShapeTypes::PolygonM)
			{
				CoordinateType = CoordinateTypes::M;
			}
			if (Header->ShapeType == ShapeTypes::PolygonZ)
			{
				CoordinateType = CoordinateTypes::Z;
			}
			Name = System::IO::Path::GetFileNameWithoutExtension(filename);
			Attributes->Open(filename);


			FillPolygons(filename, progressHandler);
			ReadProjection();
		}

		void PolygonShapefile::FillPolygons(String ^filename, IProgressHandler ^progressHandler)
		{
			Features = gcnew FeatureList(this);
			Features->IncludeAttributes = false; // load these on demand later.

			// Check to ensure the filename is not null
			if (filename == nullptr)
			{
				throw gcnew NullReferenceException(MessageStrings::ArgumentNull_S->Replace("%S", filename));
			}

			if (System::IO::File::Exists(filename) == false)
			{
				throw gcnew System::IO::FileNotFoundException(MessageStrings::FileNotFound_S->Replace("%S", filename));
			}

			// Get the basic header information.  
			ShapefileHeader ^header = gcnew ShapefileHeader(filename);

			// Check to ensure that the filename is the correct shape type
			if (header->ShapeType != ShapeTypes::Polygon && header->ShapeType != ShapeTypes::PolygonM && header->ShapeType != ShapeTypes::PolygonZ)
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
			bbReader->Seek(100, System::IO::SeekOrigin::Begin);

			int numShapes = shapeHeaders->Count;



			for (int shp = 0; shp < numShapes; shp++)
			{
				// Read from the index file because some deleted records
				// might still exist in the .shp file.
				Int64 offset = (shapeHeaders[shp].ByteOffset);
				bbReader->Seek(offset, SeekOrigin::Begin);

																	// Position     Value               Type        Number      Byte Order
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
				feature->NumParts = bbReader->ReadInt32(); // Byte 44      NumParts            Integer     1           Little
				//feature.NumPoints = bbReader.ReadInt32();             // Byte 48      NumPoints           Integer     1           Little
				int numPoints = bbReader->ReadInt32();

				// Create an envelope from the extents box in the file.
				feature->Envelope = gcnew Envelope(xMin, xMax, yMin, yMax);

				array<int> ^partOffsets = bbReader->ReadIntegers(feature->NumParts);
				array<Coordinate^> ^pointsArray = gcnew array<Coordinate^>(numPoints);
				array<double> ^rawDoubles = bbReader->ReadDoubles(numPoints * 2);

				for (int point = 0; point < numPoints; point++)
				{
					// Every part has a "starting" part index.
					// There is always at least one part.\

					if (header->ShapeType == ShapeTypes::Polygon || header->ShapeType == ShapeTypes::PolygonM)
					{
						pointsArray[point] = gcnew Coordinate(rawDoubles[point * 2], rawDoubles[point * 2 + 1]);
					}
					if (header->ShapeType == ShapeTypes::PolygonZ)
					{
						pointsArray[point] = gcnew Coordinate();
						pointsArray[point]->X = rawDoubles[point * 2];
						pointsArray[point]->Y = rawDoubles[point * 2 + 1];
					}


				}

				if (header->ShapeType == ShapeTypes::PolygonM)
				{
					// These are listed as "optional" but there isn't a good indicator of how to determine if they were added.
					// To handle the "optional" M values, check the contentLength for the feature.
					// The content length does not include the 8-byte record header and is listed in 16-bit words.
					if (feature->ContentLength * 2 > 44 + 4 * feature->NumParts + 16 * numPoints)
					{
						feature->Envelope->Minimum->M = bbReader->ReadDouble();
						feature->Envelope->Maximum->M = bbReader->ReadDouble();
						for (int point = 0; point < numPoints; point++)
						{
							// Every part has a "starting" part index.
							// There is always at least one part.
							pointsArray[point]->M = bbReader->ReadDouble();
						}
					}
				}

				if (header->ShapeType == ShapeTypes::PolygonZ)
				{
					// For Z shapefiles, the Z part is not optional.  
					feature->Envelope->Minimum->Z = bbReader->ReadDouble();
					feature->Envelope->Maximum->Z = bbReader->ReadDouble();
					for (int point = 0; point < numPoints; point++)
					{
						// Every part has a "starting" part index.
						// There is always at least one part.
						pointsArray[point]->Z = bbReader->ReadDouble();
					}


					// These are listed as "optional" but there isn't a good indicator of how to determine if they were added.
					// To handle the "optional" M values, check the contentLength for the feature.
					// The content length does not include the 8-byte record header and is listed in 16-bit words.
					if (feature->ContentLength * 2 > 60 + 4 * feature->NumParts + 24 * numPoints)
					{
						feature->Envelope->Minimum->M = bbReader->ReadDouble();
						feature->Envelope->Maximum->M = bbReader->ReadDouble();
						for (int point = 0; point < numPoints; point++)
						{
							// Every part has a "starting" part index.
							// There is always at least one part.
							pointsArray[point]->M = bbReader->ReadDouble();
						}
					}
				}



				List<ILinearRing^> ^shells = gcnew List<ILinearRing^>();
				List<ILinearRing^> ^holes = gcnew List<ILinearRing^>();

				for (int part = 0; part < feature->NumParts; part++)
				{
					int start = partOffsets[part];
					int finish = part == feature->NumParts - 1 ? numPoints : partOffsets[part + 1];
					int length = finish - start;
					array<Coordinate^> ^points = gcnew array<Coordinate^>(length);
					Array::Copy(pointsArray, start, points, 0, length);
					ILinearRing ^ring = _geometryFactory->CreateLinearRing(points);

					// If shape have only a part, jump orientation check and add to shells
					if (feature->NumParts == 1)
					{
						shells->Add(ring);
					}
					else
					{
						// Orientation check
						if (CGAlgorithms::IsCounterClockwise(points))
						{
							holes->Add(ring);
						}
						else
						{
							shells->Add(ring);
						}
					}
				}

				//// Now we have a list of all shells and all holes
				array<List<ILinearRing^>^> ^holesForShells = gcnew array<List<ILinearRing^>^>(shells->Count);
				for (int i = 0; i < shells->Count; i++)
				{
					holesForShells[i] = gcnew List<ILinearRing^>();
				}

				// Find holes
				for (int i = 0; i < holes->Count; i++)
				{
					ILinearRing ^testRing = holes[i];
					ILinearRing ^minShell = nullptr;
					IEnvelope ^minEnv = nullptr;
					IEnvelope ^testEnv = testRing->EnvelopeInternal;
					Coordinate ^testPt = testRing->Coordinates[0];
					ILinearRing ^tryRing;
					for (int j = 0; j < shells->Count; j++)
					{
						tryRing = shells[j];
						IEnvelope ^tryEnv = tryRing->EnvelopeInternal;
						if (minShell != nullptr)
						{
							minEnv = minShell->EnvelopeInternal;
						}
						bool isContained = false;

						if (tryEnv->Contains(testEnv) && (CGAlgorithms::IsPointInRing(testPt, tryRing->Coordinates) || (PointInList(testPt, tryRing->Coordinates))))
						{
							isContained = true;
						}

						// Check if this new containing ring is smaller than the current minimum ring
						if (isContained)
						{
							if (minShell == nullptr || minEnv->Contains(tryEnv))
							{
								minShell = tryRing;
							}
							holesForShells[j]->Add(holes[i]);
						}
					}
				}

				array<IPolygon^> ^polygons = gcnew array<Polygon^>(shells->Count);
				for (int i = 0; i < shells->Count; i++)
				{
					polygons[i] = _geometryFactory->CreatePolygon(shells[i], holesForShells[i]->ToArray());
				}

				if (polygons->Length == 1)
				{
					feature->BasicGeometry = polygons[0];
				}
				else
				{
					// It's a multi part
					feature->BasicGeometry = _geometryFactory->CreateMultiPolygon(polygons);
				}
				// feature.FID = feature.RecordNumber; FID is now dynamic
				feature->ParentFeatureSet = this;
				Features->Add(feature);



			}
			delete bbReader;
			Features->IncludeAttributes = true; // from this point on, any features that get added will also add a datarow to the data-table.


		}

		bool PolygonShapefile::PointInList(Coordinate ^testPoint, IEnumerable<Coordinate^> ^pointList)
		{
			for each (Coordinate ^p in pointList)
			{
				if (p->Equals2D(testPoint))
				{
					return true;
				}
			}
			return false;
		}

		void PolygonShapefile::SaveAs(String ^filename, bool overwrite)
		{
			Filename = filename;
			String ^dir = Path::GetDirectoryName(filename);
			if (!Directory::Exists(dir))
			{
				if (MessageBox::Show("Directory " + dir + " does not exist.  Do you want to create it?", "Create Directory?", MessageBoxButtons::YesNo) != DialogResult::OK)
				{
					return;
				}
				Directory::CreateDirectory(dir);
			}
			if (System::IO::File::Exists(filename) && filename != Filename && overwrite == false)
			{
				if (System::Windows::Forms::MessageBox::Show("The file already exists.  Do you wish to overwrite it?", "File Exists", System::Windows::Forms::MessageBoxButtons::YesNo) == System::Windows::Forms::DialogResult::No)
				{
					return;
				}
				System::IO::File::Delete(filename);
			}
			InvalidateEnvelope();
			Header->Xmin = Envelope->Minimum.X;
			Header->Xmax = Envelope->Maximum.X;
			Header->Ymin = Envelope->Minimum.Y;
			Header->Ymax = Envelope->Maximum.Y;
			if (CoordinateType == CoordinateTypes::Regular)
			{
				Header->ShapeType = ShapeTypes::Polygon;
			}
			if (CoordinateType == CoordinateTypes::M)
			{
				Header->ShapeType = ShapeTypes::PolygonM;
			}
			if (CoordinateType == CoordinateTypes::Z)
			{
				Header->ShapeType = ShapeTypes::PolygonZ;
			}

			if (Header->ShapeType == ShapeTypes::Polygon || Header->ShapeType == ShapeTypes::PolygonM)
			{
				int numOrdinates = 2;
				if (Features->Count > 0 && Features[0].Coordinates->Count > 0)
				{
					if (!double::IsNaN(Features[0].Coordinates[0].Z))
					{
						numOrdinates = 3;
					}
				}
				if (numOrdinates > 2)
				{
					Header->ShapeType = ShapeTypes::PolygonZ;
				}
			}
			if (Header->ShapeType == ShapeTypes::PolygonM || Header->ShapeType == ShapeTypes::PolygonZ)
			{
				Header->Mmin = Envelope->Minimum.M;
				Header->Mmax = Envelope->Maximum.M;
			}
			if (Header->ShapeType == ShapeTypes::PolygonZ)
			{
				Header->Zmin = Envelope->Minimum.Z;
				Header->Zmax = Envelope->Maximum.Z;
			}
			Header->ShxLength = Features->Count * 4 + 50;
			Header->SaveAs(filename);



			IO::BufferedBinaryWriter ^bbWriter = gcnew IO::BufferedBinaryWriter(filename);
			IO::BufferedBinaryWriter ^indexWriter = gcnew IO::BufferedBinaryWriter(Header->ShxFilename);
			int fid = 0;
			int offset = 50; // the shapefile header starts at 100 bytes, so the initial offset is 50 words
			int contentLength = 0;

			for each (IFeature ^f in Features)
			{
				List<int> ^parts = gcnew List<int>();

				offset += contentLength; // adding the previous content length from each loop calculates the word offset
				List<Coordinate^> ^points = gcnew List<Coordinate^>();
				contentLength = 22;
				for (int iPart = 0; iPart < f->NumGeometries; iPart++)
				{
					parts->Add(points->Count);
					IBasicPolygon ^pg = dynamic_cast<IBasicPolygon^>(f->GetBasicGeometryN(iPart));
					if (pg == nullptr)
					{
						continue;
					}
					IBasicLineString ^bl = pg->Shell;
					IList<Coordinate^> ^coords = bl->Coordinates;

					if (CGAlgorithms::IsCounterClockwise(coords))
					{
						// Exterior rings need to be clockwise
						coords->Reverse();
					}

					for each (Coordinate ^coord in coords)
					{
						points->Add(coord);
					}
					for each (IBasicLineString ^hole in pg->Holes)
					{
						parts->Add(points->Count);
						IList<Coordinate^> ^holeCoords = hole->Coordinates;
						if (CGAlgorithms::IsCounterClockwise(holeCoords) == false)
						{
							// Interior rings need to be counter-clockwise
							holeCoords->Reverse();
						}
						for each (Coordinate ^coord in holeCoords)
						{
							points->Add(coord);
						}
					}

				}
				contentLength += 2 * parts->Count;
				if (Header->ShapeType == ShapeTypes::Polygon)
				{
					contentLength += points->Count * 8;
				}
				if (Header->ShapeType == ShapeTypes::PolygonM)
				{
					contentLength += 8; // mmin mmax
					contentLength += points->Count * 12; // x, y, m
				}
				if (Header->ShapeType == ShapeTypes::PolygonZ)
				{
					contentLength += 16; // mmin, mmax, zmin, zmax
					contentLength += points->Count * 16; // x, y, m, z
				}

				//                                              Index File
				//                                              ---------------------------------------------------------
				//                                              Position     Value               Type        Number      Byte Order
				//                                              ---------------------------------------------------------
				indexWriter->Write(offset, false); // Byte 0     Offset             Integer     1           Big
				indexWriter->Write(contentLength, false); // Byte 4    Content Length      Integer     1           Big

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
				bbWriter->Write(parts->Count); // Byte 44      NumParts            Integer     1           Little
				bbWriter->Write(points->Count); // Byte 48      NumPoints           Integer     1           Little
				for each (int iPart in parts) // Byte 52      Parts               Integer     NumParts    Little
				{
					bbWriter->Write(iPart);
				}
				array<double> ^xyVals = gcnew array<double>(points->Count * 2);

				int i = 0;
				for each (Coordinate ^coord in points) // Byte X       Points              Point       NumPoints   Little
				{
					xyVals[i * 2] = coord->X;
					xyVals[i * 2 + 1] = coord->Y;
					i++;
				}
				bbWriter->Write(xyVals);

				if (Header->ShapeType == ShapeTypes::PolygonZ)
				{
					bbWriter->Write(Envelope->Minimum.Z);
					bbWriter->Write(Envelope->Maximum.Z);
					array<double> ^zVals = gcnew array<double>(points->Count);
					for (int ipoint = 0; ipoint < points->Count; i++) // Byte X       Points              Point       NumPoints   Little
					{
						zVals[ipoint] = points[ipoint]->Z;
						ipoint++;
					}
					bbWriter->Write(zVals);
				}

				if (Header->ShapeType == ShapeTypes::PolygonM || Header->ShapeType == ShapeTypes::PolygonZ)
				{
					bbWriter->Write(Envelope->Minimum.M);
					bbWriter->Write(Envelope->Maximum.M);
					array<double> ^mVals = gcnew array<double>(points->Count);
					for (int ipoint = 0; ipoint < points->Count; i++) // Byte X       Points              Point       NumPoints   Little
					{
						mVals[ipoint] = points[ipoint]->M;
						ipoint++;
					}
					bbWriter->Write(mVals);
				}


				fid++;
				offset += 4; // header bytes
			}

			bbWriter->Close();
			indexWriter->Close();

			offset += contentLength;
			//offset += 4;
			WriteFileLength(filename, offset);
			WriteFileLength(Header->ShxFilename, 50 + fid * 4);
			UpdateAttributes();

		}
	}
}
