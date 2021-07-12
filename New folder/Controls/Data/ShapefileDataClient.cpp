#include "ShapefileDataClient.h"
#include "DataProvider.h"
#include "DbUtilities.h"

namespace MapWindow
{
	namespace Data
	{

		ShapefileDataClient::ShapefileDataClient(const std::wstring &databaseName)
		{
			m_provider = DbUtilities::GetDataProvider(databaseName);
			if (m_provider == nullptr)
			{
				throw DataException("Invalid database name. Coundn't find data provider.");
			}

			m_connectionString = m_provider->CreateConnectionString(databaseName);
		}

		ShapefileDataClient::ShapefileDataClient(IDataProvider *provider, const std::wstring &connectionString, InitStringType stringType)
		{
			if (provider == nullptr)
			{
				throw NullReferenceException("Reference to data provider wasn't passed");
			}

			m_provider = provider;

			if (stringType == InitStringType::ConnectionString)
			{
				m_connectionString = connectionString;
			}
			else
			{
				m_connectionString = m_provider->CreateConnectionString(connectionString);
			}
		}

//C# TO C++ CONVERTER WARNING: Unlike C#, there is no automatic call to this finalizer method in native C++:
		void ShapefileDataClient::Finalize()
		{
			if (m_connection != nullptr)
			{
				m_connection->Close();
			}
		}

		MapWinGIS::ICallback *ShapefileDataClient::getCallback() const
		{
			return m_callback;
		}

		void ShapefileDataClient::setCallback(MapWinGIS::ICallback *value)
		{
			m_callback = value;
		}

		bool ShapefileDataClient::getShowCallback() const
		{
			return m_showCallback;
		}

		void ShapefileDataClient::setShowCallback(bool value)
		{
			m_showCallback = value;
		}

		DbConnection *ShapefileDataClient::getConnection() const
		{
			return m_connection;
		}

		bool ShapefileDataClient::OpenConnection()
		{
			if (m_connection != nullptr)
			{
				this->CloseConnection();
			}

			DbConnection *connection = m_provider->CreateConnection();
			if (connection == nullptr)
			{
				throw NullReferenceException("Connection object wasn't created");
			}

			connection->ConnectionString = m_connectionString;
			connection->Open();

			m_connection = connection;

			Application::DoEvents();
			return m_connection->State == ConnectionState::Open;
		}

		void ShapefileDataClient::CloseConnection()
		{
			if (m_connection != nullptr)
			{
				m_connection->Close();
				m_connection = nullptr;
			}
		}

		void ShapefileDataClient::CheckConnection()
		{
			if (m_connection == nullptr)
			{
				throw DataException("Connection wasn't opened.");
			}
		}

		bool ShapefileDataClient::SaveShapefile(MapWinGIS::Shapefile *sf, const std::wstring &tableName, bool overwrite)
		{
			System::Diagnostics::Stopwatch *watch = new System::Diagnostics::Stopwatch();
			watch->Start();

			bool result = false;

			// deleting the table
			if (DbUtilities::TableExists(m_connection, tableName))
			{
				if (overwrite)
				{
					this->DeleteTable(tableName);
				}
				else
				{
					return false;
				}
			}

			//creating new one
			if (!this->CreateTable(sf, tableName))
			{
				return false;
			}

			//inserting
			int count = this->InsertShapes(sf, tableName, false);
			result = count == sf->NumShapes;

			watch->Stop();
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
			Debug::Print(watch->Elapsed.ToString());
			return result;
		}

