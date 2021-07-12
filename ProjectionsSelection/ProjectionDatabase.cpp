using namespace System;

#include "ProjectionDatabase.h"
#include "stdafx.h"

ProjectionDatabase::ProjectionDatabase()
{
	TRACE0("In ProjectionDatabase");
#if defined(SQLITE_DATABASE)
	_provider = gcnew SqliteProvider();
#else
	m_provider = gcnew OleDbProvider();
	#endif
}

void ProjectionDatabase::FillCountryByArea(String ^dbName)
{
	DataSet ^ds = gcnew DataSet();
	DbDataAdapter ^adapter = _provider->CreateDataAdapter();
	DbConnection ^conn = _provider->CreateConnection(_dbname);

	try
	{
		DataTable ^dtArea = gcnew DataTable();
		DbCommand ^cmd = conn->CreateCommand();
		cmd->CommandText = "SELECT * FROM [Area]";
		adapter->SelectCommand = cmd;
		adapter->Fill(dtArea);

		DataTable ^dtCoutries = gcnew DataTable();
		cmd = conn->CreateCommand();
		cmd->CommandText = "SELECT * FROM [Countries] WHERE [Level] = 3";
		adapter->SelectCommand = cmd;
		adapter->Fill(dtCoutries);

		DataTable ^dtResults = gcnew DataTable();
		cmd->CommandType = CommandType::TableDirect;
		cmd->CommandText = "Country By Area";
		adapter->SelectCommand = cmd;
		adapter->Fill(dtResults);

		// CommandBuilder seems to be not clever enough to put brackets around the name of the table
		DbCommand ^cmdInsert = _provider->CreateCommand();
		cmdInsert->CommandText = "INSERT INTO [Country By Area] (AREA_CODE, COUNTRY_CODE) VALUES (@AREA_CODE, @COUNTRY_CODE)";
		cmdInsert->Connection = conn;

		// Add the parameters for the InsertCommand.
		DbParameter ^param = _provider->CreateParameter();
		param->ParameterName = "@AREA_CODE";
		param->DbType = DbType::Int32;
		param->Size = 10;
		param->SourceColumn = "AREA_CODE";
		cmdInsert->Parameters->Add(param);

		param = _provider->CreateParameter();
		param->ParameterName = "@COUNTRY_CODE";
		param->DbType = DbType::Int32;
		param->Size = 10;
		param->SourceColumn = "COUNTRY_CODE";
		cmdInsert->Parameters->Add(param);

		adapter->InsertCommand = cmdInsert;

		array<String^> ^list = gcnew array<String^>(dtCoutries->Rows->Count);

		for (int i = 0; i < dtCoutries->Rows->Count; i++)
		{
			String ^s = dtCoutries->Rows[i]["Alias"].ToString()->ToLower();
			list[i] = s;
		}

		int count = 0;

		for (int j = 0; j < list->Length; j++)
		{
			String ^exclude = "";
			if (list[j] == "niger")
			{
				exclude = "nigeria";
			}
			if (list[j] == "oman")
			{
				exclude = "romania";
			}
			if (list[j] == "mexico")
			{
				exclude = "new mexico";
			}
			if (list[j] == "georgia")
			{
				exclude = "usa";
			}
			if (list[j] == "georgia")
			{
				exclude = "south georgia";
			}
			if (list[j] == "jersey")
			{
				exclude = "new jersey";
			}
			if (list[j] == "india")
			{
				exclude = "indiana";
			}
			if (list[j] == "antarctic")
			{
				exclude = "australian";
			}
			if (list[j] == "canada")
			{
				exclude = "canada plantation";
			}
			if (list[j] == "netherlands")
			{
				exclude = "netherlands antilles";
			}
			if (list[j] == "china")
			{
				exclude = "hong kong";
			}
			if (list[j] == "india")
			{
				exclude = "bassas da india";
			}
			if (list[j] == "guinea")
			{
				exclude = "papua new guinea";
			}

			for (int i = 0; i < dtArea->Rows->Count; i++)
			{
				String ^s = dtArea->Rows[i][2].ToString()->ToLower();
				if (s->Contains(list[j]))
				{
					if (exclude != "" && s->Contains(exclude)) // excluding unwanted coutries
					{
						continue;
					}

					DataRow ^row = dtResults->NewRow();
					row[0] = dtArea->Rows[i][0];
					row[1] = dtCoutries->Rows[j][0];
					dtResults->Rows->Add(row);

					count++;
				}
			}
		}

		adapter->Update(dtResults);
		MessageService::Current->Info(String::Format("Matches found: {0}", count));
	}
	finally
	{
		ds->Clear();
	}
}

