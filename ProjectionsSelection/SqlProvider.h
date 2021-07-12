using namespace System;

 #if defined(SQL_SERVER)

	using namespace System::Data::SqlClient;

	/// <summary>
	/// Sql provider for shapefile converter
	/// </summary>
	public ref class SqlProvider : IDataProvider
	{
	public:
		DbConnection ^CreateConnection();
		DbCommand ^CreateCommand();
		DbParameter ^CreateParameter();
		DbDataAdapter ^CreateDataAdapter();
		DbParameter ^CreateBinaryParameter();
		String ^GetBinaryTypeName();
		String ^GetIntergerTypeName();
		String ^GetDoubleTypeName();
		String ^GetStringTypeName([System::Runtime::InteropServices::Out] bool %fixedLength);
		String ^CreateConnectionString(String ^dbName);
	};
#endif