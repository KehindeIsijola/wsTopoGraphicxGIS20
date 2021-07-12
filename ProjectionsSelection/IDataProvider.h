using namespace System;

	/// <summary>
	/// Holds coordinates of bounding box for selected coordinate system
	/// </summary>
		/// <summary>
	/// Custom provider interface
	/// </summary>
	public interface class IDataProvider
	{
		/// <summary>
		/// Returns connection object for specified provider. No setting of properties is expected.
		/// </summary>
		DbConnection ^CreateConnection();

		/// <summary>
		/// Returns connection object for specified provider. Sets the connection string based on the specified db name.
		/// </summary>
		DbConnection ^CreateConnection(String ^dbName);

		/// <summary>
		/// Returns command object for specified provider. No setting of properties is expected.
		/// </summary>
		DbCommand ^CreateCommand();

		/// <summary>
		/// Returns parameter for simple types: string, integer, double. No setting of properties is expected.
		/// </summary>
		DbParameter ^CreateParameter();

		/// <summary>
		/// Creates long binary parameter for geometry field. The type of parameter should be set according to provider.
		/// </summary>
		DbParameter ^CreateBinaryParameter();

		/// <summary>
		/// Returns data adapter object for specified provider. No setting of properties is expected.
		/// </summary>
		DbDataAdapter ^CreateDataAdapter();

		/// <summary>
		/// Name of the BLOB data type to use in SQL to store geometry
		/// </summary>
		String ^GetBinaryTypeName();

		/// <summary>
		/// Provides the name of the interger data type for SQL exression
		/// </summary>
		String ^GetIntergerTypeName();

		/// <summary>
		/// Provides the name of the double data type for SQL exression
		/// </summary>
		String ^GetDoubleTypeName();

		/// <summary>
		/// Provides the name of the string data type for SQL exression
		/// </summary>
		String ^GetStringTypeName([System::Runtime::InteropServices::Out] bool %fixedLength);

		/// <summary>
		/// Creates default connection string for specified database
		/// </summary>
		String ^CreateConnectionString(String ^dbName);
	};