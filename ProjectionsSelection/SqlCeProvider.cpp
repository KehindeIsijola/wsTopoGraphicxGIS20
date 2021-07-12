using namespace System;

#include "SqlCeProvider.h"

#if defined(SQL_SERVER_CE)
	using namespace System::Data::SqlServerCe;
#endif

#if defined(SQL_SERVER_CE)
DbParameter ^SqlCeProvider::CreateBinaryParameter()
{
	SqlCeParameter ^param = gcnew SqlCeParameter();
	param->SqlDbType = SqlDbType::VarBinary;
	return param;
}
#endif

#if defined(SQL_SERVER_CE)
DbCommand ^SqlCeProvider::CreateCommand()
{
	return gcnew SqlCeCommand();
}
#endif

#if defined(SQL_SERVER_CE)
DbConnection ^SqlCeProvider::CreateConnection()
{
	return gcnew SqlCeConnection();
}
#endif

#if defined(SQL_SERVER_CE)
DbDataAdapter ^SqlCeProvider::CreateDataAdapter()
{
	return gcnew SqlCeDataAdapter();
}
#endif

#if defined(SQL_SERVER_CE)
DbParameter ^SqlCeProvider::CreateParameter()
{
	return gcnew SqlCeParameter();
}
#endif

#if defined(SQL_SERVER_CE)
String ^SqlCeProvider::GetBinaryTypeName()
{
	return "image";
}
#endif

#if defined(SQL_SERVER_CE)
String ^SqlCeProvider::GetIntergerTypeName()
{
	return "integer";
}
#endif

#if defined(SQL_SERVER_CE)
String ^SqlCeProvider::GetDoubleTypeName()
{
	return "float";
}
#endif

#if defined(SQL_SERVER_CE)
String ^SqlCeProvider::GetStringTypeName([System::Runtime::InteropServices::Out] bool %fixedLength)
{
	fixedLength = true;
	return "nvarchar";
}
#endif

#if defined(SQL_SERVER_CE)
String ^SqlCeProvider::CreateConnectionString(String ^dbName)
{
	return "Data Source=" + dbName + ";Persist Security Info=False;";
}
#endif