#pragma once

#include <string>
#include <vector>
#include <stdexcept>
#include <any>
#include "exceptionhelper.h"
#include "stringhelper.h"
#include "floating_point_to_integer.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Data { class IDataProvider; } }

// Shapefile data client
// Author: Sergei Leschinski
// Created: 14 august 2011

namespace MapWindow
{
	namespace Data
	{

		/// <summary>
		/// Database types with predefined connection strings supported by converter
		/// </summary>
		enum class DatabaseType
		{
			MsAccess = 0,
			SqlServerCE = 1,
			SQLite = 2,
		};

		enum class InitStringType
		{
			DatabaseName = 0,
			ConnectionString = 1,
		};

		/// <summary>
		/// Provides means to save and load shapefiles to databases using ADO.NET
		/// </summary>
		class ShapefileDataClient
		{
	//		#region Declarations
			// index of geometry field
		private:
			static constexpr int FIELD_GEOMETRY = 0;

			// connection string
			std::wstring m_connectionString = L"";

			// custom provider
			IDataProvider *m_provider = nullptr;

			// connection object used by class
			DbConnection *m_connection = nullptr;


			// callback to report progress
			MapWinGIS::ICallback *m_callback = nullptr;

			// callback for individual operations        
			bool m_showCallback = false;

	//		#endregion

	//		#region Constructor
			/// <summary>
			/// Creates a new instance of the DataConverter class based on database name
			/// </summary>
			/// <param name="provider"></param>
			/// <param name="databaseName"></param>
		public:
			virtual ~ShapefileDataClient()
			{
				delete m_provider;
				delete m_connection;
				delete m_callback;
			}

			ShapefileDataClient(const std::wstring &databaseName);


			/// <summary>
			/// Creates a new instance of the DataConverter class based on database name
			/// </summary>
			/// <param name="provider"></param>
			/// <param name="databaseName"></param>
			ShapefileDataClient(IDataProvider *provider, const std::wstring &connectionString, InitStringType stringType);

		private:
//C# TO C++ CONVERTER WARNING: Unlike C#, there is no automatic call to this finalizer method in native C++:
			void Finalize();
	//		#endregion

	//		#region Properties
			/// <summary>
			///  Gets or sets callback to report the process of the operation where it is applicable
			/// </summary>
		public:
			MapWinGIS::ICallback *getCallback() const;
			void setCallback(MapWinGIS::ICallback *value);

			/// <summary>
			/// Whether callback for individual operations is needed
			/// </summary>
			bool getShowCallback() const;
			void setShowCallback(bool value);

			/// <summary>
			/// Gets connection associated with the object
			/// </summary>
			DbConnection *getConnection() const;

	//		#endregion

	//		#region Connection
			/// <summary>
			/// Opens connection. Use this methods if you won't to perform several operations
			/// without closing connection. Without it new connection will be opened for each operation.
			/// </summary>
			/// <returns>Returns true on success.</returns>
			bool OpenConnection();

			/// <summary>
			/// Closes underlying connection
			/// </summary>
			void CloseConnection();

			/// <summary>
			/// Checks whether connection was created
			/// </summary>
		private:
			void CheckConnection();
	//		#endregion

	//		#region Save Shapefile
			/// <summary>
			/// Save shapefile in the specified database. It calls CreateTable and InsertShapes internally.
			/// </summary>
			/// <param name="sf">Shapfile object to save into database</param>
			/// <param name="tableName">The table name to save shapefile into. The new table will be created. 
			/// If table with such name exists it will be rewritten.</param>
		public:
			bool SaveShapefile(MapWinGIS::Shapefile *sf, const std::wstring &tableName, bool overwrite);
	//		#endregion

	//		#region Create and Delete table
			/// <summary>
			/// Creates a table based upon fileds of specified shapefile
			/// </summary>
			bool CreateTable(MapWinGIS::Shapefile *sf, const std::wstring &tableName);

			/// <summary>
			/// Deletes table with the given name
			/// </summary>
			bool DeleteTable(const std::wstring &tableName);
	//		#endregion

	//		#region Insert shapes
			/// <summary>
			/// Inserts shapes in the specified table.
			/// </summary>
			/// <returns>Number of inserted shapes. -1 if the table doesn't exist.</returns>
			int InsertShapes(MapWinGIS::Shapefile *sf, const std::wstring &tableName, bool selectedOnly);

			/// <summary>
			/// Inserts shapes with the given indices in the specified table.
			/// </summary>
			/// <returns>Number of inserted shapes. -1 if the table doesn't exist.</returns>
			int InsertShapes(MapWinGIS::Shapefile *sf, const std::wstring &tableName, std::vector<int> &indices);
	//		#endregion 

	//		#region Update shapes
			/// <summary>
			/// Updates data in the table. 
			/// For successful update mwShapeId field must be present in both shapefile and table.
			/// It's expected that this field ha unique values.
			/// This function won't add shapes that are missing in the table and won't delete any shapes.
			/// </summary>
			/// <returns>Number of updated shapes</returns>
			int UpdateShapes(MapWinGIS::Shapefile *sf, const std::wstring &tableName, bool selectedOnly);

			/// <summary>
			/// Updates data in the table for shapes with specific indices. 
			/// For successful update mwShapeId field must be present in both shapefile and table.
			/// It's expected that this field ha unique values.
			/// This function won't add shapes that are missing in the table and won't delete any shapes.
			/// </summary>
			/// <returns>Number of updated shapes</returns>
			int UpdateShapes(MapWinGIS::Shapefile *sf, const std::wstring &tableName, std::vector<int> &indices);
	//		#endregion

	//		#region Load shapefile
			/// <summary>
			/// Creates shapefile and fill it with data from the specified table or sql query
			/// </summary>
			/// <param name="sql">Table name, stored procedure name or sql selection query</param>
			/// <param name="commandType">Command type. Specifies the content of sql parameter.</param>
			/// <returns>Reference of the created shapefile on success and null otherwise.</returns>
			MapWinGIS::Shapefile *LoadShapefile(const std::wstring &sql, System::Data::CommandType commandType);

			/// <summary>
			/// Creates shapefile from specified database table.
			/// Geometry or GeometryText columns are expected
			/// </summary>
		private:
			MapWinGIS::Shapefile *LoadShapefile(const std::wstring &sql);
	//		#endregion

	//		#region Utility
			/// <summary>
			/// Returns the list of tables which hold geometry
			/// </summary>
			/// <returns>List of table names</returns>
		public:
			std::vector<std::wstring> GetSpatialTables();

			/// <summary>
			/// Returns indices of shapes to be passed to insert or update routine
			/// </summary>
		private:
			std::vector<int> GetShapefileIndices(MapWinGIS::Shapefile *sf, bool selectedOnly);



			/// <summary>
			/// Creates connection for default database types
			/// </summary>
		public:
			static std::wstring CreateConnectionString(DatabaseType dbType, const std::wstring &filename);

			/// <summary>
			/// Creates command of the specified type
			/// </summary>
		private:
			DbCommand *CreateCommand();

			/// <summary>
			/// Create parameter
			/// </summary>
			DbParameter *CreateParameter();

			/// <summary>
			/// Creates adapter
			/// </summary>
			DbDataAdapter *CreateAdapter();

			/// <summary>
			/// Create binary parameter for geometry field
			/// </summary>
			DbParameter *CreateBinaryParameter();
	//		#endregion
		};
	}
}
