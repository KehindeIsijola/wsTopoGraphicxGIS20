#include "ProjectionDatabase.h"
#include "ProjectionClasses.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace Projections
		{
			using namespace MapWindow::Data;
const std::wstring ProjectionDatabase::CMN_REGION_CODE = L"Region_Code";
const std::wstring ProjectionDatabase::CMN_REGION_NAME = L"Region_Name";
const std::wstring ProjectionDatabase::CMN_REGION_PARENT = L"Parent_Region_Code";
const std::wstring ProjectionDatabase::CMN_REGION_INDEX = L"Index";
const std::wstring ProjectionDatabase::CMN_COUNTRY_CODE = L"Country_Code";
const std::wstring ProjectionDatabase::CMN_COUNTRY_NAME = L"Country_Name";
const std::wstring ProjectionDatabase::CMN_COUNTRY_PARENT = L"Region_Code";
const std::wstring ProjectionDatabase::CMN_COUNTRY_XMIN = L"xMin";
const std::wstring ProjectionDatabase::CMN_COUNTRY_XMAX = L"xMax";
const std::wstring ProjectionDatabase::CMN_COUNTRY_YMIN = L"yMin";
const std::wstring ProjectionDatabase::CMN_COUNTRY_YMAX = L"yMax";
const std::wstring ProjectionDatabase::CMN_CS_CODE = L"COORD_REF_SYS_CODE";
const std::wstring ProjectionDatabase::CMN_CS_NAME = L"COORD_REF_SYS_NAME";
const std::wstring ProjectionDatabase::CMN_CS_AREA_CODE = L"AREA_CODE";
const std::wstring ProjectionDatabase::CMN_CS_SOUTH = L"AREA_SOUTH_BOUND_LAT";
const std::wstring ProjectionDatabase::CMN_CS_NORTH = L"AREA_NORTH_BOUND_LAT";
const std::wstring ProjectionDatabase::CMN_CS_LEFT = L"AREA_WEST_BOUND_LON";
const std::wstring ProjectionDatabase::CMN_CS_RIGHT = L"AREA_EAST_BOUND_LON";
const std::wstring ProjectionDatabase::CMN_CS_SOURCE = L"SOURCE_GEOGCRS_CODE";
const std::wstring ProjectionDatabase::CMN_CS_PROJECTION = L"PROJECTION_TYPE";
const std::wstring ProjectionDatabase::CMN_CS_SCOPE = L"CRS_SCOPE";
const std::wstring ProjectionDatabase::CMN_CS_LOCAL = L"LOCAL";
const std::wstring ProjectionDatabase::CMN_CS_AREA_NAME = L"AREA_OF_USE";
const std::wstring ProjectionDatabase::CMN_CS_REMARKS = L"REMARKS";
const std::wstring ProjectionDatabase::CMN_CS_Proj4 = L"Proj4";
const std::wstring ProjectionDatabase::CS_TYPE_GEOGRAPHIC_2D = L"geographic 2D";
const std::wstring ProjectionDatabase::CS_TYPE_GEOGRAPHIC_3D = L"geographic 3D";
const std::wstring ProjectionDatabase::CS_TYPE_PROJECTED = L"projected";
const std::wstring ProjectionDatabase::SQL_REGIONS = L"SELECT * FROM [Countries] WHERE [Level] < 3";
const std::wstring ProjectionDatabase::SQL_COUNTRIES = L"SELECT * FROM [Countries] WHERE [Level] = 3";
const std::wstring ProjectionDatabase::SQL_GCS = std::wstring(L"SELECT * FROM [Coordinate Systems] WHERE [COORD_REF_SYS_KIND] = ") + L"\"" + CS_TYPE_GEOGRAPHIC_2D + L"\"";
const std::wstring ProjectionDatabase::SQL_PCS = std::wstring(L"SELECT * FROM [Coordinate Systems] WHERE [COORD_REF_SYS_KIND] = ") + L"\"" + CS_TYPE_PROJECTED + L"\"";
const std::wstring ProjectionDatabase::SQL_CS_BY_COUNTRY = L"SELECT * FROM [Country by Coordinate System] WHERE [REGION] = 0";
const std::wstring ProjectionDatabase::SQL_GCS_BY_REGION = L"SELECT * FROM [Country by Coordinate System] WHERE [REGION] <> 0";

			ProjectionDatabase::ProjectionDatabase()
			{
				#if defined(SQLITE_DATABASE)
				m_provider = new SQLiteProvider();
				#else
				m_provider = new OleDbProvider();
				#endif
			}

			ProjectionDatabase::ProjectionDatabase(IDataProvider *provider)
			{
				if (provider == nullptr)
				{
					throw NullReferenceException("Provider for projections database wasn't specified");
				}
				m_provider = provider;
			}

			ProjectionDatabase::ProjectionDatabase(const std::wstring &databaseName, IDataProvider *provider)
			{
				if (provider == nullptr)
				{
					throw NullReferenceException("Provider for projections database wasn't specified");
				}
				m_provider = provider;

				if (!FileSystem::fileExists(databaseName))
				{
					throw FileNotFoundException("EPSG database wan't found: " + databaseName);
				}
				this->Read(databaseName);
			}

			CoordinateSystem *ProjectionDatabase::GetCoordinateSystem(int epsgCode)
			{
				for (auto gcs : this->m_listGCS)
				{
					if (gcs->Code == epsgCode)
					{
						return gcs;
					}
				}
				for (auto pcs : this->m_listPCS)
				{
					if (pcs->Code == epsgCode)
					{
						return pcs;
					}
				}
				return nullptr;
			}

			CoordinateSystem *ProjectionDatabase::GetCoordinateSystem(const std::wstring &str, ProjectionSearchType searchType)
			{
				CoordinateSystem *cs = nullptr;
				MapWinGIS::GeoProjection *proj = new MapWinGIS::GeoProjection();
				if (proj->ImportFromAutoDetect(str))
				{
					cs = this->GetCoordinateSystem(proj, searchType);
				}
				return cs;
			}

			CoordinateSystem *ProjectionDatabase::GetCoordinateSystem(MapWinGIS::GeoProjection *projection, ProjectionSearchType searchType)
			{
				if (m_dbname == L"")
				{
					return nullptr;
				}

				// standard
				CoordinateSystem *cs = this->GetCoordinateSystemCore(projection);
				if (searchType == ProjectionSearchType::Standard || cs != nullptr)
				{
					return cs;
				}

				// enhanced
				MapWinGIS::GeoProjection *projTest = new MapWinGIS::GeoProjection();
				if (projTest->ImportFromProj4(projection->ExportToProj4()))
				{
					cs = this->GetCoordinateSystemCore(projection);
				}
				if (searchType == ProjectionSearchType::Enhanced || cs != nullptr)
				{
					return cs;
				}

				// dialects
				this->RefreshDialects();
				int code = this->EpsgCodeByDialectString(projection);
				if (code != -1)
				{
					return this->GetCoordinateSystem(code);
				}
				return nullptr;
			}

			CoordinateSystem *ProjectionDatabase::GetCoordinateSystemCore(MapWinGIS::GeoProjection *proj)
			{
				std::wstring name = proj->Name->ToLower();

				if (proj->IsEmpty)
				{
					return nullptr;
				}
				else if (proj->IsGeographic)
				{
					for (auto gcs : this->m_listGCS)
					{
						if (StringHelper::toLower(gcs->Name) == name)
						{
							return gcs;
						}
					}
				}
				else if (proj->IsProjected)
				{
					for (auto pcs : this->m_listPCS)
					{
						if (StringHelper::toLower(pcs->Name) == name)
						{
							return pcs;
						}
					}
				}
				return nullptr;
			}

			std::wstring ProjectionDatabase::getName() const
			{
				return m_dbname;
			}

			std::vector<Region*> ProjectionDatabase::getRegions() const
			{
				return m_listRegions;
			}

			std::vector<Country*> ProjectionDatabase::getCountries() const
			{
				return m_listCountries;
			}

			std::vector<MapWindow::Controls::Projections::GeographicCS*> ProjectionDatabase::getGeographicCS() const
			{
				return m_listGCS;
			}

			std::vector<MapWindow::Controls::Projections::ProjectedCS*> ProjectionDatabase::getProjectedCS() const
			{
				return m_listPCS;
			}

			std::vector<CoordinateSystem*> ProjectionDatabase::getCoordinateSystems() const
			{
				return m_listGCS.Cast<CoordinateSystem*>().Union(m_listPCS.Cast<CoordinateSystem*>());
			}

			void ProjectionDatabase::SaveDialects(CoordinateSystem *cs)
			{
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using (DbConnection conn = m_provider.CreateConnection())
				{
					DbConnection *conn = m_provider->CreateConnection();
					conn->ConnectionString = m_provider->CreateConnectionString(m_dbname);
					conn->Open();
					try
					{
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using (DbCommand cmd = conn.CreateCommand())
						{
							DbCommand *cmd = conn->CreateCommand();
							// deleting recodrs
							cmd->CommandText = L"DELETE FROM [Dialects] WHERE Code = ?";
							DbParameter *param = m_provider->CreateParameter();
							param->Value = cs->Code;
							cmd->Parameters->Add(param);
							cmd->ExecuteNonQuery();

							//cmd.Parameters.Add( new OleDbParameter("p1", cs.Code));

							// inserting records
							cmd->CommandText = L"INSERT INTO [Dialects] VALUES(?, ?)";
							cmd->Parameters->Add(m_provider->CreateParameter());

							//cmd.Parameters.Add(new OleDbParameter());
							for (auto s : cs->Dialects)
							{
								cmd->Parameters[1]->Value = s.Trim();
								cmd->ExecuteNonQuery();
							}
							delete cmd;
						}
					}
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to the exception 'finally' clause:
					finally
					{
						conn->Close();
					}
				}
			}

			void ProjectionDatabase::ReadDialects(CoordinateSystem *cs)
			{
				cs->Dialects.clear();

//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using (DbConnection conn = m_provider.CreateConnection(m_dbname))
				{
					DbConnection *conn = m_provider->CreateConnection(m_dbname);
					conn->Open();
					try
					{
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using (DbCommand cmd = conn.CreateCommand())
						{
							DbCommand *cmd = conn->CreateCommand();
							// deleting recodrs
							cmd->CommandText = L"SELECT [ProjString] FROM [Dialects] WHERE Code = ?";
							DbParameter *param = m_provider->CreateParameter();
							param->Value = cs->Code;
							cmd->Parameters->Add(param);
							DbDataReader *reader = cmd->ExecuteReader();

							if (reader->HasRows)
							{
								while (reader->Read())
								{
									cs->Dialects.push_back(reader->GetString(0));
								}
							}
							delete cmd;
						}
					}
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to the exception 'finally' clause:
					finally
					{
						conn->Close();
					}
				}
			}

			void ProjectionDatabase::RefreshDialects()
			{
				m_dialects.clear();

//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using (DbConnection conn = m_provider.CreateConnection(m_dbname))
				{
					DbConnection *conn = m_provider->CreateConnection(m_dbname);
					conn->Open();
					try
					{
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using (DbCommand cmd = conn.CreateCommand())
						{
							DbCommand *cmd = conn->CreateCommand();
							// deleting recodrs
							cmd->CommandText = L"SELECT * FROM [Dialects]";
							DbDataReader *reader = cmd->ExecuteReader();

							if (reader->HasRows)
							{
								while (reader->Read())
								{
									m_dialects.emplace(reader->GetString(1), reader->GetInt32(0));
								}
							}
							delete cmd;
						}
					}
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to the exception 'finally' clause:
					finally
					{
						conn->Close();
					}
				}
			}

			int ProjectionDatabase::EpsgCodeByDialectString(const std::wstring &proj)
			{
				return m_dialects.find(proj) != m_dialects.end() ? m_dialects[proj] : -1;
			}

			int ProjectionDatabase::EpsgCodeByDialectString(MapWinGIS::GeoProjection *proj)
			{
				int code = this->EpsgCodeByDialectString(proj->ExportToProj4());
				if (code == -1)
				{
					code = this->EpsgCodeByDialectString(proj->ExportToWKT());
				}
				return code;
			}

			bool ProjectionDatabase::ReadFromExecutablePath(const std::wstring &executablePath)
			{
				std::wstring path = FileSystem::getDirectoryName(executablePath) + LR"(\Projections\)";
				if (!FileSystem::directoryExists(path))
				{
					MessageBox::Show(L"Projections folder isn't found: " + path);
					return false;
				}

				std::wstring extention = L"";
				#if defined(SQLITE_DATABASE)
					extention = L"*.db3";
				#else
					extention = L"*.mdb";
				#endif

				std::vector<std::wstring> files = Directory::GetFiles(path, extention);
				if (files.size() != 1)
				{
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
					MessageBox::Show(L"A single database is expected. " + files.size().ToString() + L" databases are found." + L"\r\n" + L"Path : " + path + L"\r\n");
					return false;
				}
				else
				{
					return this->Read(files[0]);
				}
			}

			bool ProjectionDatabase::Read(const std::wstring &dbName)
			{
				//System.Diagnostics.Stopwatch watch = new System.Diagnostics.Stopwatch();
				//watch.Start();

				m_dbname = dbName;

				// regions
				m_listRegions = std::vector<Region*>(30);
				this->ReadRegions(m_listRegions);

				// countries
				m_listCountries = std::vector<Country*>(300);
				this->ReadCountries(m_listCountries);

				// geographic CS
				m_listGCS = std::vector<MapWindow::Controls::Projections::GeographicCS*>(800);
				this->ReadGCS(m_listGCS);

				// projected CS
				m_listPCS = std::vector<MapWindow::Controls::Projections::ProjectedCS*>(3000);
				this->ReadPCS(m_listPCS);

				// linking regions and countries
				for (auto country : m_listCountries)
				{
					if (m_dctRegions->ContainsKey(country->RegionCode))
					{
						Region *region = std::any_cast<Region*>(m_dctRegions[country->RegionCode]);
						region->Countries.push_back(country);
					}
					else
					{
						System::Diagnostics::Debug::Print(L"Specified region wasn't found: " + std::to_wstring(country->RegionCode));
					}
				}

				// regional GCS
				this->LinkGCSToRegion();

				// linking GCS to country
				this->LinkGCSToCountry();

				// linking PCS to GCS
				for (auto pcs : m_listPCS)
				{
					if (m_dctGCS->ContainsKey(pcs->SourceCode))
					{
						MapWindow::Controls::Projections::GeographicCS *gcs = std::any_cast<MapWindow::Controls::Projections::GeographicCS*>(m_dctGCS[pcs->SourceCode]);
						gcs->Projections.push_back(pcs);
					}
					else
					{
						System::Diagnostics::Debug::Print(L"Source geographic CS for projected CS wasn't found: " + std::to_wstring(pcs->Code));
					}

				}

				// reading dialects
				this->RefreshDialects();

				return true;
			}

			void ProjectionDatabase::LinkGCSToRegion()
			{
				DbConnection *conn = m_provider->CreateConnection(m_dbname);
				DbCommand *cmd = conn->CreateCommand();
				cmd->CommandText = SQL_GCS_BY_REGION;
				conn->Open();
				DbDataReader *reader = cmd->ExecuteReader(CommandBehavior::CloseConnection);

				if (reader->HasRows)
				{
					while (reader->Read())
					{
						int codeGcs = reader->GetInt32(1);
						if (m_dctGCS->ContainsKey(codeGcs))
						{
							MapWindow::Controls::Projections::GeographicCS *gcs = std::any_cast<MapWindow::Controls::Projections::GeographicCS*>(m_dctGCS[codeGcs]);
							gcs->Type = GeographicalCSType::Regional;
							gcs->RegionCode = reader->GetInt32(0);
							;
						}
					}
				}
			}

			void ProjectionDatabase::LinkGCSToCountry()
			{
				DbConnection *conn = m_provider->CreateConnection(m_dbname); //new OleDbConnection(this.get_ConectionString());
				DbCommand *cmd = conn->CreateCommand();
				cmd->CommandText = SQL_CS_BY_COUNTRY;

				conn->Open();
				DbDataReader *reader = cmd->ExecuteReader(CommandBehavior::CloseConnection);

				if (reader->HasRows)
				{
					while (reader->Read())
					{
						int codeCountry = reader->GetInt32(0);
						if (m_dctCountries->ContainsKey(codeCountry))
						{
							Country *country = std::any_cast<Country*>(m_dctCountries[codeCountry]);

							std::wstring projType = reader->GetString(2);
							if (projType == CS_TYPE_GEOGRAPHIC_2D)
							{
								int codeGcs = reader->GetInt32(1);
								if (m_dctGCS->ContainsKey(codeGcs))
								{
									MapWindow::Controls::Projections::GeographicCS *gcs = std::any_cast<MapWindow::Controls::Projections::GeographicCS*>(m_dctGCS[codeGcs]);
									country->GeographicCS.push_back(gcs);
								}
							}
							else if (projType == CS_TYPE_PROJECTED)
							{
								int codePCS = reader->GetInt32(1);
								country->ProjectedCS.push_back(codePCS);
							}
						}
					}
				}

				// global CS which should be added for each country
				auto listGlobalCS = m_listGCS.Where([&] (std::any gcs)
				{
					return gcs->AreaCode == CODE_AREA_WORLD;
				});
				for (auto country : m_listCountries)
				{
					for (auto gcs : listGlobalCS)
					{
						country->GeographicCS.push_back(gcs);
					}
				}
			}

			bool ProjectionDatabase::ReadRegions(std::vector<Region*> &list)
			{
				m_listRegions.clear();

				DbConnection *conn = m_provider->CreateConnection(m_dbname); // new DbConnection(this.get_ConectionString());
				DbCommand *cmd = conn->CreateCommand();
				cmd->CommandText = SQL_REGIONS;

				conn->Open();
				DbDataReader *reader = cmd->ExecuteReader(CommandBehavior::CloseConnection);

				int codeColumn = ColumnIndexByName(reader, CMN_COUNTRY_CODE);
				int nameColumn = ColumnIndexByName(reader, CMN_COUNTRY_NAME);
				int parentColumn = ColumnIndexByName(reader, CMN_COUNTRY_PARENT);

				if (codeColumn == -1 || nameColumn == -1 || parentColumn == -1)
				{
					MessageBox::Show(L"The expected field isn't found in the [Region] table", L"Field not found", MessageBoxButtons::OK, MessageBoxIcon::Error);
					return false;
				}

				if (reader->HasRows)
				{
					while (reader->Read())
					{
						Region *region = new Region();
						region->Code = reader->GetInt32(codeColumn);
						region->Name = reader->GetString(nameColumn);
						region->ParentCode = reader->GetInt32(parentColumn);
						m_listRegions.push_back(region);
						m_dctRegions->Add(region->Code, region);
					}
				}
				return true;
			}

			int ProjectionDatabase::ColumnIndexByName(DbDataReader *reader, const std::wstring &name)
			{
				for (int i = 0; i < reader->FieldCount; i++)
				{
					if (StringHelper::toLower(name) == reader->GetName(i)->ToLower())
					{
						return i;
					}
				}
				return -1;
			}

			bool ProjectionDatabase::ReadCountries(std::vector<Country*> &list)
			{
				// adding countries
				DataTable *dtCountries = this->get_Table(SQL_COUNTRIES, false);
				if (dtCountries != nullptr)
				{
					for (auto row : dtCountries->Rows)
					{
						Country *country = new Country();
						country->Code = std::any_cast<int>(row[CMN_COUNTRY_CODE]);
						country->Name = std::any_cast<std::wstring>(row[CMN_COUNTRY_NAME]);
						country->RegionCode = std::any_cast<int>(row[CMN_COUNTRY_PARENT]);
						country->Left = this->ParseDouble(row[CMN_COUNTRY_XMIN]);
						country->Right = this->ParseDouble(row[CMN_COUNTRY_XMAX]);
						country->Bottom = this->ParseDouble(row[CMN_COUNTRY_YMIN]);
						country->Top = this->ParseDouble(row[CMN_COUNTRY_YMAX]);
						list.push_back(country);
						m_dctCountries->Add(country->Code, country);
					}
				}
				return true;
			}

			bool ProjectionDatabase::ReadGCS(std::vector<MapWindow::Controls::Projections::GeographicCS*> &list)
			{
				DataTable *dt = this->get_Table(SQL_GCS, false);
				if (dt == nullptr)
				{
					throw std::runtime_error("mwGRS query wansn't found in the database: " + m_dbname);
				}

				for (auto row : dt->Rows)
				{
					MapWindow::Controls::Projections::GeographicCS *gcs = new GeographicCS();
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
					gcs->Code = std::stoi(row[CMN_CS_CODE].ToString());
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
					gcs->Name = row[CMN_CS_NAME].ToString();
					gcs->Left = this->ParseDouble(row[CMN_CS_LEFT]);
					gcs->Right = this->ParseDouble(row[CMN_CS_RIGHT]);
					gcs->Top = this->ParseDouble(row[CMN_CS_NORTH]);
					gcs->Bottom = this->ParseDouble(row[CMN_CS_SOUTH]);
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
					gcs->AreaCode = std::stoi(row[CMN_CS_AREA_CODE].ToString());
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
					gcs->Scope = (row[CMN_CS_SCOPE]).ToString();
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
					gcs->AreaName = (row[CMN_CS_AREA_NAME]).ToString();
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
					gcs->Remarks = (row[CMN_CS_REMARKS]).ToString();
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
					gcs->proj4 = (row[CMN_CS_Proj4]).ToString();

					// setting type of GCS
					gcs->Type = (gcs->Left != -180.0f || gcs->Bottom != -90.0f || gcs->Right != 180.0f || gcs->Top != 90.0f) ? GeographicalCSType::Local : GeographicalCSType::Global;

					list.push_back(gcs);

					// adding to hastable
					m_dctGCS->Add(gcs->Code, gcs);
				}

				return true;
			}

			bool ProjectionDatabase::ReadPCS(std::vector<MapWindow::Controls::Projections::ProjectedCS*> &list)
			{
				DbConnection *conn = m_provider->CreateConnection(m_dbname); // new DbConnection(this.get_ConectionString());
				DbCommand *cmd = conn->CreateCommand();
				cmd->CommandText = SQL_PCS;

				conn->Open();
				DbDataReader *reader = cmd->ExecuteReader(CommandBehavior::CloseConnection);

				int codeColumn = ColumnIndexByName(reader, CMN_CS_CODE);
				int nameColumn = ColumnIndexByName(reader, CMN_CS_NAME);
				int sourceColumn = ColumnIndexByName(reader, CMN_CS_SOURCE);
				int leftColumn = ColumnIndexByName(reader, CMN_CS_LEFT);
				int rightColumn = ColumnIndexByName(reader, CMN_CS_RIGHT);
				int bottomColumn = ColumnIndexByName(reader, CMN_CS_SOUTH);
				int topColumn = ColumnIndexByName(reader, CMN_CS_NORTH);
				int areaNameColumn = ColumnIndexByName(reader, CMN_CS_AREA_NAME);
				int remarksColumn = ColumnIndexByName(reader, CMN_CS_REMARKS);
				int scopeColumn = ColumnIndexByName(reader, CMN_CS_SCOPE);
				int typeColumn = ColumnIndexByName(reader, CMN_CS_PROJECTION);
				int localColumn = ColumnIndexByName(reader, CMN_CS_LOCAL);
				int proj4Column = ColumnIndexByName(reader, CMN_CS_Proj4);


				if (codeColumn == -1 || nameColumn == -1 || sourceColumn == -1 || leftColumn == -1 || rightColumn == -1 || bottomColumn == -1 || topColumn == -1 || areaNameColumn == -1 || remarksColumn == -1 || scopeColumn == -1 || typeColumn == -1 || localColumn == -1 || proj4Column == -1)
				{
					MessageBox::Show(L"The expected field isn't found in the [Coordinate Systems] table", L"Field not found", MessageBoxButtons::OK, MessageBoxIcon::Error);
					return false;
				}

				if (reader->HasRows)
				{
					while (reader->Read())
					{
						MapWindow::Controls::Projections::ProjectedCS *pcs = new ProjectedCS();
						pcs->Code = reader->GetInt32(codeColumn);
						pcs->Name = reader->GetString(nameColumn);
						pcs->Left = reader->GetDouble(leftColumn);
						pcs->Right = reader->GetDouble(rightColumn);
						pcs->Top = reader->GetDouble(topColumn);
						pcs->Bottom = reader->GetDouble(bottomColumn);
						pcs->SourceCode = reader->GetInt32(sourceColumn);
						pcs->Scope = reader->GetString(scopeColumn);
						pcs->AreaName = reader->GetString(areaNameColumn);
						pcs->proj4 = (!reader->IsDBNull(proj4Column)) ? reader->GetString(proj4Column) : L"";

						pcs->ProjectionType = (!reader->IsDBNull(typeColumn)) ? reader->GetString(typeColumn) : L"";
						pcs->Remarks = (!reader->IsDBNull(remarksColumn)) ? reader->GetString(remarksColumn) : L"";

						pcs->Local = false;
						if (!reader->IsDBNull(localColumn))
						{
							pcs->Local = reader->GetBoolean(localColumn);
						}

						list.push_back(pcs);
					}
				}
				return true;
			}

			double ProjectionDatabase::ParseDouble(std::any val)
			{
				if (val == nullptr)
				{
					return 0.0;
				}
				else
				{
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
					std::wstring s = val.ToString();
					if (s != L"")
					{
						return std::stod(s);
					}
					else
					{
						return 0.0;
					}
				}
			}

			DataTable *ProjectionDatabase::get_Table(const std::wstring &commandText, bool tableDirect)
			{
				DbDataAdapter *adapter = m_provider->CreateDataAdapter();
				DbConnection *conn = m_provider->CreateConnection(m_dbname); // new DbConnection(this.get_ConectionString());

				try
				{
					DataTable *dt = new DataTable();
					DbCommand *cmd = conn->CreateCommand();

					cmd->CommandType = tableDirect ? CommandType::TableDirect : CommandType::Text;
					cmd->CommandText = commandText;

					adapter->SelectCommand = cmd;
					adapter->Fill(dt);

					return dt;

					// Data reader can be used instead, probably it'll be faster
					//OleDbDataReader reader = cmd.ExecuteReader(CommandBehavior.CloseConnection);
				}
				catch (const std::runtime_error &ex)
				{
					System::Diagnostics::Debug::Print(ex.what());
					return nullptr;
				}
			}

			void ProjectionDatabase::FillCountryByArea(const std::wstring &dbName)
			{
				std::wstring connString = L"Provider=Microsoft.Jet.OLEDB.4.0;Data Source=" + dbName + L";User Id=admin;Password=;";
				DataSet *ds = new DataSet();
				DbDataAdapter *adapter = m_provider->CreateDataAdapter();
				DbConnection *conn = m_provider->CreateConnection(m_dbname); // new DbConnection(this.get_ConectionString());

				try
				{
					DataTable *dtArea = new DataTable();
					DbCommand *cmd = conn->CreateCommand();
					cmd->CommandText = L"SELECT * FROM [Area]";
					adapter->SelectCommand = cmd;
					adapter->Fill(dtArea);

					DataTable *dtCoutries = new DataTable();
					cmd = conn->CreateCommand();
					cmd->CommandText = L"SELECT * FROM [Countries] WHERE [Level] = 3";
					adapter->SelectCommand = cmd;
					adapter->Fill(dtCoutries);

					DataTable *dtResults = new DataTable();
					cmd->CommandType = CommandType::TableDirect;
					cmd->CommandText = L"Country By Area";
					adapter->SelectCommand = cmd;
					adapter->Fill(dtResults);

					//OleDbCommandBuilder cb = new OleDbCommandBuilder(adapter);
					//adapter.InsertCommand = cb.GetInsertCommand();

					// CommandBuilder seems to be not clever enough to put brackets around the name of the table
					DbCommand *cmdInsert = m_provider->CreateCommand();
					cmdInsert->CommandText = L"INSERT INTO [Country By Area] (AREA_CODE, COUNTRY_CODE) VALUES (@AREA_CODE, @COUNTRY_CODE)";
					cmdInsert->Connection = conn;

					// Add the parameters for the InsertCommand.
					DbParameter *param = m_provider->CreateParameter();
					param->ParameterName = L"@AREA_CODE";
					param->DbType = DbType::Int32;
					param->Size = 10;
					param->SourceColumn = L"AREA_CODE";
					cmdInsert->Parameters->Add(param);

					param = m_provider->CreateParameter();
					param->ParameterName = L"@COUNTRY_CODE";
					param->DbType = DbType::Int32;
					param->Size = 10;
					param->SourceColumn = L"COUNTRY_CODE";
					cmdInsert->Parameters->Add(param);

					//cmdInsert.Parameters.Add("@AREA_CODE", OleDbType.Integer, 10, "AREA_CODE");
					//cmdInsert.Parameters.Add("@COUNTRY_CODE", OleDbType.Integer, 10, "COUNTRY_CODE");

					adapter->InsertCommand = cmdInsert;

					std::vector<std::wstring> list(dtCoutries->Rows->Count);

					for (int i = 0; i < dtCoutries->Rows->Count; i++)
					{
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
						std::wstring s = dtCoutries->Rows[i][L"Alias"].ToString()->ToLower();
						list[i] = s;
						System::Diagnostics::Debug::Print(s);
					}

					int count = 0;

					for (int j = 0; j < list.size(); j++)
					{
						std::wstring exclude = L"";
						if (list[j] == L"niger")
						{
							exclude = L"nigeria";
						}
						if (list[j] == L"oman")
						{
							exclude = L"romania";
						}
						if (list[j] == L"mexico")
						{
							exclude = L"new mexico";
						}
						if (list[j] == L"georgia")
						{
							exclude = L"usa";
						}
						if (list[j] == L"georgia")
						{
							exclude = L"south georgia";
						}
						if (list[j] == L"jersey")
						{
							exclude = L"new jersey";
						}
						if (list[j] == L"india")
						{
							exclude = L"indiana";
						}
						if (list[j] == L"antarctic")
						{
							exclude = L"australian";
						}
						if (list[j] == L"canada")
						{
							exclude = L"canada plantation";
						}
						if (list[j] == L"netherlands")
						{
							exclude = L"netherlands antilles";
						}
						if (list[j] == L"china")
						{
							exclude = L"hong kong";
						}
						if (list[j] == L"india")
						{
							exclude = L"bassas da india";
						}
						if (list[j] == L"guinea")
						{
							exclude = L"papua new guinea";
						}

						for (int i = 0; i < dtArea->Rows->Count; i++)
						{
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
							std::wstring s = dtArea->Rows[i][2].ToString()->ToLower();
							if (s.find(list[j]) != std::wstring::npos)
							{
								if (exclude != L"" && s.find(exclude) != std::wstring::npos) // excluding unwanted coutries
								{
									continue;
								}

								DataRow *row = dtResults->NewRow();
								row[0] = dtArea->Rows[i][0];
								row[1] = dtCoutries->Rows[j][0];
								dtResults->Rows->Add(row);

								System::Diagnostics::Debug::Print(s + L": " + list[j]);
								count++;
							}
						}
						System::Diagnostics::Debug::Print(L"--------------------------------");
					}

					adapter->Update(dtResults);
					MessageBox::Show(StringHelper::formatSimple(L"Matches found: {0}", count));
				}
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to the exception 'finally' clause:
				finally
				{
					ds->Clear();
				}
			}

			void ProjectionDatabase::UpdateProj4Strings(const std::wstring &dbName)
			{
				DataSet *ds = new DataSet();
				DbDataAdapter *adapter = m_provider->CreateDataAdapter();
				DbConnection *conn = m_provider->CreateConnection(dbName);

				try
				{
					DataTable *dt = new DataTable();
					DbCommand *cmd = conn->CreateCommand();
					cmd->CommandText = L"SELECT [COORD_REF_SYS_CODE], [proj4] FROM [Coordinate Reference System]";
					adapter->SelectCommand = cmd;
					adapter->Fill(dt);

					DbCommand *cmdUpdate = conn->CreateCommand();
					cmdUpdate->CommandText = L"UPDATE [Coordinate Reference System] SET proj4 = @proj4 WHERE COORD_REF_SYS_CODE = @cs";

					DbParameter *param = m_provider->CreateParameter();
					param->ParameterName = L"@proj4";
					param->DbType = DbType::String;
					param->Size = 254;
					param->SourceColumn = L"proj4";
					cmdUpdate->Parameters->Add(param);

					param = m_provider->CreateParameter();
					param->ParameterName = L"@cs";
					param->DbType = DbType::Int32;
					param->Size = 10;
					param->SourceColumn = L"COORD_REF_SYS_CODE";
					cmdUpdate->Parameters->Add(param);

					//cmdUpdate.Parameters.Add("@proj4", OleDbType.Char, 254, "proj4");
					//cmdUpdate.Parameters.Add("@cs", OleDbType.Integer, 10, "COORD_REF_SYS_CODE");
					adapter->UpdateCommand = cmdUpdate;

					int count = 0;
					MapWinGIS::GeoProjection *proj = new MapWinGIS::GeoProjection();
					for (int i = 0; i < dt->Rows->Count; i++)
					{
						int code = std::any_cast<int>(dt->Rows[i][0]);
						if (proj->ImportFromEPSG(code))
						{
							std::wstring proj4 = proj->ExportToProj4();
							dt->Rows[i][1] = proj4;
							count++;
						}
					}

					adapter->Update(dt);
					MessageBox::Show(StringHelper::formatSimple(L"Records updated: {0}", count));
				}
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to the exception 'finally' clause:
				finally
				{
					ds->Clear();
				}
			}
		}
	}
}
