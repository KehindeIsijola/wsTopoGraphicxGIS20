using namespace System;

	/// <summary>
	/// OleDb provider for shapefile converter
	/// </summary>
	public ref class OleDbProvider : IDataProvider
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
		DbConnection ^CreateConnection(String ^dbName);
	};