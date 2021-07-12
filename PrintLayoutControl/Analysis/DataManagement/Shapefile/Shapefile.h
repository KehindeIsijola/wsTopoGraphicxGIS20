#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace DataManagement { namespace Shapefile { ref class ShapefileReader; } } } }

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Data;
using namespace System::Data::SqlClient;
using namespace System::Text;
using namespace System::Diagnostics;
using namespace System::IO;
using namespace MapWindow::Components;
using namespace MapWindow::Analysis::Logging;
using namespace MapWindow::Geometries;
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
				/// This contains shapefile related data management functions
				/// </summary>
				public ref class Shapefile sealed abstract
				{



					#pragma region Copy
					/// <summary>
					/// Copies a shapefile and all associated files.
					/// </summary>
					/// <param name="sourceShapefileName">Full path to the original shapefile (including .shp extension).</param>
					/// <param name="destShapefileName">Full path to where the copy should be saved (including .shp extension).</param>
					/// <returns>False if an error was encoutered, true otherwise.</returns>
					/// <exception cref="System.ArgumentNullException">The first parameter, oldShapefilePath, cannot be null.</exception>
					/// <exception cref="System.ArgumentNullException">The second parameter, newShapefilePath, cannot be null.</exception>
				public:
					static bool Copy(String ^sourceShapefileName, String ^destShapefileName);

					#pragma endregion

					#pragma region Delete

					/// <summary>
					/// Deletes shapefile and associated files (.shx, .dbf, .prj).
					/// </summary>
					/// <param name="ShapefilePath">Full path to shapefile, including .shp extension</param>
					static void Delete(String ^ShapefilePath);

					#pragma endregion

					/// <summary>
					/// Returns the appropriate class to convert a shaperecord to an OGIS geometry given the type of shape.
					/// </summary>
					/// <param name="type">The shapefile type.</param>
					/// <returns>An instance of the appropriate handler to convert the shape record to a Geometry object.</returns>
					static ShapeHandler ^GetShapeHandler(ShapeGeometryTypes ^type);

				internal:
					static constexpr int ShapefileId = 9994;
					static constexpr int Version = 1000;

					/// <summary>
					/// Given a geomtery object, returns the equilivent shape file type.
					/// </summary>
					/// <param name="geom">A Geometry object.</param>
					/// <returns>The equilivent for the geometry object.</returns>
				public:
					static ShapeGeometryTypes ^GetShapeType(IGeometry ^geom);

					/// <summary>
					/// Given a geomtery object, returns the equilivent shape file type.
					/// </summary>
					/// <param name="geom">A Geometry object.</param>
					/// <returns>The equilivent for the geometry object.</returns>
					static ShapeGeometryTypes ^GetShapeType(IBasicGeometry ^geom);



					/// <summary>
					/// Returns an ShapefileDataReader representing the data in a shapefile.
					/// </summary>
					/// <param name="filename">The filename (minus the . and extension) to read.</param>
					/// <param name="geometryFactory">The geometry factory to use when creating the objects.</param>
					/// <returns>An ShapefileDataReader representing the data in the shape file.</returns>
					static ShapefileReader ^CreateDataReader(String ^filename, GeometryFactory ^geometryFactory);

					/// <summary>
					/// Creates a DataTable representing the information in a shape file.
					/// </summary>
					/// <param name="filename">The filename (minus the . and extension) to read.</param>
					/// <param name="tableName">The name to give to the table.</param>
					/// <param name="geometryFactory">The geometry factory to use when creating the objects.</param>
					/// <returns>DataTable representing the data </returns>
					static DataTable ^CreateDataTable(String ^filename, String ^tableName, GeometryFactory ^geometryFactory);

					/// <summary>
					/// Imports a shapefile into a dababase table.
					/// </summary>
					/// <remarks>
					/// This method assumes a table has already been created in the database.
					/// Calling this method does not close the connection that is passed in.
					/// </remarks>
					/// <param name="filename"></param>
					/// <param name="connectionstring"></param>
					/// <param name="tableName"></param>
					/// <returns></returns>
					static int ImportShapefile(String ^filename, String ^connectionstring, String ^tableName);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="table"></param>
					/// <param name="deleteExisting"></param>
					/// <returns></returns>
				private:
					static String ^CreateDbTable(DataTable ^table, bool deleteExisting);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="type"></param>
					/// <param name="length"></param>
					/// <returns></returns>

					static String ^GetDbType(Type ^type, int length);
				};
			}
		}
	}
}
