#pragma once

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
				/// <summary>
				/// A simple test class for write a complete (shp, shx and dbf) shapefile structure.
				/// </summary>
				public ref class ShapefileWriter
				{
					#pragma region Static



					/// <summary>
					/// Gets the header from a dbf file.
					/// </summary>
					/// <param name="dbfFile">The DBF file.</param>
					/// <returns></returns>
				public:
					static dBaseHeader ^GetHeader(String ^dbfFile);

					#pragma endregion

				private:
					static constexpr int DoubleLength = 18;
					static constexpr int DoubleDecimals = 8;
					static constexpr int IntLength = 10;
					static constexpr int IntDecimals = 0;
					static constexpr int StringLength = 254;
					static constexpr int StringDecimals = 0;

					String ^shpFile = String::Empty;
					String ^shxFile = String::Empty;
					String ^dbfFile = String::Empty;

					ShapeWriter ^shapeWriter = nullptr;
					dBaseWriter ^dbaseWriter = nullptr;

					dBaseHeader ^header = nullptr;

					/// <summary>
					/// Gets or sets the header of the shapefile.
					/// </summary>
					/// <value>The header.</value>
				public:
					property dBaseHeader ^Header
					{
						dBaseHeader ^get();
						void set(dBaseHeader ^value);
					}

				private:
					GeometryFactory ^geometryFactory = nullptr;

					/// <summary>
					/// Gets or sets the geometry factory.
					/// </summary>
					/// <value>The geometry factory.</value>
				protected:
					property GeometryFactory ^GeometryFactory
					{
						virtual GeometryFactory ^get();
						virtual void set(GeometryFactory ^value);
					}

					/// <summary>
					/// Initializes a new instance of the <see cref="T:ShapefileDataWriter"/> class.
					/// </summary>
					/// <param name="fileName">Name of the file with or without any extension.</param>
				public:
					ShapefileWriter(String ^fileName);

					/// <summary>
					/// Initializes a new instance of the <see cref="T:ShapefileDataWriter"/> class.
					/// </summary>
					/// <param name="fileName">File path without any extension</param>
					/// <param name="geometryFactory"></param>
					ShapefileWriter(String ^fileName, GeometryFactory ^geometryFactory);

					/// <summary>
					/// Writes the specified feature collection.
					/// </summary>
					/// <param name="featurelayer">The feature collection.</param>
					virtual void Write(IFeatureSet ^featurelayer);
				};
			}
		}
	}
}
