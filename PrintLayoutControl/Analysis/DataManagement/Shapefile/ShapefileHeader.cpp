#include "ShapefileHeader.h"
#include "../BigEndianBinaryReader.h"
#include "ShapefileException.h"
#include "../BigEndianBinaryWriter.h"

using namespace System;
using namespace System::Diagnostics;
using namespace MapWindow::Geometries;
using namespace MapWindow::Analysis::DataManagement;
namespace MapWindow
{
	namespace Analysis
	{
		namespace DataManagement
		{
			namespace Shapefile
			{

				ShapefileHeader::ShapefileHeader(BigEndianBinaryReader ^shpBinaryReader)
				{
					if (shpBinaryReader == nullptr)
					{
						throw gcnew ArgumentNullException("shpBinaryReader");
					}

					_fileCode = shpBinaryReader->ReadInt32BE();
					if (_fileCode != Shapefile::ShapefileId)
					{
						throw gcnew ShapefileException("The first four bytes of this file indicate this is not a shape file.");
					}

					// skip 5 unsed bytes
					shpBinaryReader->ReadInt32BE();
					shpBinaryReader->ReadInt32BE();
					shpBinaryReader->ReadInt32BE();
					shpBinaryReader->ReadInt32BE();
					shpBinaryReader->ReadInt32BE();

					_fileLength = shpBinaryReader->ReadInt32BE();

					_version = shpBinaryReader->ReadInt32();
					Debug::Assert(_version == 1000, "Shapefile version", String::Format("Expecting only one version (1000), but got {0}",_version));
					int shapeType = shpBinaryReader->ReadInt32();
					_shapeType = safe_cast<ShapeGeometryTypes^>(Enum::Parse(ShapeGeometryTypes::typeid, shapeType.ToString()));

					//read in and store the bounding box
					array<double> ^coords = gcnew array<double>(4);
					for (int i = 0; i < 4; i++)
					{
						coords[i] = shpBinaryReader->ReadDouble();
					}
					_bounds = gcnew Envelope(coords[0], coords[2], coords[1], coords[3]);

					// skip z and m bounding boxes.
					for (int i = 0; i < 4; i++)
					{
						shpBinaryReader->ReadDouble();
					}
				}

				ShapefileHeader::ShapefileHeader()
				{
				}

				IEnvelope ^ShapefileHeader::Bounds::get()
				{
					return _bounds;
				}

				void ShapefileHeader::Bounds::set(IEnvelope ^value)
				{
					_bounds = value;
				}

				ShapeGeometryTypes ^ShapefileHeader::ShapeType::get()
				{
					return _shapeType;
				}

				void ShapefileHeader::ShapeType::set(ShapeGeometryTypes ^value)
				{
					_shapeType = value;
				}

				int ShapefileHeader::Version::get()
				{
					return _version;
				}

				void ShapefileHeader::Version::set(int value)
				{
					_version = value;
				}

				int ShapefileHeader::FileLength::get()
				{
					return _fileLength;
				}

				void ShapefileHeader::FileLength::set(int value)
				{
					_fileLength = value;
				}

				void ShapefileHeader::Write(BigEndianBinaryWriter ^file)
				{
					if (file == nullptr)
					{
						throw gcnew ArgumentNullException("file");
					}
					if (_fileLength == -1)
					{
						throw gcnew InvalidOperationException("The header properties need to be set before writing the header record.");
					}
					int pos = 0;
					file->WriteIntBE(_fileCode);
					pos += 4;
					for (int i = 0; i < 5; i++)
					{
						file->WriteIntBE(0); //Skip unused part of header
						pos += 4;
					}
					file->WriteIntBE(_fileLength);
					pos += 4;
					file->Write(_version);
					pos += 4;

					file->Write(int::Parse(Enum::Format(ShapeGeometryTypes::typeid, _shapeType, "d")));

					pos += 4;
					// Write the bounding box
					file->Write(_bounds->Minimum.X);
					file->Write(_bounds->Minimum.Y);
					file->Write(_bounds->Maximum.X);
					file->Write(_bounds->Maximum.Y);
					pos += 8 * 4;

					// Skip remaining unused bytes
					for (int i = 0; i < 4; i++)
					{
						file->Write(0.0); // Skip unused part of header
						pos += 8;
					}
				}
			}
		}
	}
}
