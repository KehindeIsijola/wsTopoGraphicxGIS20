#include <string>
#include <unordered_map>
#include <vector>
#include <stdexcept>
#include <any>
#include "exceptionhelper.h"
#include "stringhelper.h"
#include "tangible_filesystem.h"

// EPSG Reference: a tool for visualization of EPSG coordinate system database
// Author: Sergei Leschinski

#define SQLITE_DATABASE

namespace MapWindow
{
	namespace Controls
	{
		namespace Projections
		{
			using namespace MapWindow::Data;

			/// <summary>
			/// Serach types used by GetCoordinateSystemFunction
			/// </summary>
			enum class ProjectionSearchType
			{
				/// <summary>
				/// Only comparison by name among geographic and projected coordinate systems is made
				/// </summary>
				Standard = 0,

				/// <summary>
				/// Same as standard, but additional after using proj4 export-import operation
				/// </summary>
				Enhanced = 1,

				/// <summary>
				/// The same as enhanced, but dialects are used
				/// </summary>
				UseDialects = 2,
			};

			/// <summary>
			/// Encapsulates all the interaction with modified EPSG projections database
			/// </summary>
			class ProjectionDatabase : public MapWindow::Interfaces::IProjectionDatabase
			{
		//		#region Constants

				// names of columns in Regions table
			private:
				static const std::wstring CMN_REGION_CODE;
				static const std::wstring CMN_REGION_NAME;
				static const std::wstring CMN_REGION_PARENT;
				static const std::wstring CMN_REGION_INDEX;

				// names of columns in Country table
				static const std::wstring CMN_COUNTRY_CODE;
				static const std::wstring CMN_COUNTRY_NAME;
				static const std::wstring CMN_COUNTRY_PARENT;

				static const std::wstring CMN_COUNTRY_XMIN;
				static const std::wstring CMN_COUNTRY_XMAX;
				static const std::wstring CMN_COUNTRY_YMIN;
				static const std::wstring CMN_COUNTRY_YMAX;

				// names of columns for both GCS and PCS tables
				static const std::wstring CMN_CS_CODE;
				static const std::wstring CMN_CS_NAME;
				static const std::wstring CMN_CS_AREA_CODE;
				static const std::wstring CMN_CS_SOUTH;
				static const std::wstring CMN_CS_NORTH;
				static const std::wstring CMN_CS_LEFT;
				static const std::wstring CMN_CS_RIGHT;
				static const std::wstring CMN_CS_SOURCE;
				static const std::wstring CMN_CS_PROJECTION;
				static const std::wstring CMN_CS_SCOPE;
				static const std::wstring CMN_CS_LOCAL;
				static const std::wstring CMN_CS_AREA_NAME;
				static const std::wstring CMN_CS_REMARKS;
				static const std::wstring CMN_CS_Proj4;

				// types of CS used
				static const std::wstring CS_TYPE_GEOGRAPHIC_2D;
				static const std::wstring CS_TYPE_GEOGRAPHIC_3D;
				static const std::wstring CS_TYPE_PROJECTED;

				// sql queries
				static const std::wstring SQL_REGIONS; //"SELECT * FROM [mwRegions] ORDER BY [Index]";
				static const std::wstring SQL_COUNTRIES;
				static const std::wstring SQL_GCS;
				static const std::wstring SQL_PCS;
				static const std::wstring SQL_CS_BY_COUNTRY;
				static const std::wstring SQL_GCS_BY_REGION;

				int CODE_AREA_WORLD = 1262;

		//		#endregion

		//		#region Local variables

				// The filename of the database 
				std::wstring m_dbname = L"";

				// return GCS structure by its code
				Hashtable *m_dctRegions = new Hashtable();
				Hashtable *m_dctCountries = new Hashtable();
				Hashtable *m_dctGCS = new Hashtable();
				std::unordered_map<std::wstring, int> m_dialects;

