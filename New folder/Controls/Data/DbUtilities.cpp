#include "DbUtilities.h"
#include "DataProvider.h"

namespace MapWindow
{
	namespace Data
	{

		TableInfo::TableInfo(const std::wstring &name)
		{
			Name = name;
		}

		bool DbUtilities::TestConnection(const std::wstring &dbName, bool silentMode)
		{
			IDataProvider *provider = DbUtilities::GetDataProvider(dbName);
			if (provider == nullptr)
			{
				return false;
			}

			bool result = false;
			DbConnection *conn = provider->CreateConnection(dbName);
			try
			{
				conn->Open();
				Application::DoEvents();

				if (conn->State == ConnectionState::Open)
				{
					if (!silentMode)
					{
						MessageBox::Show(L"Connection is successful.", L"MapWindow", MessageBoxButtons::OK, MessageBoxIcon::Information);
					}
					result = true;
				}
				else
				{
					if (!silentMode)
					{
						MessageBox::Show(L"Connection failed.", L"MapWindow", MessageBoxButtons::OK, MessageBoxIcon::Information);
					}
				}
			}
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to the exception 'finally' clause:
			finally
			{
				conn->Close();
			}
			return result;
		}

		IDataProvider *DbUtilities::GetDataProvider(const std::wstring &dbName)
		{
//C# TO C++ CONVERTER NOTE: The following 'switch' operated on a string variable and was converted to C++ 'if-else' logic:
//			switch (Path.GetExtension(dbName).ToLower())
//ORIGINAL LINE: case ".db":
			if (Path::GetExtension(dbName)->ToLower() == L".db" || Path::GetExtension(dbName)->ToLower() == L".db3")
			{
					return new SQLiteProvider();
			}
//ORIGINAL LINE: case ".mdb":
			else if (Path::GetExtension(dbName)->ToLower() == L".mdb" || Path::GetExtension(dbName)->ToLower() == L".accdb")
			{
					return new OleDbProvider();
			}
			else
			{
					MessageBox::Show(L"No valid database is selected.", L"MapWindow", MessageBoxButtons::OK, MessageBoxIcon::Information);
					return nullptr;
			}
		}

		bool DbUtilities::TableExists(DbConnection *connection, const std::wstring &tblName)
		{
			bool result = false;
			if (connection == nullptr)
			{
				return false;
			}

			try
			{
				// TODO: implement alternative methods for SQL Server CE (don't support GetSchema until 4.0 version)
				std::vector<std::wstring> restrictions(4);
				restrictions[2] = tblName;
				DataTable *dt = connection->GetSchema(L"Tables", restrictions);
				result = !(dt->Rows->Count == 0);
			}
			catch (const std::runtime_error &ex)
			{
				System::Diagnostics::Debug::Print(L"TableExists: " + ex.what());
				result = true; // assuming that it exists
			}
			return result;
		}

		std::vector<TableInfo*> DbUtilities::GetTableList(DbConnection *connection)
		{
			if (connection == nullptr || connection->State != ConnectionState::Open)
			{
				return nullptr;
			}

			std::vector<TableInfo*> list;

			try
			{
				DataTable *dt = connection->GetSchema(L"Tables");
				if (dt != nullptr)
				{
					//DbUtilities.DumpDataTable(dt);
					for (int i = 0; i < dt->Rows->Count; i++)
					{
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
						std::wstring name = dt->Rows[i][2].ToString();
						TableInfo tempVar(name);
						list.push_back(&tempVar);
					}
					dt->Clear();

					// retrieving information about fields
					dt = connection->GetSchema(L"Columns");
					int indexColumnName = dt->Columns->find(L"COLUMN_NAME");
					int indexTableName = dt->Columns->find(L"TABLE_NAME");

					if (indexColumnName >= 0 && indexTableName >= 0)
					{
						for (auto table : list)
						{
							for (auto row : dt->Rows)
							{
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
								if (table->Name == row[indexTableName].ToString())
								{
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
									table->Fields.push_back(row[indexColumnName].ToString());
								}
							}
						}
					}
					dt->Clear();
				}
			}
			catch (const std::runtime_error &ex)
			{
				Debug::Print(L"Error. GetTableList: " + ex.what());
				return nullptr;
			}
			return list;
		}

