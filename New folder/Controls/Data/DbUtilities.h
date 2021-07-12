#pragma once

#include <string>
#include <vector>
#include <stdexcept>
#include "stringhelper.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Data { class IDataProvider; } }

#define DEBUG_VERSION

namespace MapWindow
{
	namespace Data
	{

		/// <summary>
		/// Provides minimal information about table 
		/// </summary>
		class TableInfo
		{
		public:
			std::wstring Name;
			std::vector<std::wstring> Fields;

			TableInfo(const std::wstring &name);
		};

		class DbUtilities
		{
	//		#region Test connection
			/// <summary>
			/// Tests connection to the selected database
			/// </summary>
		public:
			static bool TestConnection(const std::wstring &dbName, bool silentMode);
	//		#endregion

	//		#region Provider
			/// <summary>
			/// Gets data provider according to the selected database
			/// </summary>
			static IDataProvider *GetDataProvider(const std::wstring &dbName);
	//		#endregion

	//		#region Tables

			/// <summary>
			/// Checks whether table with specified name exists in the database
			/// </summary>
			static bool TableExists(DbConnection *connection, const std::wstring &tblName);

			/// <summary>
			/// Gets list of tables from the source
			/// </summary>
			static std::vector<TableInfo*> GetTableList(DbConnection *connection);

			/// <summary>
			/// Dumps the content of the given table to the output window
			/// </summary>
			static void DumpDataTable(DataTable *dt);
	//		#endregion

	//		#region Columns
			/// <summary>
			/// Checks whether a column with given name exists in the given table
			/// </summary>
			static bool ColumnExists(DbConnection *connection, const std::wstring &tableName, const std::wstring &columnName);

			/// <summary>
			/// Gets the list of tables which have a field with a given name and type
			/// </summary>
			/// <param name="connection">Opened database connection</param>
			/// <param name="filedName">The name of filed to restrict to</param>
			/// <param name="dataType">The name of filed to restrict to</param>
			/// <returns>List of table names</returns>
			static std::vector<std::wstring> GetTablesByField(DbConnection *connection, const std::wstring &fieldName, const std::wstring &dataType);

			/// <summary>
			/// Dumps data schema to specified writer
			/// </summary>
			/// <param name="connection"></param>
			/// <param name="writer"></param>
			static void DumpDataSchema(DbConnection *connection, StreamWriter *writer);

			/// <summary>
			/// Dumps all the schemas in the datasource
			/// </summary>
			static void DumpDataSchema(DbConnection *connection);

	//		#endregion
		};
	}
}