				// list of geographic CS
				std::vector<Region*> m_listRegions;
				std::vector<Country*> m_listCountries;
				std::vector<GeographicCS*> m_listGCS = std::vector<getGeographicCS()*>();
				std::vector<ProjectedCS*> m_listPCS = std::vector<getProjectedCS()*>();

				IDataProvider *m_provider = nullptr;
		//		#endregion

		//		#region Constructor
				/// <summary>
				/// Constructor. Sets SqLite provider
				/// </summary>
			public:
				ProjectionDatabase();

				/// <summary>
				/// Constructor
				/// </summary>
				ProjectionDatabase(IDataProvider *provider);

				/// <summary>
				/// Creates a new instance of the EpsgDatabase class
				/// </summary>
				ProjectionDatabase(const std::wstring &databaseName, IDataProvider *provider);
		//		#endregion

		//		#region Coordinate system searching
				/// <summary>
				/// Gets coordinate system by EPSG code
				/// </summary>
				/// <param name="epsgCode">EPSG code of the projection</param>
				CoordinateSystem *GetCoordinateSystem(int epsgCode);

				/// <summary>
				/// Gets coordinate system from database for specified projection string. Any projection format can be used.
				/// </summary>
				CoordinateSystem *GetCoordinateSystem(const std::wstring &str, ProjectionSearchType searchType);

				/// <summary>
				/// Returns coordinate system object associated with given GeoProjection.
				/// This property is computationally expensive.
				/// </summary>
				CoordinateSystem *GetCoordinateSystem(MapWinGIS::GeoProjection *projection, ProjectionSearchType searchType);

				/// <summary>
				/// Searches coordinate system
				/// </summary>
			private:
				CoordinateSystem *GetCoordinateSystemCore(MapWinGIS::GeoProjection *proj);
		//		#endregion

		//		#region Properties
				/// <summary>
				/// Gets databass name
				/// </summary>
			public:
				std::wstring getName() const;

				/// <summary>
				/// Returns list of regions
				/// </summary>
				std::vector<Region*> getRegions() const;

				/// <summary>
				/// Returns list of regions
				/// </summary>
				std::vector<Country*> getCountries() const;

				/// <summary>
				/// Returns list of regions
				/// </summary>
				std::vector<GeographicCS*> getGeographicCS() const;

				/// <summary>
				/// Returns list of regions
				/// </summary>
				std::vector<ProjectedCS*> getProjectedCS() const;

				/// <summary>
				/// Gets the unified list of geographical and projected ccordinate systems
				/// </summary>
				std::vector<CoordinateSystem*> getCoordinateSystems() const;

		//		#endregion

		//		#region Dialects
				/// <summary>
				/// Save dialects to the database
				/// </summary>
				void SaveDialects(CoordinateSystem *cs);

				/// <summary>
				/// Reads dialects for a given coordinate system
				/// </summary>
				void ReadDialects(CoordinateSystem *cs);

				/// <summary>
				/// Refreshes the dictionary with the complete list of dialects. Should be called a single time before EpsgCodeByDialectString call.
				/// </summary>
				void RefreshDialects();

				/// <summary>
				/// Returns code that correspnds to the given dialect string
				/// </summary>
				/// <param name="proj">Projection string in either proj4 or WKT format</param>
				/// <returns>EPSG code</returns>
				int EpsgCodeByDialectString(const std::wstring &proj);

				/// <summary>
				/// Returns code that correspnds to the given dialect string
				/// </summary>
				/// <param name="proj">Projection object; WKT, proj4 formats will be tested</param>
				/// <returns>EPSG code</returns>
				int EpsgCodeByDialectString(MapWinGIS::GeoProjection *proj);
		//		#endregion

		//		#region Reading
				/// <summary>
				/// Reads the database
				/// </summary>
				/// <param name="executablePath">The path to MapWindow.exe</param>
				/// <returns></returns>
				bool ReadFromExecutablePath(const std::wstring &executablePath);

