#include "ShapeWriter.h"
#include "../../BigEndianBinaryWriter.h"
#include "../Shapefile.h"
#include "ShapeHandler.h"
#include "../ShapefileHeader.h"
#include "MultiLineHandler.h"
#include "PointHandler.h"
#include "PolygonHandler.h"

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace System::Diagnostics;
using namespace MapWindow::Geometries;
using namespace MapWindow::Data::IO;
using namespace MapWindow::Data;
using namespace MapWindow::Analysis::DataManagement::Shapefile::dBase;
using namespace MapWindow::Analysis::DataManagement::Shapefile;
using namespace MapWindow::Analysis::Logging;
namespace MapWindow
{
	namespace Analysis
	{
		namespace DataManagement
		{
			namespace Shapefile
			{
				namespace Shape
				{

					ShapeWriter::ShapeWriter() : ShapeWriter((gcnew GeometryFactory())->Default)
					{
					}

					ShapeWriter::ShapeWriter(IGeometryFactory ^geometryFactory)
					{
						this->geometryFactory = geometryFactory;
					}

					void ShapeWriter::Write(String ^filename, GeometryCollection ^geometryCollection)
					{
						System::IO::FileStream ^shpStream = gcnew System::IO::FileStream(filename + ".shp", System::IO::FileMode::Create);
						System::IO::FileStream ^shxStream = gcnew System::IO::FileStream(filename + ".shx", System::IO::FileMode::Create);
						BigEndianBinaryWriter ^shpBinaryWriter = gcnew BigEndianBinaryWriter(shpStream);
						BigEndianBinaryWriter ^shxBinaryWriter = gcnew BigEndianBinaryWriter(shxStream);

						// assumes
						ShapeHandler ^handler = Shapefile::GetShapeHandler(Shapefile::GetShapeType(geometryCollection->Geometries[0]));

						IGeometry ^body;
						int numShapes = geometryCollection->NumGeometries;
						// calc the length of the shp file, so it can put in the header.
						int shpLength = 50;
						for (int i = 0; i < numShapes; i++)
						{
							body = geometryCollection->Geometries[i];
							shpLength += 4; // length of header in WORDS
							shpLength += handler->GetLength(body); // length of shape in WORDS
						}

						int shxLength = 50 + (4 * numShapes);

						// write the .shp header
						ShapefileHeader ^ShapeHeader = gcnew ShapefileHeader();
						ShapeHeader->FileLength = shpLength;

						// get envelope in external coordinates
						IEnvelope ^env = geometryCollection->EnvelopeInternal;
						IEnvelope ^bounds = ShapeHandler::GetEnvelopeExternal(gcnew PrecisionModel(geometryFactory->PrecisionModel), env);
						ShapeHeader->Bounds = bounds;

						// assumes Geometry type of the first item will the same for all other items
						// in the collection.
						ShapeHeader->ShapeType = Shapefile::GetShapeType(geometryCollection->Geometries[0]);
						ShapeHeader->Write(shpBinaryWriter);

						// write the .shx header
						ShapefileHeader ^shxHeader = gcnew ShapefileHeader();
						shxHeader->FileLength = shxLength;
						shxHeader->Bounds = ShapeHeader->Bounds;

						// assumes Geometry type of the first item will the same for all other items in the collection.
						shxHeader->ShapeType = Shapefile::GetShapeType(geometryCollection->Geometries[0]);
						shxHeader->Write(shxBinaryWriter);

						// write the individual records.
						int _pos = 50; // header length in WORDS
						for (int i = 0; i < numShapes; i++)
						{
							body = geometryCollection->Geometries[i];
							int recordLength = handler->GetLength(body);
							shpBinaryWriter->WriteIntBE(i + 1);
							shpBinaryWriter->WriteIntBE(recordLength);

							shxBinaryWriter->WriteIntBE(_pos);
							shxBinaryWriter->WriteIntBE(recordLength);

							_pos += 4; // length of header in WORDS
							handler->Write(body, shpBinaryWriter, geometryFactory);
							_pos += recordLength; // length of shape in WORDS
						}

						shxBinaryWriter->Flush();
						shxBinaryWriter->Close();
						shpBinaryWriter->Flush();
						shpBinaryWriter->Close();

						// WriteDummyDbf(filename + ".dbf", numShapes);	
					}