bool ProjectionDatabase::Init(String ^databaseName)
{
	if (_initialized)
	{
		return false;
	}

	if (!File::Exists(databaseName))
	{
		throw gcnew FileNotFoundException("EPSG database wasn't found: " + databaseName);
	}

	Read(databaseName);

	_initialized = true;
	return true;
}

ICoordinateSystem ^ProjectionDatabase::GetCoordinateSystem(int epsgCode)
{
//C# TO C++ CONVERTER TODO TASK: Lambda expressions and anonymous methods are not converted by C# to C++ Converter if local variables of the outer method are referenced within the anonymous method:
	for (auto gcs : _listGcs->Where((gcs) =>
	{
		return gcs->Code == epsgCode;
	}))
	{
		return gcs;
	}

//C# TO C++ CONVERTER TODO TASK: Lambda expressions and anonymous methods are not converted by C# to C++ Converter if local variables of the outer method are referenced within the anonymous method:
	return _listPcs->FirstOrDefault((pcs) =>
	{
		return pcs->Code == epsgCode;
	});
}

ICoordinateSystem ^ProjectionDatabase::GetCoordinateSystem(String ^str, ProjectionSearchType ^searchType)
{
	ICoordinateSystem ^cs = nullptr;
	auto proj = gcnew SpatialReference();

	if (proj->ImportFromAutoDetect(str))
	{
		cs = GetCoordinateSystem(proj, searchType);
	}

	if (cs == nullptr && proj->ImportFromEsri(str))
	{
		cs = GetCoordinateSystem(proj, searchType);
	}

	return cs;
}

ICoordinateSystem ^ProjectionDatabase::GetCoordinateSystem(ISpatialReference ^projection, ProjectionSearchType ^searchType)
{
	if (String::IsNullOrWhiteSpace(_dbname))
	{
		return nullptr;
	}

	if (projection == nullptr || projection->IsEmpty)
	{
		return nullptr;
	}

	// standard
	auto cs = GetCoordinateSystemCore(projection);
	if (searchType == ProjectionSearchType::Standard || cs != nullptr)
	{
		return cs;
	}

	// enhanced
	auto projTest = gcnew SpatialReference();
	if (projTest->ImportFromProj4(projection->ExportToProj4()))
	{
		cs = GetCoordinateSystemCore(projection);
	}

	if (searchType == ProjectionSearchType::Enhanced || cs != nullptr)
	{
		return cs;
	}

	// dialects
	RefreshDialects();
	int code = EpsgCodeByDialectString(projection);

	if (code != -1)
	{
		return GetCoordinateSystem(code);
	}

	return nullptr;
}

ICoordinateSystem ^ProjectionDatabase::GetCoordinateSystemCore(ISpatialReference ^proj)
{
	String ^name = proj->Name->ToLower();

	if (proj->IsEmpty)
	{
		return nullptr;
	}

	auto projEsri = proj->MorphToEsri();
	String ^esriName = projEsri != nullptr ? projEsri->Name->ToLower() : String::Empty;

	int epsg;
	if (proj->TryAutoDetectEpsg(epsg))
	{
		return GetCoordinateSystem(epsg);
	}

	if (proj->IsGeographic)
	{
		return GetCoordinateSystemCore(_listGcs, name, esriName);
	}

	if (proj->IsProjected)
	{
		return GetCoordinateSystemCore(_listPcs, name, esriName);
	}

	return nullptr;
}