				/// <summary>
				/// Queries database and fill the list of GCS
				/// There are 4 levels in hierarchy: Regions->Countries->GCS->PCS
				/// The linking inforation:
				/// Regions->Countries (Countries.REGION_CODE on Region.REGION_cODE)
				/// Regions->GCS (mwGCSByRegion)
				/// Countries->GCS (mwGCSByCountry)
				/// GCS->PCS (PCS.SOUCRCE_CODE on GCS.CODE)
				/// </summary>
				bool Read(const std::wstring &dbName);

				/// <summary>
				/// Links geographic CS to countries
				/// </summary>
			private:
				void LinkGCSToRegion();

				/// <summary>
				/// Links geographic CS to countries
				/// </summary>
				void LinkGCSToCountry();

				/// <summary>
				/// Reads region from database and 
				/// </summary>
				/// <returns></returns>
				bool ReadRegions(std::vector<Region*> &list);

				/// <summary>
				/// Returns index of the field by its name and -1 in case none field with such name exists
				/// </summary>
				int ColumnIndexByName(DbDataReader *reader, const std::wstring &name);

				/// <summary>
				/// Reading countries
				/// </summary>
				bool ReadCountries(std::vector<Country*> &list);

				/// <summary>
				/// Reads list of geographic CS
				/// </summary>
				bool ReadGCS(std::vector<GeographicCS*> &list);

				/// <summary>
				/// Reads list of Projected CS
				/// </summary>
				/// <returns></returns>
				bool ReadPCS(std::vector<ProjectedCS*> &list);

		//		#endregion

		//		#region Utilities
				/// <summary>
				/// Parses double value.
				/// </summary>
				/// <param name="val"></param>
				/// <returns>0.0 on failure.</returns>
				double ParseDouble(std::any val);

				/// <summary>
				/// Returns coonection string for EPSG database
				/// </summary>
				//internal string get_ConectionString()
				//{
				//    return "Provider=Microsoft.Jet.OLEDB.4.0;Data Source=" + m_dbname + ";User Id=admin;Password=;";
				//}

				/// <summary>
				/// Returns selected table form the database
				/// </summary>
				/// <param name="commandText"></param>
				/// <param name="tableDirect"></param>
			public:
				DataTable *get_Table(const std::wstring &commandText, bool tableDirect);
		//		#endregion

		//		#region Fill country by area
				/// <summary>
				/// Utility function to fill one of the tables fo modified EPSG database
				/// </summary>
				/// <param name="dbName">The filename of database to work with</param>
				void FillCountryByArea(const std::wstring &dbName);
		//		#endregion

		//		#region UpdateProj4
				/// <summary>
				/// Updates proj4 strings in the proj4 column of coordinate reference systems table
				/// Assumes that there is Coordinate Reference System table in the database (was removed from Sqlite).
				/// </summary>
				/// <returns></returns>
				void UpdateProj4Strings(const std::wstring &dbName);
		//		#endregion
			};
		}
	}
}

//stringhelper.h:

//----------------------------------------------------------------------------------------
//	Copyright © 2004 - 2018 Tangible Software Solutions, Inc.
//	This class can be used by anyone provided that the copyright notice remains intact.
//
//	This class is used to replace some string methods, including
//	conversions to or from strings.
//----------------------------------------------------------------------------------------
#include <string>
#include <sstream>
#include <vector>
#include <exception>

class StringHelper
{
public:
	static std::wstring toLower(std::wstring source)
	{
		std::transform(source.begin(), source.end(), source.begin(), std::tolower);
		return source;
	}

	static std::wstring toUpper(std::wstring source)
	{
		std::transform(source.begin(), source.end(), source.begin(), std::toupper);
		return source;
	}

	static std::wstring trimStart(std::wstring source, const std::wstring &trimChars = L" \t\n\r\v\f")
	{
		return source.erase(0, source.find_first_not_of(trimChars));
	}

	static std::wstring trimEnd(std::wstring source, const std::wstring &trimChars = L" \t\n\r\v\f")
	{
		return source.erase(source.find_last_not_of(trimChars) + 1);
	}

