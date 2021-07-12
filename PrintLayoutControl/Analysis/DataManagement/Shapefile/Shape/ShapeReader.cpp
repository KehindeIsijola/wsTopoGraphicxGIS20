#include "ShapeReader.h"
#include "ShapeHandler.h"
#include "../../BigEndianBinaryReader.h"
#include "../Shapefile.h"
#include "../ShapefileHeader.h"

using namespace System;
using namespace System::Data;
using namespace System::IO;
using namespace System::ComponentModel;
using namespace System::Collections;
using namespace System::Diagnostics;
using namespace MapWindow::Geometries;
using namespace MapWindow::Data::IO;
using namespace MapWindow::Analysis::DataManagement::Shapefile;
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

					ShapeReader::ShapefileEnumerator::ShapefileEnumerator(ShapeReader ^shapefile)
					{
						_parent = shapefile;

						// create a file stream for each enumerator that is given out. This allows the same file
						// to have one or more enumerator. If we used the parents stream - than only one IEnumerator 
						// could be given out.
						FileStream ^stream = gcnew FileStream(_parent->_filename, System::IO::FileMode::Open, FileAccess::Read, FileShare::Read);
						_shpBinaryReader = gcnew BigEndianBinaryReader(stream);

						// skip header - since parent has already read this.
						_shpBinaryReader->ReadBytes(100);
						ShapeGeometryTypes ^type = _parent->_mainHeader->ShapeType;
						_handler = Shapefile::GetShapeHandler(type);
						if (_handler == nullptr)
						{
							throw gcnew NotSupportedException("Unsuported shape type:" + type);
						}
					}

					void ShapeReader::ShapefileEnumerator::Reset()
					{
						throw gcnew InvalidOperationException();
					}

					bool ShapeReader::ShapefileEnumerator::MoveNext()
					{
						try
						{
							if (_shpBinaryReader->PeekChar() != -1)
							{
								int recordNumber = _shpBinaryReader->ReadInt32BE();
								int contentLength = _shpBinaryReader->ReadInt32BE();
								_geometry = _handler->Read(_shpBinaryReader, _parent->_geometryFactory);
								return true;
							}
							else
							{
								// reached end of file, so close the reader.
								_shpBinaryReader->Close();
								return false;
							}
						}
						catch (...)
						{
							// some files cause an error with .PeekChar it seems
							_shpBinaryReader->Close();
							return false;
						}
					}

					Object ^ShapeReader::ShapefileEnumerator::Current::get()
					{
						return _geometry;
					}

					ShapeReader::ShapeReader(String ^filename, GeometryFactory ^geometryFactory)
					{
						if (filename == nullptr)
						{
							throw gcnew ArgumentNullException("filename");
						}
						if (geometryFactory == nullptr)
						{
							throw gcnew ArgumentNullException("geometryFactory");
						}

						_filename = filename;
						_geometryFactory = geometryFactory;

						// read header information. note, we open the file, read the header information and then
						// close the file. This means the file is not opened again until GetEnumerator() is requested.
						// For each call to GetEnumerator() a new BinaryReader is created.
						FileStream ^stream = gcnew FileStream(filename, System::IO::FileMode::Open, FileAccess::Read, FileShare::Read);
						BigEndianBinaryReader ^shpBinaryReader = gcnew BigEndianBinaryReader(stream);
						_mainHeader = gcnew ShapefileHeader(shpBinaryReader);
						shpBinaryReader->Close();
					}

					ShapeReader::ShapeReader(String ^filename) : ShapeReader(filename, gcnew GeometryFactory())
					{
					}

					ShapefileHeader ^ShapeReader::Header::get()
					{
						return _mainHeader;
					}

					IGeometryCollection ^ShapeReader::ReadAll()
					{
						ArrayList ^list = gcnew ArrayList();
						ShapeGeometryTypes ^type = _mainHeader->ShapeType;
						ShapeHandler ^handler = Shapefile::GetShapeHandler(type);
						if (handler == nullptr)
						{
							throw gcnew NotSupportedException("Unsupported shape type:" + type);
						}

						int i = 0;
						for each (Geometry ^geometry in this)
						{
							list->Add(geometry);
							i++;
						}

						array<IGeometry^> ^geomArray = GeometryFactory::ToGeometryArray(list);
						return _geometryFactory->CreateGeometryCollection(geomArray);
					}

					IEnumerator ^ShapeReader::GetEnumerator()
					{
						return gcnew ShapefileEnumerator(this);
					}
				}
			}
		}
	}
}