		void DbUtilities::DumpDataTable(DataTable *dt)
		{
			Debug::Print(L"\r\n" + L"Table contents: " + dt->TableName->ToUpper());
			std::wstring s = L"";
			for (auto column : dt->Columns)
			{
				s += column->ColumnName + L";\t";
			}
			Debug::Print(L"--------------------------------------------");
			Debug::Print(s);
			Debug::Print(L"--------------------------------------------");

			for (int i = 0; i < dt->Rows->Count; i++)
			{
				s = L"";
				for (auto column : dt->Columns)
				{
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
					s += dt->Rows[i][column].ToString() + L";\t";
				}
				Debug::Print(s);
			}
			Debug::Print(L"--------------------------------------------");
		}

		bool DbUtilities::ColumnExists(DbConnection *connection, const std::wstring &tableName, const std::wstring &columnName)
		{
			// extracting fields of the given table only
			std::vector<std::wstring> restrictions(3);
			restrictions[2] = tableName;

			DataTable *table = connection->GetSchema(L"Columns", restrictions);
			if (table != nullptr)
			{
				DbUtilities::DumpDataTable(table);

				int index = table->Columns->find(L"COLUMN_NAME");
				if (index >= 0)
				{
					for (auto row : table->Rows)
					{
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
						if (row[index].ToString()->ToLower() == StringHelper::toLower(columnName))
						{
							return true;
						}
					}
				}
			}
			return false;
		}

		std::vector<std::wstring> DbUtilities::GetTablesByField(DbConnection *connection, const std::wstring &fieldName, const std::wstring &dataType)
		{
			DbUtilities::DumpDataSchema(connection);

			std::vector<std::wstring> list;

			DataTable *table = connection->GetSchema(L"Columns");
			if (table != nullptr)
			{
				int indexColumnName = table->Columns->find(L"COLUMN_NAME");
				int indexDataType = table->Columns->find(L"DATA_TYPE");
				int indexTableName = table->Columns->find(L"TABLE_NAME");
				int size = table->Columns->Count;

				if (indexColumnName >= 0 && indexDataType >= 0 && indexTableName >= 0)
				{
					for (auto row : table->Rows)
					{
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
						if (row[indexColumnName].ToString() == fieldName && row[indexDataType].ToString() == dataType)
						{
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
							list.push_back(row[indexTableName].ToString());
						}
					}
				}
				table->Clear();
			}
			return list;
		}

		void DbUtilities::DumpDataSchema(DbConnection *connection, StreamWriter *writer)
		{
			std::wstring key = L"debug_key";
			if (writer != nullptr)
			{
				TextWriterTraceListener tempVar(writer->BaseStream, key);
				Debug::Listeners->Add(&tempVar);
			}

			DbUtilities::DumpDataSchema(connection);

			if (writer != nullptr)
			{
				Debug::Listeners->Remove(key);
			}

		}

		void DbUtilities::DumpDataSchema(DbConnection *connection)
		{
			//TODO: for metadatacollection first and extract everything else from it

			std::vector<std::wstring> list = {L"MetaDataCollections", L"DataSourceInformation", L"DataTypes", L"ReservedWords", L"Catalogs", L"Columns", L"Indexes", L"IndexColumns", L"Tables", L"Views", L"ViewColumns", L"ForeignKeys", L"Triggers"};

			for (auto s : list)
			{
				DataTable *table = connection->GetSchema(s);
				if (table != nullptr)
				{
					DbUtilities::DumpDataTable(table);
				}
			}
		}
	}
}