	static std::wstring trim(std::wstring source, const std::wstring &trimChars = L" \t\n\r\v\f")
	{
		return trimStart(trimEnd(source, trimChars), trimChars);
	}

	static std::wstring replace(std::wstring source, const std::wstring &find, const std::wstring &replace)
	{
		size_t pos = 0;
		while ((pos = source.find(find, pos)) != std::string::npos)
		{
			source.replace(pos, find.length(), replace);
			pos += replace.length();
		}
		return source;
	}

	static bool startsWith(const std::wstring &source, const std::wstring &value)
	{
		if (source.length() < value.length())
			return false;
		else
			return source.compare(0, value.length(), value) == 0;
	}

	static bool endsWith(const std::wstring &source, const std::wstring &value)
	{
		if (source.length() < value.length())
			return false;
		else
			return source.compare(source.length() - value.length(), value.length(), value) == 0;
	}

	static std::vector<std::wstring> split(const std::wstring &source, wchar_t delimiter)
	{
		std::vector<std::wstring> output;
		std::wistringstream ss(source);
		std::wstring nextItem;

		while (std::getline(ss, nextItem, delimiter))
		{
			output.push_back(nextItem);
		}

		return output;
	}

	template<typename T>
	static std::wstring toString(const T &subject)
	{
		std::wostringstream ss;
		ss << subject;
		return ss.str();
	}

	template<typename T>
	static T fromString(const std::wstring &subject)
	{
		std::wistringstream ss(subject);
		T target;
		ss >> target;
		return target;
	}

	static bool isEmptyOrWhiteSpace(const std::wstring &source)
	{
		if (source.length() == 0)
			return true;
		else
		{
			for (int index = 0; index < source.length(); index++)
			{
				if (!std::isspace(source[index]))
					return false;
			}

			return true;
		}
	}

	template<typename T>
	static std::wstring formatSimple(const std::wstring &input, T arg0)
	{
		std::wostringstream ss;
		int lastCloseBrace = -1;
		int openBrace = -1;
		while ((openBrace = input.find(L'{', openBrace + 1)) > -1)
		{
			if (openBrace + 1 < input.length())
			{
				if (input[openBrace + 1] == L'{')
				{
					openBrace++;
					continue;
				}

				int closeBrace = input.find(L'}', openBrace + 1);
				if (closeBrace > -1)
				{
					ss << input.substr(lastCloseBrace + 1, openBrace - lastCloseBrace - 1);
					lastCloseBrace = closeBrace;

					std::wstring index = trim(input.substr(openBrace + 1, closeBrace - openBrace - 1));
					if (index == L"0")
						ss << arg0;
					else
						throw std::runtime_error("Only simple positional format specifiers are handled by the 'formatSimple' helper method.");
				}
			}
		}

		if (lastCloseBrace + 1 < input.length())
			ss << input.substr(lastCloseBrace + 1);

		return ss.str();
	}

	template<typename T1, typename T2>
	static std::wstring formatSimple(const std::wstring &input, T1 arg0, T2 arg1)
	{
		std::wostringstream ss;
		int lastCloseBrace = -1;
		int openBrace = -1;
		while ((openBrace = input.find(L'{', openBrace + 1)) > -1)
		{
			if (openBrace + 1 < input.length())
			{
				if (input[openBrace + 1] == L'{')
				{
					openBrace++;
					continue;
				}

				int closeBrace = input.find(L'}', openBrace + 1);
				if (closeBrace > -1)
				{
					ss << input.substr(lastCloseBrace + 1, openBrace - lastCloseBrace - 1);
					lastCloseBrace = closeBrace;

					std::wstring index = trim(input.substr(openBrace + 1, closeBrace - openBrace - 1));
					if (index == L"0")
						ss << arg0;
					else if (index == L"1")
						ss << arg1;
					else
						throw std::runtime_error("Only simple positional format specifiers are handled by the 'formatSimple' helper method.");
				}
			}
		}

		if (lastCloseBrace + 1 < input.length())
			ss << input.substr(lastCloseBrace + 1);

		return ss.str();
	}