ICoordinateSystem ^ProjectionDatabase::GetCoordinateSystemCore(IEnumerable<ICoordinateSystem^> ^list, String ^name, String ^esriName)
{
	auto coordinateSystems = ((dynamic_cast<IList<ICoordinateSystem^>^>(list)) != nullptr) ? dynamic_cast<IList<ICoordinateSystem^>^>(list) : list->ToList();
//C# TO C++ CONVERTER TODO TASK: Lambda expressions and anonymous methods are not converted by C# to C++ Converter if local variables of the outer method are referenced within the anonymous method:
	auto cs = coordinateSystems->FirstOrDefault((item) =>
	{
		return item->Name->ToLower() == name;
	});
	if (cs != nullptr)
	{
		return cs;
	}

//C# TO C++ CONVERTER TODO TASK: Lambda expressions and anonymous methods are not converted by C# to C++ Converter if local variables of the outer method are referenced within the anonymous method:
	return !String::IsNullOrWhiteSpace(esriName) ? coordinateSystems->FirstOrDefault((item) =>
	{
		return item::EsriName->ToLower() == esriName;
	}) : nullptr;
}

String ^ProjectionDatabase::Name::get()
{
	return _dbname;
}

List<IRegion^> ^ProjectionDatabase::Regions::get()
{
	return _listRegions;
}

List<ICountry^> ^ProjectionDatabase::Countries::get()
{
	return _listCountries;
}

List<IGeographicCs^> ^ProjectionDatabase::GeographicCs::get()
{
	return _listGcs;
}

List<IProjectedCs^> ^ProjectionDatabase::ProjectedCs::get()
{
	return _listPcs;
}

IEnumerable<ICoordinateSystem^> ^ProjectionDatabase::CoordinateSystems::get()
{
	return _listGcs->Union(_listPcs->Cast<ICoordinateSystem^>());
}

void ProjectionDatabase::SaveDialects(ICoordinateSystem ^cs)
{
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using (DbConnection conn = _provider.CreateConnection())
	DbConnection ^conn = _provider->CreateConnection();
	try
	{
		conn->ConnectionString = _provider->CreateConnectionString(_dbname);
		conn->Open();
		try
		{
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using (DbCommand cmd = conn.CreateCommand())
			DbCommand ^cmd = conn->CreateCommand();
			try
			{
				// deleting recodrs
				cmd->CommandText = "DELETE FROM [Dialects] WHERE Code = ?";
				DbParameter ^param = _provider->CreateParameter();
				param->Value = cs->Code;
				cmd->Parameters->Add(param);
				cmd->ExecuteNonQuery();

				//cmd.Parameters.Add( new OleDbParameter("p1", cs.Code));

				// inserting records
				cmd->CommandText = "INSERT INTO [Dialects] VALUES(?, ?)";
				cmd->Parameters->Add(_provider->CreateParameter());

				//cmd.Parameters.Add(new OleDbParameter());
				for each (String ^s in cs->Dialects)
				{
					cmd->Parameters[1]->Value = s->Trim();
					cmd->ExecuteNonQuery();
				}
				delete cmd;
			}
			finally
			{
				delete cmd;
			}
		}
		finally
		{
			conn->Close();
		}
	}
	finally
	{
		delete conn;
	}
}

void ProjectionDatabase::ReadDialects(ICoordinateSystem ^cs)
{
	cs->Dialects->Clear();

//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using (DbConnection conn = _provider.CreateConnection(_dbname))
	DbConnection ^conn = _provider->CreateConnection(_dbname);
	try
	{
		conn->Open();
		try
		{
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using (DbCommand cmd = conn.CreateCommand())
			DbCommand ^cmd = conn->CreateCommand();
			try
			{
				// deleting recodrs
				cmd->CommandText = "SELECT [ProjString] FROM [Dialects] WHERE Code = ?";
				DbParameter ^param = _provider->CreateParameter();
				param->Value = cs->Code;
				cmd->Parameters->Add(param);
				DbDataReader ^reader = cmd->ExecuteReader();

				if (reader->HasRows)
				{
					while (reader->Read())
					{
						cs->Dialects->Add(reader->GetString(0));
					}
				}
				delete cmd;
			}
			finally
			{
				delete cmd;
			}
		}
		catch (Exception ^ex)
		{
			Logger::Current->Warn("Failed to read projection dialects: " + cs->Name, ex);
		}
		finally
		{
			conn->Close();
		}
	}
	finally
	{
		delete conn;
	}
}

