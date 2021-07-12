#pragma once

#include "Shapefile.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace DataManagement { ref class BigEndianBinaryReader; } } }
namespace MapWindow { namespace Analysis { namespace DataManagement { ref class BigEndianBinaryWriter; } } }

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
				/// <summary>
				/// Class that represents a shape file header record.
				/// </summary>
				public ref class ShapefileHeader
				{
				private:
					int _fileCode = Shapefile::ShapefileId;
					int _fileLength = -1;
					int _version = 1000;
					ShapeGeometryTypes ^_shapeType = ShapeGeometryTypes::NullShape;
					IEnvelope ^_bounds;

					/// <summary>
					/// Initializes a new instance of the ShapefileHeader class with values read in from the stream.
					/// </summary>
					/// <remarks>Reads the header information from the stream.</remarks>
					/// <param name="shpBinaryReader">BigEndianBinaryReader stream to the shapefile.</param>
				public:
					ShapefileHeader(BigEndianBinaryReader ^shpBinaryReader);

					/// <summary>
					/// Initializes a new instance of the ShapefileHeader class.
					/// </summary>
					ShapefileHeader();

					/// <summary>
					/// Gets and sets the bounds of the shape file.
					/// </summary>
					property IEnvelope ^Bounds
					{
						IEnvelope ^get();
						void set(IEnvelope ^value);
					}

					/// <summary>
					/// Gets and sets the shape file type i.e. polygon, point etc...
					/// </summary>
					property ShapeGeometryTypes ^ShapeType
					{
						ShapeGeometryTypes ^get();
						void set(ShapeGeometryTypes ^value);
					}

					/// <summary>
					/// Gets and sets the shapefile version.
					/// </summary>
					property int Version
					{
						int get();
						void set(int value);
					}

					/// <summary>
					/// Gets and sets the length of the shape file in words.
					/// </summary>
					property int FileLength
					{
						int get();
						void set(int value);
					}

					/// <summary>
					/// Writes a shapefile header to the given stream;
					/// </summary>
					/// <param name="file">The binary writer to use.</param>
					void Write(BigEndianBinaryWriter ^file);
				};
			}
		}
	}
}