	template<typename T1, typename T2, typename T3>
	static std::wstring formatSimple(const std::wstring &input, T1 arg0, T2 arg1, T3 arg2)
	{
		std::wostringstream ss;
		int lastCloseBrace = -1;
		int openBrace = -1;
		while ((openBrace = input.find(L'{', openBrace + 1)) > -1)
		{
			if (openBrace + 1 < input.length())
			{
				if (input[openBrace + 1] == L'{')
				{
					openBrace++;
					continue;
				}

				int closeBrace = input.find(L'}', openBrace + 1);
				if (closeBrace > -1)
				{
					ss << input.substr(lastCloseBrace + 1, openBrace - lastCloseBrace - 1);
					lastCloseBrace = closeBrace;

					std::wstring index = trim(input.substr(openBrace + 1, closeBrace - openBrace - 1));
					if (index == L"0")
						ss << arg0;
					else if (index == L"1")
						ss << arg1;
					else if (index == L"2")
						ss << arg2;
					else
						throw std::runtime_error("Only simple positional format specifiers are handled by the 'formatSimple' helper method.");
				}
			}
		}

		if (lastCloseBrace + 1 < input.length())
			ss << input.substr(lastCloseBrace + 1);

		return ss.str();
	}
};

//tangible_filesystem.h:

//----------------------------------------------------------------------------------------
//	Copyright © 2004 - 2018 Tangible Software Solutions, Inc.
//	This class can be used by anyone provided that the copyright notice remains intact.
//
//	This class is used to replace some static .NET file and folder method calls
//	with std::filesystem method calls.
//----------------------------------------------------------------------------------------
#include <string>
#include <filesystem>

class FileSystem
{
public:
	static void createDirectory(const std::wstring &path)
	{
		std::filesystem::create_directory(pathFromString(path));
	}

	static bool fileExists(const std::wstring &path)
	{
		return std::filesystem::is_regular_file(pathFromString(path));
	}

	static bool directoryExists(const std::wstring &path)
	{
		return std::filesystem::is_directory(pathFromString(path));
	}

	static std::wstring combine(const std::wstring &path1, const std::wstring &path2)
	{
		return (pathFromString(path1) / pathFromString(path2)).generic_wstring();
	}

	static bool isPathRooted(const std::wstring &path)
	{
		return pathFromString(path).has_root_path();
	}

	static std::wstring getFullPath(const std::wstring &path)
	{
		return std::filesystem::absolute(pathFromString(path)).generic_wstring();
	}

	static std::wstring getFileName(const std::wstring &path)
	{
		return std::filesystem::path(pathFromString(path)).filename().generic_wstring();
	}

	static std::wstring getDirectoryName(const std::wstring &path)
	{
		return std::filesystem::path(pathFromString(path)).parent_path().generic_wstring();
	}

	static std::wstring getCurrentDirectory()
	{
		return std::filesystem::current_path().generic_wstring();
	}

	static void copyFile(const std::wstring &path1, const std::wstring &path2)
	{
		std::filesystem::copy_file(pathFromString(path1), pathFromString(path2));
	}

	static void renamePath(const std::wstring &path1, const std::wstring &path2)
	{
		std::filesystem::rename(pathFromString(path1), pathFromString(path2));
	}

	static wchar_t preferredSeparator()
	{
		return std::filesystem::path::preferred_separator;
	}

private:
	static std::filesystem::path pathFromString(const std::wstring &path)
	{
		return std::filesystem::path(&path[0]);
	}
};

//exceptionhelper.h:

#include <exception>

class NullReferenceException : public std::exception
{
private:
    std::string msg;

public:
    NullReferenceException(const std::string& message = "") : msg(message)
    {
    }

    const char * what() const throw()
    {
        return msg.c_str();
    }
};

class FileNotFoundException : public std::exception
{
private:
    std::string msg;

public:
    FileNotFoundException(const std::string& message = "") : msg(message)
    {
    }

    const char * what() const throw()
    {
        return msg.c_str();
    }
};