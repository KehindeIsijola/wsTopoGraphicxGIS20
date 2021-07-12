#pragma once

#include <string>
#include <vector>
#include <any>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Controls { namespace Projections { class Country; } } }
namespace MapWindow { namespace Controls { namespace Projections { class GeographicCS; } } }
namespace MapWindow { namespace Controls { namespace Projections { class ProjectedCS; } } }

// ----------------------------------------------------------------------------
// MapWindow.Controls.Projections: store controls to work with EPSG projections
// database
// Author: Sergei Leschinski
// ----------------------------------------------------------------------------

namespace MapWindow
{
	namespace Controls
	{
		namespace Projections
		{

			/// <summary>
			/// The type of geographic coordinate system
			/// </summary>
			enum class GeographicalCSType
			{
				/// <summary>
				/// Coordinate system used for a single country
				/// </summary>
				Local = 0,

				/// <summary>
				/// Coordinate system used inside certain region
				/// </summary>
				Regional = 1,

				/// <summary>
				/// Coordinate system used around the World
				/// </summary>
				Global = 2,
			};

			/// <summary>
			/// Structure to hold information about region
			/// </summary>
			class Region
			{
				/// <summary>
				/// The name of the region
				/// </summary>
			public:
				std::wstring Name;

				/// <summary>
				/// The code of the region
				/// </summary>
				int Code = 0;

				/// <summary>
				/// The code of the parent region
				/// </summary>
				int ParentCode = 0;

				/// <summary>
				/// The list of countries belonging to the region
				/// </summary>
				std::vector<Country*> Countries;


			};

			/// <summary>
			/// Structure to hold information about country
			/// </summary>
			class Country : public Territory
			{
				/// <summary>
				/// A code of region, the country belong to
				/// </summary>
			public:
				int RegionCode = 0;

				/// <summary>
				/// List of Geographical coordinate systems for the country
				/// </summary>
				std::vector<GeographicCS*> GeographicCS;

				/// <summary>
				/// EPSG codes of projetcted coordinate systems for the region (references can be obtained through GCS list)
				/// </summary>
				std::vector<int> ProjectedCS;
			};

			class CoordinateSystem : public Territory
			{
				/// <summary>
				/// A string describing the scope from EPSG database, typically names of countries
				/// </summary>
			public:
				std::wstring Scope;

				/// <summary>
				/// Text description of the area coordinate system applies to
				/// </summary>
				std::wstring AreaName;

				/// <summary>
				/// Remarks on coordinate system
				/// </summary>
				std::wstring Remarks;

				/// <summary>
				/// Settings name as string representation
				/// </summary>
				std::wstring ToString() override;

				/// <summary>
				/// Proj4 string for the coordinate system
				/// </summary>
				std::wstring proj4;

				/// <summary>
				/// List of alternative proj4 formulations of the given projection
				/// </summary>
				std::vector<std::wstring> Dialects;

				/// <summary>
				/// Creates a new instance of the CoordinateSystem class
				/// </summary>
				CoordinateSystem();

				/// <summary>
				/// Gets the extents where coordinate system is applicable (decimal degrees)
				/// </summary>
				MapWinGIS::Extents *getExtents() const;
			};

			/// <summary>
			/// Structure to hold information about GCS
			/// </summary>
			class GeographicCS : public CoordinateSystem
			{
				/// <summary>
				/// List of projections for geographical coordinate system
				/// </summary>
			public:
				std::vector<ProjectedCS*> Projections;

				/// <summary>
				/// The type of geogrphical coordinate system
				/// </summary>
				GeographicalCSType Type = static_cast<GeographicalCSType>(0);

				/// <summary>
				/// The code area from EPSG database
				/// </summary>
				int AreaCode = 0;

				/// <summary>
				/// The code of region coordinate system belongs to (for regional systems only)
				/// </summary>
				int RegionCode = 0;

			private:
				Hashtable *m_dctProjections = nullptr;

				/// <summary>
				/// Fast search for projection by it's code (hashtable)
				/// </summary>
				/// <param name="pcsCode"></param>
			public:
				virtual ~GeographicCS()
				{
					delete m_dctProjections;
				}

				ProjectedCS *ProjectionByCode(int pcsCode);

				/// <summary>
				/// Settings name as string representation
				/// </summary>
				//public override string ToString()
				//{
				//    return base.Name == "" ? "not defined" : base.Name;
				//}
			};

			/// <summary>
			/// Structure to hold information about PCS
			/// </summary>
			class ProjectedCS : public CoordinateSystem
			{
				/// <summary>
				/// EPSG code of source geographic coordinate system
				/// </summary>
			public:
				int SourceCode = 0;

				/// <summary>
				/// The type of projection (custom clasification for particular systems)
				/// </summary>
				std::wstring ProjectionType;

				/// <summary>
				/// Units of measure
				/// </summary>
				int Units = 0;

				/// <summary>
				/// Marks local projection, that should be shown under country node only
				/// </summary>
				bool Local = false;

				/// <summary>
				/// Settings name as string representation
				/// </summary>
				//public override string ToString()
				//{
				//    return base.Name == "" ? "not defined" : base.Name;
				//}
			};

			/// <summary>
			/// Base class fro coordinate systems and countries
			/// </summary>
			class Territory
			{
				/// <summary>
				/// The code of territory (coordinate system , country or region)
				/// </summary>
			public:
				int Code = 0;

				/// <summary>
				/// The name of territory
				/// </summary>
				std::wstring Name;

				/// <summary>
				/// The left bound
				/// </summary>
				double Left = 0;

				/// <summary>
				/// The right bound
				/// </summary>
				double Right = 0;

				/// <summary>
				/// The top bound
				/// </summary>
				double Top = 0;

				/// <summary>
				/// The bottom bound
				/// </summary>
				double Bottom = 0;
				bool IsActive = false; // fall within bounds

				/// <summary>
				/// Settings name as string representation
				/// </summary>
				std::wstring ToString() override;
			};
		}
	}
}
