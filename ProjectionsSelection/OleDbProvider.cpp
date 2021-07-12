using namespace System;

#include "OleDbProvider.h"

DbConnection ^OleDbProvider::CreateConnection()
{
	return gcnew OleDbConnection();
}

DbCommand ^OleDbProvider::CreateCommand()
{
	return gcnew OleDbCommand();
}

DbParameter ^OleDbProvider::CreateParameter()
{
	return gcnew OleDbParameter();
}

DbDataAdapter ^OleDbProvider::CreateDataAdapter()
{
	return gcnew OleDbDataAdapter();
}

DbParameter ^OleDbProvider::CreateBinaryParameter()
{
	OleDbParameter ^param = gcnew OleDbParameter();
	param->OleDbType = OleDbType::LongVarBinary;
	return param;
}

String ^OleDbProvider::GetBinaryTypeName()
{
	return "longbinary";
}

String ^OleDbProvider::GetIntergerTypeName()
{
	return "integer";
}

String ^OleDbProvider::GetDoubleTypeName()
{
	return "double";
}

String ^OleDbProvider::GetStringTypeName([System::Runtime::InteropServices::Out] bool %fixedLength)
{
	fixedLength = true;
	return "char";
}

String ^OleDbProvider::CreateConnectionString(String ^dbName)
{
	return "Provider=Microsoft.Jet.OLEDB.4.0;Data Source=" + dbName + ";User Id=admin;Password=;";
}

DbConnection ^OleDbProvider::CreateConnection(String ^dbName)
{
	DbConnection ^conn = this->CreateConnection();
	conn->ConnectionString = this->CreateConnectionString(dbName);
	return conn;
}