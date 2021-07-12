using namespace System;

 #if defined(SQL_SERVER_CE)
	using namespace System::Data::SqlServerCe;

	/// <summary>
	/// Imlementation of IDataProvider interface for SQL Server compact edition
	/// </summary>
	public ref class SqlCeProvider : MapWindow::Data->IDataProvider
	{
	public:
		DbParameter ^CreateBinaryParameter();
		DbCommand ^CreateCommand();
		DbConnection ^CreateConnection();
		DbDataAdapter ^CreateDataAdapter();
		DbParameter ^CreateParameter();
		String ^GetBinaryTypeName();
		String ^GetIntergerTypeName();
		String ^GetDoubleTypeName();
		String ^GetStringTypeName([System::Runtime::InteropServices::Out] bool %fixedLength);
		String ^CreateConnectionString(String ^dbName);
	};