void ProjectionDatabase::RefreshDialects()
{
	_dialects->Clear();

//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using (DbConnection conn = _provider.CreateConnection(_dbname))
	DbConnection ^conn = _provider->CreateConnection(_dbname);
	try
	{
		conn->Open();
		try
		{
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using (DbCommand cmd = conn.CreateCommand())
			DbCommand ^cmd = conn->CreateCommand();
			try
			{
				// deleting recodrs
				cmd->CommandText = "SELECT * FROM [Dialects]";
				DbDataReader ^reader = cmd->ExecuteReader();

				if (reader->HasRows)
				{
					while (reader->Read())
					{
						_dialects->Add(reader->GetString(1), reader->GetInt32(0));
					}
				}
				delete cmd;
			}
			finally
			{
				delete cmd;
			}
		}
		finally
		{
			conn->Close();
		}
	}
	finally
	{
		delete conn;
	}
}

int ProjectionDatabase::EpsgCodeByDialectString(String ^proj)
{
	return _dialects->ContainsKey(proj) ? _dialects[proj] : -1;
}

int ProjectionDatabase::EpsgCodeByDialectString(ISpatialReference ^proj)
{
	auto code = EpsgCodeByDialectString(proj->ExportToProj4());

	if (code == -1)
	{
		code = EpsgCodeByDialectString(proj->ExportToWkt());
	}

	if (code == -1)
	{
		code = EpsgCodeByDialectString(proj->ExportToEsri());
	}

	return code;
}

bool ProjectionDatabase::ReadFromExecutablePath(String ^executablePath)
{
	try
	{
		String ^path = Path::GetDirectoryName(executablePath) + R"(\Projections\)";
		if (!Directory::Exists(path))
		{
			MessageService::Current->Info("Projections folder isn't found: " + path);
			return false;
		}

#if defined(SQLITE_DATABASE)
		auto extension = "*.db3";
#else
		auto extension = "*.mdb";
#endif

		auto files = Directory::GetFiles(path, extension);
		if (files->Length != 1)
		{
			auto msg = "Failed to load projection database. A single database is expected. Databases found: " + files->Length + "." + Environment::NewLine + "Path: " + path + Environment::NewLine;

			Logger::Current->Warn(msg);

			return false;
		}

		return Read(files[0]);
	}
	catch (Exception ^ex)
	{
		Logger::Current->Warn("Failed to read projection database. Identification of projections may not work correctly.", ex);
	}

	return true;
}

bool ProjectionDatabase::Read(String ^dbName)
{
	_dbname = dbName;

	// regions
	_listRegions = gcnew List<IRegion^>(30);
	ReadRegions();

	// countries
	_listCountries = gcnew List<ICountry^>(300);
	ReadCountries();

	// geographic CS
	_listGcs = gcnew List<IGeographicCs^>(800);
	ReadGcs();

	// projected CS
	_listPcs = gcnew List<IProjectedCs^>(3000);
	ReadPcs();

	// linking regions and countries
	for each (auto country in _listCountries)
	{
		if (_dctRegions->ContainsKey(country->RegionCode))
		{
			auto region = safe_cast<Region^>(_dctRegions[country->RegionCode]);
			region->Countries->Add(country);
		}
		else
		{
			Logger::Current->Warn("Specified region wasn't found: " + country->RegionCode);
		}
	}

	// regional GCS
	LinkGcsToRegion();

	// linking GCS to country
	LinkGcsToCountry();

	// linking PCS to GCS
	for each (auto pcs in _listPcs)
	{
		if (_dctGcs->ContainsKey(pcs->SourceCode))
		{
			auto gcs = safe_cast<GeographicCs^>(_dctGcs[pcs->SourceCode]);
			gcs->Projections->Add(pcs);
		}
		else
		{
			switch (pcs->Code)
			{
				case 5819:
				case 5820:
				case 5821:
					// they are fictitious, don't report them 
					// https ://mapwindow.atlassian.net/browse/CORE-51
					break;
				default:
					Logger::Current->Debug("Source geographic CS for projected CS wasn't found: " + pcs->Code);
					break;
			}
		}
	}

	// reading dialects
	RefreshDialects();

	return true;
}

