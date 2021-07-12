using namespace System;

#include "SqlProvider.h"

#if defined(SQL_SERVER)
	using namespace System::Data::SqlClient;
#endif

#if defined(SQL_SERVER)
DbConnection ^SqlProvider::CreateConnection()
{
	return gcnew SqlConnection();
}
#endif

#if defined(SQL_SERVER)
DbCommand ^SqlProvider::CreateCommand()
{
	return gcnew SqlCommand();
}
#endif

#if defined(SQL_SERVER)
DbParameter ^SqlProvider::CreateParameter()
{
	return gcnew SqlParameter();
}
#endif

#if defined(SQL_SERVER)
DbDataAdapter ^SqlProvider::CreateDataAdapter()
{
	return gcnew SqlDataAdapter();
}
#endif

#if defined(SQL_SERVER)
DbParameter ^SqlProvider::CreateBinaryParameter()
{
	SqlParameter ^param = gcnew SqlParameter();
	param->SqlDbType = SqlDbType::VarBinary;
	return param;
}
#endif

#if defined(SQL_SERVER)
String ^SqlProvider::GetBinaryTypeName()
{
	return "varbinary(max)";
}
#endif

#if defined(SQL_SERVER)
String ^SqlProvider::GetIntergerTypeName()
{
	return "integer";
}
#endif

#if defined(SQL_SERVER)
String ^SqlProvider::GetDoubleTypeName()
{
	return "float";
}
#endif

#if defined(SQL_SERVER)
String ^SqlProvider::GetStringTypeName([System::Runtime::InteropServices::Out] bool %fixedLength)
{
	fixedLength = true;
	return "nvarchar";
}
#endif

#if defined(SQL_SERVER)
String ^SqlProvider::CreateConnectionString(String ^dbName)
{
	return "Data Source=" + dbName + ";Persist Security Info=False;";
}
#endif