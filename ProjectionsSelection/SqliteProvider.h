using namespace System;

	/// <summary>
	/// SQLite provider for shapefile conveter
	/// </summary>
	public ref class SqliteProvider : IDataProvider
	{
	public:
		DbConnection ^CreateConnection();
		DbCommand ^CreateCommand();
		DbParameter ^CreateParameter();
		DbParameter ^CreateBinaryParameter();
		DbDataAdapter ^CreateDataAdapter();
		String ^GetBinaryTypeName();
		String ^GetIntergerTypeName();
		String ^GetDoubleTypeName();
		String ^GetStringTypeName([System::Runtime::InteropServices::Out] bool %fixedLength);
		String ^CreateConnectionString(String ^dbName);
		DbConnection ^CreateConnection(String ^dbName);
	};