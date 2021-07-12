using namespace System;

#include "SqliteProvider.h"

DbConnection ^SqliteProvider::CreateConnection()
{
	return gcnew SQLiteConnection();
}

DbCommand ^SqliteProvider::CreateCommand()
{
	return gcnew SQLiteCommand();
}

DbParameter ^SqliteProvider::CreateParameter()
{
	return gcnew SQLiteParameter();
}

DbParameter ^SqliteProvider::CreateBinaryParameter()
{
	SQLiteParameter ^param = gcnew SQLiteParameter();
	param->DbType = DbType::Object;
	return param;
}

DbDataAdapter ^SqliteProvider::CreateDataAdapter()
{
	return gcnew SQLiteDataAdapter();
}

String ^SqliteProvider::GetBinaryTypeName()
{
	return "BLOB";
}

String ^SqliteProvider::GetIntergerTypeName()
{
	return "INTEGER";
}

String ^SqliteProvider::GetDoubleTypeName()
{
	return "REAL";
}

String ^SqliteProvider::GetStringTypeName([System::Runtime::InteropServices::Out] bool %fixedLength)
{
	fixedLength = false;
	return "TEXT";
}

String ^SqliteProvider::CreateConnectionString(String ^dbName)
{
	return "Data Source = " + dbName + "; Version = 3;";
}

DbConnection ^SqliteProvider::CreateConnection(String ^dbName)
{
	DbConnection ^conn = this->CreateConnection();
	conn->ConnectionString = this->CreateConnectionString(dbName);
	return conn;
}