#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace DataManagement { namespace Shapefile { namespace Shape { ref class ShapeHandler; } } } } }
namespace MapWindow { namespace Analysis { namespace DataManagement { ref class BigEndianBinaryReader; } } }
namespace MapWindow { namespace Analysis { namespace DataManagement { namespace Shapefile { ref class ShapefileHeader; } } } }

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
					/// <summary>
					/// This class represnts an ESRI Shapefile.
					/// It only returns the 
					/// </summary>
					public ref class ShapeReader : IEnumerable
					{
						/// <summary>
						/// Summary description for ShapefileEnumerator.
						/// </summary>
					private:
						ref class ShapefileEnumerator : IEnumerator
						{
						private:
							ShapeReader ^_parent;
							IGeometry ^_geometry;
							ShapeHandler ^_handler;
							BigEndianBinaryReader ^_shpBinaryReader = nullptr;

							/// <summary>
							/// Initializes a new instance of the ShapefileEnumerator class.
							/// </summary>
							/// <param name="shapefile"></param>
						public:
							ShapefileEnumerator(ShapeReader ^shapefile);

							/// <summary>
							/// 
							/// </summary>
							virtual void Reset() sealed;

							/// <summary>
							/// 
							/// </summary>
							/// <returns></returns>
							virtual bool MoveNext() sealed;

							/// <summary>
							/// 
							/// </summary>
							property Object ^Current
							{
								virtual Object ^get() sealed;
							}
						};

					private:
						ShapefileHeader ^_mainHeader = nullptr;
						GeometryFactory ^_geometryFactory = nullptr;
						String ^_filename;

						/// <summary>
						/// Initializes a new instance of the Shapefile class with the given parameters.
						/// </summary>
						/// <param name="filename">The filename of the shape file to read (with .shp).</param>
						/// <param name="geometryFactory">The GeometryFactory to use when creating Geometry objects.</param>
					public:
						ShapeReader(String ^filename, GeometryFactory ^geometryFactory);

						/// <summary>
						/// Initializes a new instance of the Shapefile class with the given parameter 
						/// and a standard GeometryFactory.
						/// </summary>
						/// <param name="filename">The filename of the shape file to read (with .shp).</param>        
						ShapeReader(String ^filename);

						/// <summary>
						/// Gets the bounds of the shape file.
						/// </summary>
						property ShapefileHeader ^Header
						{
							ShapefileHeader ^get();
						}

						/// <summary>
						/// Reads the shapefile and returns a GeometryCollection representing all the records in the shapefile.
						/// </summary>
						/// <returns>GeometryCollection representing every record in the shapefile.</returns>
						IGeometryCollection ^ReadAll();

						/// <summary>
						/// 
						/// </summary>
						/// <returns></returns>
						virtual IEnumerator ^GetEnumerator() sealed;
					};
				}
			}
		}
	}
}