void ProjectionDatabase::LinkGcsToRegion()
{
	auto conn = _provider->CreateConnection(_dbname);
	auto cmd = conn->CreateCommand();
	cmd->CommandText = Constants->SqlGcsByRegion;
	conn->Open();
	auto reader = cmd->ExecuteReader(CommandBehavior::CloseConnection);

	if (!reader->HasRows)
	{
		return;
	}

	while (reader->Read())
	{
		auto codeGcs = reader->GetInt32(1);
		if (!_dctGcs->ContainsKey(codeGcs))
		{
			continue;
		}

		auto gcs = safe_cast<GeographicCs^>(_dctGcs[codeGcs]);
		gcs->Type = GeographicalCsType::Regional;
		gcs->RegionCode = reader->GetInt32(0);
	}
}

void ProjectionDatabase::LinkGcsToCountry()
{
	auto conn = _provider->CreateConnection(_dbname);
	auto cmd = conn->CreateCommand();
	cmd->CommandText = Constants->SqlCsByCountry;

	conn->Open();
	auto reader = cmd->ExecuteReader(CommandBehavior::CloseConnection);

	if (reader->HasRows)
	{
		while (reader->Read())
		{
			auto codeCountry = reader->GetInt32(0);
			if (!_dctCountries->ContainsKey(codeCountry))
			{
				continue;
			}

			auto country = safe_cast<Country^>(_dctCountries[codeCountry]);

			auto projType = reader->GetString(2);
			if (projType == Constants->CsTypeGeographic_2D)
			{
				int codeGcs = reader->GetInt32(1);
				if (_dctGcs->ContainsKey(codeGcs))
				{
					auto gcs = safe_cast<GeographicCs^>(_dctGcs[codeGcs]);
					country->GeographicCs->Add(gcs);
				}
			}
			else if (projType == Constants->CsTypeProjected)
			{
				int codePcs = reader->GetInt32(1);
				country->ProjectedCs->Add(codePcs);
			}
		}
	}

	// global CS which should be added for each country
	auto listGlobalCs = _listGcs->Where(AnonymousMethod2)->ToList();

	for each (auto country in _listCountries)
	{
		for each (auto gcs in listGlobalCs)
		{
			country->GeographicCs->Add(gcs);
		}
	}
}

Object ^ProjectionDatabase::AnonymousMethod2(Object ^gcs)
{
	return gcs->AreaCode == Constants->CodeAreaWorld;
}

bool ProjectionDatabase::ReadRegions()
{
	_listRegions->Clear();

	DbConnection ^conn = _provider->CreateConnection(_dbname); // new DbConnection(get_ConectionString());
	DbCommand ^cmd = conn->CreateCommand();
	cmd->CommandText = Constants->SqlRegions;

	conn->Open();
	DbDataReader ^reader = cmd->ExecuteReader(CommandBehavior::CloseConnection);

	int codeColumn = ColumnIndexByName(reader, Constants->CmnCountryCode);
	int nameColumn = ColumnIndexByName(reader, Constants->CmnCountryName);
	int parentColumn = ColumnIndexByName(reader, Constants->CmnCountryParent);

	if (codeColumn == -1 || nameColumn == -1 || parentColumn == -1)
	{
		MessageService::Current->Warn("The expected field isn't found in the [Region] table.");
		return false;
	}

	if (reader->HasRows)
	{
		while (reader->Read())
		{
			Region ^region = gcnew Region();
			region->Code = reader->GetInt32(codeColumn);
			region->Name = reader->GetString(nameColumn);
			region->ParentCode = reader->GetInt32(parentColumn);
			_listRegions->Add(region);
			_dctRegions->Add(region->Code, region);
		}
	}

	return true;
}

