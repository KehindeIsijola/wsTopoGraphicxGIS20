#include "DataProvider.h"

namespace MapWindow
{
	namespace Data
	{
#if defined(SQLITE_PROVIDER)
#endif
#if defined(SQLITE_PROVIDER)
#endif
#if defined(SQL_SERVER)
#endif
#if defined(SQL_SERVER_CE)
#endif

#if defined(SQLITE_PROVIDER)
		DbConnection *SQLiteProvider::CreateConnection()
		{
			return new SQLiteConnection();
		}
#endif

#if defined(SQLITE_PROVIDER)
		DbCommand *SQLiteProvider::CreateCommand()
		{
			return new SQLiteCommand();
		}
#endif

#if defined(SQLITE_PROVIDER)
		DbParameter *SQLiteProvider::CreateParameter()
		{
			return new SQLiteParameter();
		}
#endif

#if defined(SQLITE_PROVIDER)
		DbParameter *SQLiteProvider::CreateBinaryParameter()
		{
			SQLiteParameter *param = new SQLiteParameter();
			param->DbType = DbType::Object;
			return param;
		}
#endif

#if defined(SQLITE_PROVIDER)
		DbDataAdapter *SQLiteProvider::CreateDataAdapter()
		{
			return new SQLiteDataAdapter();
		}
#endif

#if defined(SQLITE_PROVIDER)
		std::wstring SQLiteProvider::GetBinaryTypeName()
		{
			return L"BLOB";
		}
#endif

#if defined(SQLITE_PROVIDER)
		std::wstring SQLiteProvider::GetIntergerTypeName()
		{
			return L"INTEGER";
		}
#endif

#if defined(SQLITE_PROVIDER)
		std::wstring SQLiteProvider::GetDoubleTypeName()
		{
			return L"REAL";
		}
#endif

#if defined(SQLITE_PROVIDER)
		std::wstring SQLiteProvider::GetStringTypeName(bool &fixedLength)
		{
			fixedLength = false;
			return L"TEXT";
		}
#endif

#if defined(SQLITE_PROVIDER)
		std::wstring SQLiteProvider::CreateConnectionString(const std::wstring &dbName)
		{
			return L"Data Source = " + dbName + L"; Version = 3;";
		}
#endif

#if defined(SQLITE_PROVIDER)
		DbConnection *SQLiteProvider::CreateConnection(const std::wstring &dbName)
		{
			DbConnection *conn = this->CreateConnection();
			conn->ConnectionString = this->CreateConnectionString(dbName);
			return conn;
		}
#endif

		DbConnection *OleDbProvider::CreateConnection()
		{
			return new OleDbConnection();
		}

		DbCommand *OleDbProvider::CreateCommand()
		{
			return new OleDbCommand();
		}

		DbParameter *OleDbProvider::CreateParameter()
		{
			return new OleDbParameter();
		}

		DbDataAdapter *OleDbProvider::CreateDataAdapter()
		{
			return new OleDbDataAdapter();
		}

		DbParameter *OleDbProvider::CreateBinaryParameter()
		{
			OleDbParameter *param = new OleDbParameter();
			param->OleDbType = OleDbType::LongVarBinary;
			return param;
		}

		std::wstring OleDbProvider::GetBinaryTypeName()
		{
			return L"longbinary";
		}

		std::wstring OleDbProvider::GetIntergerTypeName()
		{
			return L"integer";
		}

		std::wstring OleDbProvider::GetDoubleTypeName()
		{
			return L"double";
		}

		std::wstring OleDbProvider::GetStringTypeName(bool &fixedLength)
		{
			fixedLength = true;
			return L"char";
		}

		std::wstring OleDbProvider::CreateConnectionString(const std::wstring &dbName)
		{
			return L"Provider=Microsoft.Jet.OLEDB.4.0;Data Source=" + dbName + L";User Id=admin;Password=;";
		}

		DbConnection *OleDbProvider::CreateConnection(const std::wstring &dbName)
		{
			DbConnection *conn = this->CreateConnection();
			conn->ConnectionString = this->CreateConnectionString(dbName);
			return conn;
		}

#if defined(SQL_SERVER_CE)
		DbParameter *SqlCeProvider::CreateBinaryParameter()
		{
			SqlCeParameter *param = new SqlCeParameter();
			param->SqlDbType = SqlDbType::VarBinary;
			return param;
		}
#endif

#if defined(SQL_SERVER_CE)
		DbCommand *SqlCeProvider::CreateCommand()
		{
			return new SqlCeCommand();
		}
#endif

#if defined(SQL_SERVER_CE)
		DbConnection *SqlCeProvider::CreateConnection()
		{
			return new SqlCeConnection();
		}
#endif

#if defined(SQL_SERVER_CE)
		DbDataAdapter *SqlCeProvider::CreateDataAdapter()
		{
			return new SqlCeDataAdapter();
		}
#endif

#if defined(SQL_SERVER_CE)
		DbParameter *SqlCeProvider::CreateParameter()
		{
			return new SqlCeParameter();
		}
#endif

#if defined(SQL_SERVER_CE)
		std::wstring SqlCeProvider::GetBinaryTypeName()
		{
			return L"image";
		}
#endif

#if defined(SQL_SERVER_CE)
		std::wstring SqlCeProvider::GetIntergerTypeName()
		{
			return L"integer";
		}
#endif

#if defined(SQL_SERVER_CE)
		std::wstring SqlCeProvider::GetDoubleTypeName()
		{
			return L"float";
		}
#endif

#if defined(SQL_SERVER_CE)
		std::wstring SqlCeProvider::GetStringTypeName(bool &fixedLength)
		{
			fixedLength = true;
			return L"nvarchar";
		}
#endif

#if defined(SQL_SERVER_CE)
		std::wstring SqlCeProvider::CreateConnectionString(const std::wstring &dbName)
		{
			return L"Data Source=" + dbName + L";Persist Security Info=False;";
		}
#endif

#if defined(SQL_SERVER)
		DbConnection *SqlProvider::CreateConnection()
		{
			return new SqlConnection();
		}
#endif

#if defined(SQL_SERVER)
		DbCommand *SqlProvider::CreateCommand()
		{
			return new SqlCommand();
		}
#endif

#if defined(SQL_SERVER)
		DbParameter *SqlProvider::CreateParameter()
		{
			return new SqlParameter();
		}
#endif

#if defined(SQL_SERVER)
		DbDataAdapter *SqlProvider::CreateDataAdapter()
		{
			return new SqlDataAdapter();
		}
#endif

#if defined(SQL_SERVER)
		DbParameter *SqlProvider::CreateBinaryParameter()
		{
			SqlParameter *param = new SqlParameter();
			param->SqlDbType = SqlDbType::VarBinary;
			return param;
		}
#endif

#if defined(SQL_SERVER)
		std::wstring SqlProvider::GetBinaryTypeName()
		{
			return L"varbinary(max)";
		}
#endif

#if defined(SQL_SERVER)
		std::wstring SqlProvider::GetIntergerTypeName()
		{
			return L"integer";
		}
#endif

#if defined(SQL_SERVER)
		std::wstring SqlProvider::GetDoubleTypeName()
		{
			return L"float";
		}
#endif

#if defined(SQL_SERVER)
		std::wstring SqlProvider::GetStringTypeName(bool &fixedLength)
		{
			fixedLength = true;
			return L"nvarchar";
		}
#endif

#if defined(SQL_SERVER)
		std::wstring SqlProvider::CreateConnectionString(const std::wstring &dbName)
		{
			return L"Data Source=" + dbName + L";Persist Security Info=False;";
		}
#endif
	}
}