					void ShapeWriter::Write(String ^filename, IFeatureSet ^Layer)
					{
						if (Layer == nullptr)
						{
							return;
						}
						if (Layer->Features == nullptr)
						{
							return;
						}
						if (Layer->Features->Count == 0)
						{
							return;
						}
						String ^rootname, ^shpFile, ^shxFile;

						rootname = System::IO::Path::GetDirectoryName(filename) + "\\" + System::IO::Path::GetFileNameWithoutExtension(filename);
						shpFile = rootname + ".shp";
						shxFile = rootname + ".shx";

						System::IO::FileStream ^shpStream = gcnew System::IO::FileStream(shpFile, System::IO::FileMode::Create);
						System::IO::FileStream ^shxStream = gcnew System::IO::FileStream(shxFile, System::IO::FileMode::Create);
						BigEndianBinaryWriter ^shpBinaryWriter = gcnew BigEndianBinaryWriter(shpStream);
						BigEndianBinaryWriter ^shxBinaryWriter = gcnew BigEndianBinaryWriter(shxStream);

						// assumes
					   // ShapeHandler handler = Shapefile.GetShapeHandler(Shapefile.GetShapeType(geometryCollection.Geometries[0]));

						ShapeHandler ^handler = nullptr;

						switch (Layer->Features[0].FeatureType)
						{
							case FeatureTypes::Unspecified:
								return;
							case FeatureTypes::Line:
								handler = gcnew MultiLineHandler();
								break;
							case FeatureTypes::Point:
								handler = gcnew PointHandler();
								break;
							case FeatureTypes::Polygon:
								handler = gcnew PolygonHandler();
								break;
						}

						IBasicGeometry ^body;
						int numShapes = Layer->Features->Count;
						// calc the length of the shp file, so it can put in the header.
						int shpLength = 50;
						for (int i = 0; i < numShapes; i++)
						{
							body = Layer->Features[i].BasicGeometry;
							shpLength += 4; // length of header in WORDS
							shpLength += handler->GetLength(body); // length of shape in WORDS
						}

						int shxLength = 50 + (4 * numShapes);

						// write the .shp header
						ShapefileHeader ^ShapeHeader = gcnew ShapefileHeader();
						ShapeHeader->FileLength = shpLength;

						// get envelope in external coordinates
						IEnvelope ^env = Layer->Envelope;
						//IEnvelope bounds = ShapeHandler.GetEnvelopeExternal(new PrecisionModel(geometryFactory.PrecisionModel), env);
						ShapeHeader->Bounds = env;

						// write the .shx header
						ShapefileHeader ^shxHeader = gcnew ShapefileHeader();
						shxHeader->FileLength = shxLength;
						shxHeader->Bounds = ShapeHeader->Bounds;

						// assumes Geometry type of the first item will the same for all other items
						// in the collection.
						switch (Layer->FeatureType)
						{
							case FeatureTypes::Polygon:
								ShapeHeader->ShapeType = ShapeGeometryTypes::Polygon;
								shxHeader->ShapeType = ShapeGeometryTypes::Polygon;
								break;
							case FeatureTypes::Point:
								ShapeHeader->ShapeType = ShapeGeometryTypes::Point;
								shxHeader->ShapeType = ShapeGeometryTypes::Point;
								break;
							case FeatureTypes::Line:
								ShapeHeader->ShapeType = ShapeGeometryTypes::LineString;
								shxHeader->ShapeType = ShapeGeometryTypes::LineString;
								break;
						}

						ShapeHeader->Write(shpBinaryWriter);

						// assumes Geometry type of the first item will the same for all other items in the collection.

						shxHeader->Write(shxBinaryWriter);

						// write the individual records.
						int _pos = 50; // header length in WORDS
						for (int i = 0; i < numShapes; i++)
						{
							body = Layer->Features[i].BasicGeometry;
							int recordLength = handler->GetLength(body);
							shpBinaryWriter->WriteIntBE(i + 1);
							shpBinaryWriter->WriteIntBE(recordLength);

							shxBinaryWriter->WriteIntBE(_pos);
							shxBinaryWriter->WriteIntBE(recordLength);

							_pos += 4; // length of header in WORDS
							handler->Write(body, shpBinaryWriter, geometryFactory);
							_pos += recordLength; // length of shape in WORDS
						}

						shxBinaryWriter->Flush();
						shxBinaryWriter->Close();
						shpBinaryWriter->Flush();
						shpBinaryWriter->Close();

					}
				}
			}
		}
	}
}