int ProjectionDatabase::ColumnIndexByName(DbDataReader ^reader, String ^name)
{
	for (int i = 0; i < reader->FieldCount; i++)
	{
		if (String::Equals(name, reader->GetName(i), StringComparison::CurrentCultureIgnoreCase))
		{
			return i;
		}
	}
	return -1;
}

bool ProjectionDatabase::ReadCountries()
{
	_listCountries->Clear();

	DataTable ^dtCountries = get_Table(Constants->SqlCountries, false);
	if (dtCountries != nullptr)
	{
		for each (DataRow ^row in dtCountries->Rows)
		{
			Country ^country = gcnew Country();
			country->Code = safe_cast<int>(row[Constants->CmnCountryCode]);
			country->Name = safe_cast<String^>(row[Constants->CmnCountryName]);
			country->RegionCode = safe_cast<int>(row[Constants->CmnCountryParent]);
			country->Left = ParseDouble(row[Constants->CmnCountryXmin]);
			country->Right = ParseDouble(row[Constants->CmnCountryXmax]);
			country->Bottom = ParseDouble(row[Constants->CmnCountryYmin]);
			country->Top = ParseDouble(row[Constants->CmnCountryYmax]);
			_listCountries->Add(country);
			_dctCountries->Add(country->Code, country);
		}
	}
	return true;
}

bool ProjectionDatabase::ReadGcs()
{
	DataTable ^dt = get_Table(Constants->SqlGcs, false);
	if (dt == nullptr)
	{
		throw gcnew Exception("mwGRS query wansn't found in the database: " + _dbname);
	}

	_listGcs->Clear();

	for each (DataRow ^row in dt->Rows)
	{
		GeographicCs ^gcs = gcnew GeographicCs();
		gcs->Code = int::Parse(row[Constants->CmnCsCode]->ToString());
		gcs->Name = row[Constants->CmnCsName]->ToString();
		gcs->Left = ParseDouble(row[Constants->CmnCsLeft]);
		gcs->Right = ParseDouble(row[Constants->CmnCsRight]);
		gcs->Top = ParseDouble(row[Constants->CmnCsNorth]);
		gcs->Bottom = ParseDouble(row[Constants->CmnCsSouth]);
		gcs->AreaCode = int::Parse(row[Constants->CmnCsAreaCode]->ToString());
		gcs->Scope = (row[Constants->CmnCsScope])->ToString();
		gcs->AreaName = (row[Constants->CmnCsAreaName])->ToString();
		gcs->Remarks = (row[Constants->CmnCsRemarks])->ToString();
		gcs->Proj4 = (row[Constants->CmnCsProj4])->ToString();
		gcs->EsriName = (row[Constants->EsriName])->ToString();

		// setting type of GCS
		gcs->Type = (Math::Abs(gcs->Left - (-180.0f)) > 0 || Math::Abs(gcs->Bottom - (-90.0f)) > 0 || Math::Abs(gcs->Right - 180.0f) > 0 || Math::Abs(gcs->Top - 90.0f) > 0) ? GeographicalCsType::Local : GeographicalCsType::Global;

		_listGcs->Add(gcs);

		// adding to hastable
		_dctGcs->Add(gcs->Code, gcs);
	}

	return true;
}

