#pragma once

#include <string>

// Data provider
// Author: Sergei Leschinski
// Created: 06 september 2011

//#define SQL_SERVER_CE  // sql server ce provider is included (appropriate reference should be added to the project)
//#define SQL_SERVER     // sql server provider is included (appropriate reference should be added to the project)
#define SQLITE_PROVIDER // sql server provider is included (appropriate reference should be added to the project)

namespace MapWindow
{
	namespace Data
	{

		#if defined(SQLITE_PROVIDER)
		#endif

		#if defined(SQL_SERVER)
		#endif

		#if defined(SQL_SERVER_CE)
		#endif

	//	#region Interface
		/// <summary>
		/// Custom provider interface
		/// </summary>
		class IDataProvider
		{
			/// <summary>
			/// Returns connection object for specified provider. No setting of properties is expected.
			/// </summary>
		public:
			virtual DbConnection *CreateConnection() = 0;

			/// <summary>
			/// Returns connection object for specified provider. Sets the connection string based on the specified db name.
			/// </summary>
			virtual DbConnection *CreateConnection(const std::wstring &dbName) = 0;

			/// <summary>
			/// Returns command object for specified provider. No setting of properties is expected.
			/// </summary>
			virtual DbCommand *CreateCommand() = 0;

			/// <summary>
			/// Returns parameter for simple types: string, integer, double. No setting of properties is expected.
			/// </summary>
			virtual DbParameter *CreateParameter() = 0;

			/// <summary>
			/// Creates long binary parameter for geometry field. The type of parameter should be set according to provider.
			/// </summary>
			virtual DbParameter *CreateBinaryParameter() = 0;

			/// <summary>
			/// Returns data adapter object for specified provider. No setting of properties is expected.
			/// </summary>
			virtual DbDataAdapter *CreateDataAdapter() = 0;

			/// <summary>
			/// Name of the BLOB data type to use in SQL to store geometry
			/// </summary>
			virtual std::wstring GetBinaryTypeName() = 0;

			/// <summary>
			/// Provides the name of the interger data type for SQL exression
			/// </summary>
			virtual std::wstring GetIntergerTypeName() = 0;

			/// <summary>
			/// Provides the name of the double data type for SQL exression
			/// </summary>
			virtual std::wstring GetDoubleTypeName() = 0;

			/// <summary>
			/// Provides the name of the string data type for SQL exression
			/// </summary>
			virtual std::wstring GetStringTypeName(bool &fixedLength) = 0;

			/// <summary>
			/// Creates default connection string for specified database
			/// </summary>
			virtual std::wstring CreateConnectionString(const std::wstring &dbName) = 0;
		};
	//	#endregion

	//	#region SqLite provider
	#if defined(SQLITE_PROVIDER)
		/// <summary>
		/// SQLite provider for shapefile conveter
		/// </summary>
		class SQLiteProvider : public IDataProvider
		{
		public:
			DbConnection *CreateConnection() override;
			DbCommand *CreateCommand() override;
			DbParameter *CreateParameter() override;
			DbParameter *CreateBinaryParameter() override;
			DbDataAdapter *CreateDataAdapter() override;
			std::wstring GetBinaryTypeName() override;
			std::wstring GetIntergerTypeName() override;
			std::wstring GetDoubleTypeName() override;
			std::wstring GetStringTypeName(bool &fixedLength) override;
			std::wstring CreateConnectionString(const std::wstring &dbName) override;
			DbConnection *CreateConnection(const std::wstring &dbName) override;
		};
		#endif
	//	#endregion

	//	#region OleDb provider
		/// <summary>
		/// OleDb provider for shapefile converter
		/// </summary>
		class OleDbProvider : public IDataProvider
		{
		public:
			DbConnection *CreateConnection() override;
			DbCommand *CreateCommand() override;
			DbParameter *CreateParameter() override;
			DbDataAdapter *CreateDataAdapter() override;
			DbParameter *CreateBinaryParameter() override;
			std::wstring GetBinaryTypeName() override;
			std::wstring GetIntergerTypeName() override;
			std::wstring GetDoubleTypeName() override;
			std::wstring GetStringTypeName(bool &fixedLength) override;
			std::wstring CreateConnectionString(const std::wstring &dbName) override;
			DbConnection *CreateConnection(const std::wstring &dbName) override;
		};
	//	#endregion

	//	#region Sql Server CE provider
		#if defined(SQL_SERVER_CE)
		/// <summary>
		/// Imlementation of IDataProvider interface for SQL Server compact edition
		/// </summary>
		class SqlCeProvider : public MapWindow::Data::IDataProvider
		{
		public:
			DbParameter *CreateBinaryParameter() override;
			DbCommand *CreateCommand() override;
			DbConnection *CreateConnection() override;
			DbDataAdapter *CreateDataAdapter() override;
			DbParameter *CreateParameter() override;
			std::wstring GetBinaryTypeName() override;
			std::wstring GetIntergerTypeName() override;
			std::wstring GetDoubleTypeName() override;
			std::wstring GetStringTypeName(bool &fixedLength) override;
			std::wstring CreateConnectionString(const std::wstring &dbName) override;
		};
	#endif
	//	#endregion

	//	#region SQL Server provider
	#if defined(SQL_SERVER)
		/// <summary>
		/// Sql provider for shapefile converter
		/// </summary>
		class SqlProvider : public IDataProvider
		{
		public:
			DbConnection *CreateConnection() override;
			DbCommand *CreateCommand() override;
			DbParameter *CreateParameter() override;
			DbDataAdapter *CreateDataAdapter() override;
			DbParameter *CreateBinaryParameter() override;
			std::wstring GetBinaryTypeName() override;
			std::wstring GetIntergerTypeName() override;
			std::wstring GetDoubleTypeName() override;
			std::wstring GetStringTypeName(bool &fixedLength) override;
			std::wstring CreateConnectionString(const std::wstring &dbName) override;
		};
		#endif
	//	#endregion
	}
}