		bool ShapefileDataClient::CreateTable(MapWinGIS::Shapefile *sf, const std::wstring &tableName)
		{
			this->CheckConnection();

			DbCommand *command = m_connection->CreateCommand();

			std::wstring sql = L" ([Geometry] " + m_provider->GetBinaryTypeName() + L", ";

			int count = sf->NumFields;
			for (int i = 0; i < count; i++)
			{
				MapWinGIS::Field *field = sf->get_Field(i);
				std::wstring s = L"[" + field->Name + L"] ";
				switch (field->Type)
				{
					case MapWinGIS::FieldType->DOUBLE_FIELD:
						s += m_provider->GetDoubleTypeName();
						break;
					case MapWinGIS::FieldType->INTEGER_FIELD:
						s += m_provider->GetIntergerTypeName();
						break;
					case MapWinGIS::FieldType->STRING_FIELD:
					{
						bool fixedLength = true;
						std::wstring name = m_provider->GetStringTypeName(fixedLength);
						s += fixedLength ? name + L"(" + std::to_wstring(field->Width) + L")" : name;
						break;
					}
					default:
						continue;
				}
				sql += s;
				sql += i < count - 1 ? L", " : L")";
			}

			command->CommandText = L"CREATE TABLE [" + tableName + L"]" + sql;
			command->ExecuteNonQuery();
			return DbUtilities::TableExists(m_connection, tableName);
		}

		bool ShapefileDataClient::DeleteTable(const std::wstring &tableName)
		{
			this->CheckConnection();

			bool result = false;
			try
			{
				DbCommand *command = m_connection->CreateCommand();
				command->CommandText = std::wstring(L"DROP TABLE ") + L"[" + tableName + L"]";
				result = command->ExecuteNonQuery() > 0 ? true : false;
			}
			catch (const std::runtime_error &ex)
			{
				System::Diagnostics::Debug::Print(L"DeleteTable: " + ex.what());
				return true; // ignore for now
			}
			return result;
		}

		int ShapefileDataClient::InsertShapes(MapWinGIS::Shapefile *sf, const std::wstring &tableName, bool selectedOnly)
		{
			return this->InsertShapes(sf, tableName, this->GetShapefileIndices(sf, selectedOnly));
		}

		int ShapefileDataClient::InsertShapes(MapWinGIS::Shapefile *sf, const std::wstring &tableName, std::vector<int> &indices)
		{
			this->CheckConnection();

			int count = 0;
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using (DbTransaction dbTrans = m_connection.BeginTransaction())
			{
				DbTransaction *dbTrans = m_connection->BeginTransaction();
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using (DbCommand cmd = this.CreateCommand())
				{
					DbCommand *cmd = this->CreateCommand();
					DbParameter *param = this->CreateBinaryParameter();
					param->SourceColumn = L"Geometry";
					param->ParameterName = L"@Geometry";
					cmd->Parameters->Add(param);

					// generating sql and parameters
					int fieldCount = sf->NumFields;
					std::wstring sql = L"INSERT INTO [" + tableName + L"] ([Geometry], ";
					std::wstring values = L"VALUES (?, ";

					for (int j = 0; j < fieldCount; j++)
					{
						param = this->CreateParameter();

						MapWinGIS::Field *fld = sf->get_Field(j);
						switch (fld->Type)
						{
							case MapWinGIS::FieldType->STRING_FIELD:

								param->DbType = DbType::StringFixedLength;
								param->Size = fld->Width;
								break;
							case MapWinGIS::FieldType->INTEGER_FIELD:
								param->DbType = DbType::Int32;
								break;
							case MapWinGIS::FieldType->DOUBLE_FIELD:
								param->DbType = DbType::Double;
								break;
						}

						param->ParameterName = L"@p" + std::to_wstring(j);
						param->SourceColumn = fld->Name;
						cmd->Parameters->Add(param);

						sql += L"[" + fld->Name + L"]";
						sql += (j == fieldCount - 1) ? L") " : L", ";
						values += (j == fieldCount - 1) ? L"?)" : L"?, ";
					}
					cmd->CommandText = sql + values;
					cmd->Transaction = dbTrans;
					cmd->Connection = m_connection;
					System::Diagnostics::Debug::Print(cmd->CommandText);

					// adding new records
					DbParameterCollection *paramters = cmd->Parameters;
					MapWinGIS::Table *table = sf->Table;
					int maxSize = 0;
					int percent = 0;

					for (int i = 0; i < sf->NumShapes; i++)
					{
						if (m_callback != nullptr && m_showCallback)
						{
							int newPercent = static_cast<int>(static_cast<double>(i) / static_cast<double>(sf->NumShapes - 1) * 100.0);
							if (newPercent != percent)
							{
								m_callback->Progress(L"", newPercent, L"Exporting shapes...");
								percent = newPercent;
							}
						}

						std::any data = nullptr;
						MapWinGIS::Shape *shape = sf->get_Shape(i);

						if (shape->ExportToBinary(data))
						{
							if ((dynamic_cast<std::vector<unsigned char>>(data))->Length > maxSize)
							{
								maxSize = (dynamic_cast<std::vector<unsigned char>>(data))->Length;
							}

							paramters[0]->Value = dynamic_cast<std::vector<unsigned char>>(data);
							for (int j = 0; j < fieldCount; j++)
							{
								paramters[j + 1]->Value = table->get_CellValue(j, i);
							}
							if (cmd->ExecuteNonQuery() != 0)
							{
								count++;
							}
						}
					}

					if (m_callback != nullptr && m_showCallback)
					{
						m_callback->Progress(L"", 100, L"");
					}
				}
				dbTrans->Commit();
			}
			return count;
		}