bool ProjectionDatabase::ReadPcs()
{
	_listPcs->Clear();

	DbConnection ^conn = _provider->CreateConnection(_dbname); // new DbConnection(get_ConectionString());
	DbCommand ^cmd = conn->CreateCommand();
	cmd->CommandText = Constants->SqlPcs;

	conn->Open();
	DbDataReader ^reader = cmd->ExecuteReader(CommandBehavior::CloseConnection);

	int codeColumn = ColumnIndexByName(reader, Constants->CmnCsCode);
	int nameColumn = ColumnIndexByName(reader, Constants->CmnCsName);
	int sourceColumn = ColumnIndexByName(reader, Constants->CmnCsSource);
	int leftColumn = ColumnIndexByName(reader, Constants->CmnCsLeft);
	int rightColumn = ColumnIndexByName(reader, Constants->CmnCsRight);
	int bottomColumn = ColumnIndexByName(reader, Constants->CmnCsSouth);
	int topColumn = ColumnIndexByName(reader, Constants->CmnCsNorth);
	int areaNameColumn = ColumnIndexByName(reader, Constants->CmnCsAreaName);
	int remarksColumn = ColumnIndexByName(reader, Constants->CmnCsRemarks);
	int scopeColumn = ColumnIndexByName(reader, Constants->CmnCsScope);
	int typeColumn = ColumnIndexByName(reader, Constants->CmnCsProjection);
	int localColumn = ColumnIndexByName(reader, Constants->CmnCsLocal);
	int proj4Column = ColumnIndexByName(reader, Constants->CmnCsProj4);
	int esriNameColumn = ColumnIndexByName(reader, Constants->EsriName);

	if (codeColumn == -1 || nameColumn == -1 || sourceColumn == -1 || leftColumn == -1 || rightColumn == -1 || bottomColumn == -1 || topColumn == -1 || areaNameColumn == -1 || remarksColumn == -1 || scopeColumn == -1 || typeColumn == -1 || localColumn == -1 || proj4Column == -1 || esriNameColumn == -1)
	{
		MessageService::Current->Warn("The expected field isn't found in the [Coordinate Systems] table");
		return false;
	}

	if (reader->HasRows)
	{
		while (reader->Read())
		{
			auto pcs = gcnew ProjectedCs();
			pcs->Code = reader->GetInt32(codeColumn);
			pcs->Name = reader->GetString(nameColumn);
			pcs->Left = reader->GetDouble(leftColumn);
			pcs->Right = reader->GetDouble(rightColumn);
			pcs->Top = reader->GetDouble(topColumn);
			pcs->Bottom = reader->GetDouble(bottomColumn);
			pcs->SourceCode = reader->GetInt32(sourceColumn);
			pcs->Scope = reader->GetString(scopeColumn);
			pcs->AreaName = reader->GetString(areaNameColumn);
			pcs->Proj4 = (!reader->IsDBNull(proj4Column)) ? reader->GetString(proj4Column) : "";
			pcs->ProjectionType = (!reader->IsDBNull(typeColumn)) ? reader->GetString(typeColumn) : "";
			pcs->Remarks = (!reader->IsDBNull(remarksColumn)) ? reader->GetString(remarksColumn) : "";
			pcs->Local = false;
			pcs->EsriName = (!reader->IsDBNull(esriNameColumn)) ? reader->GetString(esriNameColumn) : "";

			if (!reader->IsDBNull(localColumn))
			{
				pcs->Local = reader->GetBoolean(localColumn);
			}

			_listPcs->Add(pcs);
		}
	}
	return true;
}

double ProjectionDatabase::ParseDouble(Object ^val)
{
	if (val == nullptr)
	{
		return 0.0;
	}

	String ^s = val->ToString();
	return s != "" ? double::Parse(s) : 0.0;
}

DataTable ^ProjectionDatabase::get_Table(String ^commandText, bool tableDirect)
{
	DbDataAdapter ^adapter = _provider->CreateDataAdapter();
	DbConnection ^conn = _provider->CreateConnection(_dbname);

	try
	{
		DataTable ^dt = gcnew DataTable();
		DbCommand ^cmd = conn->CreateCommand();

		cmd->CommandType = tableDirect ? CommandType::TableDirect : CommandType::Text;
		cmd->CommandText = commandText;

		adapter->SelectCommand = cmd;
		adapter->Fill(dt);

		return dt;
	}
	catch (Exception ^ex)
	{
		Logger::Current->Error("Failed to open projection table: " + commandText, ex);
		return nullptr;
	}
}

