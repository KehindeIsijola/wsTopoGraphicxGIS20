#pragma once

#include "../../../MapWinInterfaces/Interfaces.h"
#include <string>
#include <unordered_map>
#include <vector>
#include <stdexcept>
#include <any>
#include "exceptionhelper.h"
#include "stringhelper.h"
#include "tangible_filesystem.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Controls { namespace Projections { class Region; } } }
namespace MapWindow { namespace Controls { namespace Projections { class Country; } } }
namespace MapWindow { namespace Controls { namespace Projections { class GeographicCS; } } }
namespace MapWindow { namespace Controls { namespace Projections { class ProjectedCS; } } }
namespace MapWindow { namespace Controls { namespace Projections { class CoordinateSystem; } } }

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
				std::vector<MapWindow::Controls::Projections::GeographicCS*> m_listGCS;
				std::vector<MapWindow::Controls::Projections::ProjectedCS*> m_listPCS;

				IDataProvider *m_provider = nullptr;
		//		#endregion

		//		#region Constructor
				/// <summary>
				/// Constructor. Sets SqLite provider
				/// </summary>
			public:
				virtual ~ProjectionDatabase()
				{
					delete m_dctRegions;
					delete m_dctCountries;
					delete m_dctGCS;
					delete m_provider;
				}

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
				std::vector<MapWindow::Controls::Projections::GeographicCS*> getGeographicCS() const;

				/// <summary>
				/// Returns list of regions
				/// </summary>
				std::vector<MapWindow::Controls::Projections::ProjectedCS*> getProjectedCS() const;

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
				bool ReadGCS(std::vector<MapWindow::Controls::Projections::GeographicCS*> &list);

				/// <summary>
				/// Reads list of Projected CS
				/// </summary>
				/// <returns></returns>
				bool ReadPCS(std::vector<MapWindow::Controls::Projections::ProjectedCS*> &list);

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