		int ShapefileDataClient::UpdateShapes(MapWinGIS::Shapefile *sf, const std::wstring &tableName, bool selectedOnly)
		{
			return this->UpdateShapes(sf, tableName, this->GetShapefileIndices(sf, selectedOnly));
		}

		int ShapefileDataClient::UpdateShapes(MapWinGIS::Shapefile *sf, const std::wstring &tableName, std::vector<int> &indices)
		{
			if (indices.empty())
			{
				return 0;
			}

			this->CheckConnection();

			return 0;
		}

		MapWinGIS::Shapefile *ShapefileDataClient::LoadShapefile(const std::wstring &sql, System::Data::CommandType commandType)
		{
			if (commandType == CommandType::TableDirect)
			{
				std::wstring query = L"SELECT * FROM [" + sql + L"]";
				return this->LoadShapefile(query);
			}
			else
			{
				return this->LoadShapefile(sql);
			}
		}

		MapWinGIS::Shapefile *ShapefileDataClient::LoadShapefile(const std::wstring &sql)
		{
			this->CheckConnection();

			MapWinGIS::Shapefile *sf = nullptr;

			if (m_callback != nullptr)
			{
				m_callback->Progress(L"", 0, L"Extracting data...");
			}

			System::Diagnostics::Stopwatch *watch = new System::Diagnostics::Stopwatch();
			watch->Start();

			DbDataAdapter *adapter = this->CreateAdapter();
			adapter->SelectCommand = this->CreateCommand();
			adapter->SelectCommand->Connection = m_connection;
			adapter->SelectCommand->CommandText = sql;

			DataTable *dt = new DataTable();
			adapter->Fill(dt);

			int index = dt->Columns->find(L"Geometry");
			if (index >= 0 && dt->Rows->Count > 0)
			{
				// get shapefile type by the first shape
				MapWinGIS::ShpfileType *shpType;
				MapWinGIS::Shape *shape = new MapWinGIS::Shape();
				if (shape->ImportFromBinary(dt->Rows[0][index]))
				{
					shpType = shape->ShapeType;
				}
				else
				{
					return nullptr;
				}

				sf = new MapWinGIS::Shapefile();
				sf->CreateNew(L"", shpType);

				for (auto column : dt->Columns)
				{
					MapWinGIS::Field *field = new MapWinGIS::Field();
					field->Name = column->ColumnName;
//C# TO C++ CONVERTER NOTE: The following 'switch' operated on a string variable and was converted to C++ 'if-else' logic:
//					switch (column.DataType.Name.ToLower())
//ORIGINAL LINE: case "int32":
					if (column->DataType->Name->ToLower() == L"int32" || column->DataType->Name->ToLower() == L"int64")
					{
							field->Type = MapWinGIS::FieldType->INTEGER_FIELD;
					}
//ORIGINAL LINE: case "double":
					else if (column->DataType->Name->ToLower() == L"double")
					{
							field->Type = MapWinGIS::FieldType->DOUBLE_FIELD;
					}
//ORIGINAL LINE: case "string":
					else if (column->DataType->Name->ToLower() == L"string")
					{
							field->Type = MapWinGIS::FieldType->STRING_FIELD;
					}
//ORIGINAL LINE: case "byte[]":
					else if (column->DataType->Name->ToLower() == L"byte[]")
					{
							continue;
					}
					else
					{
							continue;
					}
					int fieldIndex = sf->NumFields;
					bool result = sf->EditInsertField(field, fieldIndex, nullptr);
					System::Diagnostics::Debug::Print(StringHelper::toString(result));
				}

				int shapeIndex = dt->Rows->Count;
				shape = nullptr;
				int percent = 0;
				for (int i = 0; i < dt->Rows->Count; i++)
				{
					if (m_callback != nullptr && dt->Rows->Count > 1)
					{
						int newPercent = FloatingPointToInteger::ToInt32(static_cast<double>(i) / static_cast<double>(dt->Rows->Count - 1) * 100.0);
						if (newPercent > percent)
						{
							m_callback->Progress(L"", newPercent, L"Creating shapefile...");
							percent = newPercent;
						}
					}

					DataRow *row = dt->Rows[i];

					shape = new MapWinGIS::Shape();
					if (shape->ImportFromBinary(row[index]))
					{
						shapeIndex = sf->NumShapes;
						if (sf->EditInsertShape(shape, shapeIndex))
						{
							for (int j = 0; j < sf->NumFields; j++)
							{
								sf->EditCellValue(j, shapeIndex, row[j + 1]);
							}
						}
					}
				}

				if (m_callback != nullptr)
				{
					m_callback->Progress(L"", 100, L"");
				}
			}

			watch->Stop();
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
			Debug::Print(L"Finished: " + watch->Elapsed.ToString());

			return sf;
		}