void ProjectionDatabase::UpdateProj4Strings(String ^dbName)
{
	auto ds = gcnew DataSet();
	DbDataAdapter ^adapter = _provider->CreateDataAdapter();
	DbConnection ^conn = _provider->CreateConnection(dbName);

	try
	{
		auto dt = gcnew DataTable();
		DbCommand ^cmd = conn->CreateCommand();
		cmd->CommandText = "SELECT [COORD_REF_SYS_CODE], [proj4] FROM [Coordinate Reference System]";
		adapter->SelectCommand = cmd;
		adapter->Fill(dt);

		DbCommand ^cmdUpdate = conn->CreateCommand();
		cmdUpdate->CommandText = "UPDATE [Coordinate Reference System] SET proj4 = @proj4 WHERE COORD_REF_SYS_CODE = @cs";

		DbParameter ^param = _provider->CreateParameter();
		param->ParameterName = "@proj4";
		param->DbType = DbType::String;
		param->Size = 254;
		param->SourceColumn = "proj4";
		cmdUpdate->Parameters->Add(param);

		param = _provider->CreateParameter();
		param->ParameterName = "@cs";
		param->DbType = DbType::Int32;
		param->Size = 10;
		param->SourceColumn = "COORD_REF_SYS_CODE";
		cmdUpdate->Parameters->Add(param);

		adapter->UpdateCommand = cmdUpdate;

		int count = 0;
		ISpatialReference ^proj = gcnew SpatialReference();
		for (int i = 0; i < dt->Rows->Count; i++)
		{
			int code = safe_cast<int>(dt->Rows[i][0]);
			if (proj->ImportFromEpsg(code))
			{
				String ^proj4 = proj->ExportToProj4();
				dt->Rows[i][1] = proj4;
				count++;
			}
		}

		adapter->Update(dt);
		MessageService::Current->Info(String::Format("Records updated: {0}", count));
	}
	finally
	{
		ds->Clear();
	}
}

bool ProjectionDatabase::UpdateEsriName(String ^dbName)
{
	int count = 0;

	try
	{
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using (DbDataAdapter adapter = _provider.CreateDataAdapter())
		DbDataAdapter ^adapter = _provider->CreateDataAdapter();
		try
		{
//C# TO C++ CONVERTER NOTE: The following 'using' block is replaced by its C++ equivalent:
//ORIGINAL LINE: using (DbConnection conn = _provider.CreateConnection(dbName))
			DbConnection ^conn = _provider->CreateConnection(dbName);
			try
			{
				auto dt = gcnew DataTable();
				DbCommand ^cmd = conn->CreateCommand();
				cmd->CommandText = "SELECT [COORD_REF_SYS_CODE], [EsriName] FROM [Coordinate Systems]";
				adapter->SelectCommand = cmd;
				adapter->Fill(dt);

				DbCommand ^cmdUpdate = conn->CreateCommand();
				cmdUpdate->CommandText = "UPDATE [Coordinate Systems] SET EsriName = @esriName WHERE COORD_REF_SYS_CODE = @cs";

				DbParameter ^param = _provider->CreateParameter();
				param->ParameterName = "@esriName";
				param->DbType = DbType::String;
				param->Size = 100;
				param->SourceColumn = "esriName";
				cmdUpdate->Parameters->Add(param);

				param = _provider->CreateParameter();
				param->ParameterName = "@cs";
				param->DbType = DbType::Int32;
				param->Size = 10;
				param->SourceColumn = "COORD_REF_SYS_CODE";
				cmdUpdate->Parameters->Add(param);

				adapter->UpdateCommand = cmdUpdate;

				auto proj = gcnew SpatialReference();
				for (int i = 0; i < dt->Rows->Count; i++)
				{
					auto code = safe_cast<int>(dt->Rows[i][0]);
					if (proj->ImportFromEpsg(code))
					{
						auto projEsri = proj->MorphToEsri();
						if (projEsri != nullptr)
						{
							dt->Rows[i][1] = projEsri->Name;
							count++;
						}
					}
				}

				adapter->Update(dt);
			}
			finally
			{
				delete conn;
			}
		}
		finally
		{
			delete adapter;
		}
	}
	catch (Exception ^ex)
	{
		String ^msg = "Failed to update ESRI name for registered coordinate systems.";
		Logger::Current->Error(msg, ex);
		MessageService::Current->Warn(msg + ": " + ex->Message);
		return false;
	}

	MessageService::Current->Info(String::Format("Records updated: {0}", count));
	return true;
}