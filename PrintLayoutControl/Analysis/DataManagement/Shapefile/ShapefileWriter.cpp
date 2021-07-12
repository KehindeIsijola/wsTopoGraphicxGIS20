#include "ShapefileWriter.h"

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace System::IO;
using namespace System::Text;
using namespace MapWindow::Geometries;
using namespace MapWindow::Data;
using namespace MapWindow::Analysis::DataManagement::Shapefile::Shape;
using namespace MapWindow::Analysis::DataManagement::Shapefile::dBase;
namespace MapWindow
{
	namespace Analysis
	{
		namespace DataManagement
		{
			namespace Shapefile
			{

				dBaseHeader ^ShapefileWriter::GetHeader(String ^dbfFile)
				{
					if (!File::Exists(dbfFile))
					{
						throw gcnew FileNotFoundException(dbfFile + " not found");
					}
					dBaseHeader ^header = gcnew dBaseHeader();
					header->ReadHeader(gcnew BinaryReader(gcnew FileStream(dbfFile, FileMode::Open, FileAccess::Read, FileShare::Read)));
					return header;
				}

				dBaseHeader ^ShapefileWriter::Header::get()
				{
					return header;
				}

				void ShapefileWriter::Header::set(dBaseHeader ^value)
				{
					header = value;
				}

				GeometryFactory ^ShapefileWriter::GeometryFactory::get()
				{
					return geometryFactory;
				}

				void ShapefileWriter::GeometryFactory::set(GeometryFactory ^value)
				{
					geometryFactory = value;
				}

				ShapefileWriter::ShapefileWriter(String ^fileName) : ShapefileWriter(fileName, gcnew GeometryFactory())
				{
				}

				ShapefileWriter::ShapefileWriter(String ^fileName, GeometryFactory ^geometryFactory)
				{
					this->geometryFactory = geometryFactory;

					// Files            
					shpFile = fileName;
					dbfFile = fileName + ".dbf";

					// Writers
					shapeWriter = gcnew ShapeWriter(geometryFactory);
					dbaseWriter = gcnew dBaseWriter(dbfFile);
				}

				void ShapefileWriter::Write(IFeatureSet ^featurelayer)
				{
					// Test if the Header is initialized
					if (Header == nullptr)
					{
						throw gcnew ApplicationException("Header must be set first!");
					}

					try
					{
						// Write shp and shx  
						array<IBasicGeometry^> ^geometries = gcnew array<IBasicGeometry^>(featurelayer->Features->Count);
						int index = 0;
						// putting these into an array effectively re-indexes the members, so by putting 
						// them into an array, we ensure the order will match the order of the dbf.
						for each (IFeature ^feature in featurelayer->Features)
						{
							geometries[index++] = feature->BasicGeometry;
							//dbaseWriter.Write(feature.Value.DataRow, );
						}
						shapeWriter->Write(shpFile, gcnew GeometryCollection(geometries, geometryFactory));

					}
					catch (Exception ^ex)
					{
						Console::WriteLine(ex->ToString());
					}
					finally
					{
						// Close dbf writer
						dbaseWriter->Close();
					}
				}
			}
		}
	}
}