		std::vector<std::wstring> ShapefileDataClient::GetSpatialTables()
		{
			this->CheckConnection();
			return DbUtilities::GetTablesByField(m_connection, L"Geometry", L"blob");
		}

		std::vector<int> ShapefileDataClient::GetShapefileIndices(MapWinGIS::Shapefile *sf, bool selectedOnly)
		{
			int size = selectedOnly ? sf->NumSelected : sf->NumShapes;
			if (size == 0)
			{
				return nullptr;
			}

			std::vector<int> indices(size);

			if (selectedOnly)
			{
				int count = 0;
				for (int i = 0; i < size; i++)
				{
					if (sf->get_ShapeSelected(i))
					{
						indices[count++] = i;
					}
				}
			}
			else
			{
				for (int i = 0; i < size; i++)
				{
					indices[i] = i;
				}
			}
			return indices;
		}

		std::wstring ShapefileDataClient::CreateConnectionString(DatabaseType dbType, const std::wstring &filename)
		{
			switch (dbType)
			{
				case DatabaseType::MsAccess:
					return L"Provider=Microsoft.Jet.OLEDB.4.0;Data Source=" + filename + L";User Id=admin;Password=;";
				case DatabaseType::SqlServerCE:
					return L"Data Source=" + filename + L";Persist Security Info=False;";
				case DatabaseType::SQLite:
					return L"Data Source = " + filename + L"; Version = 3;";
				default:
					return L"";
			}
		}

		DbCommand *ShapefileDataClient::CreateCommand()
		{
			DbCommand *command = m_provider->CreateCommand();
			if (command == nullptr)
			{
				throw NullReferenceException("Invalid DataProvider. Command object wasn't created");
			}

			return command;
		}

		DbParameter *ShapefileDataClient::CreateParameter()
		{
			DbParameter *parameter = m_provider->CreateParameter();
			if (parameter == nullptr)
			{
				throw NullReferenceException("Invalid DataProvider. Parameter object wasn't created");
			}

			return parameter;
		}

		DbDataAdapter *ShapefileDataClient::CreateAdapter()
		{
			DbDataAdapter *adapter = m_provider->CreateDataAdapter();
			if (adapter == nullptr)
			{
				throw NullReferenceException("Invalid DataProvider. Adapter object wasn't created");
			}

			return adapter;
		}

		DbParameter *ShapefileDataClient::CreateBinaryParameter()
		{
			DbParameter *parameter = m_provider->CreateBinaryParameter();
			if (parameter == nullptr)
			{
				throw NullReferenceException("Invalid DataProvider. Parameter object wasn't created");
			}

			return parameter;
		}
	}
}
