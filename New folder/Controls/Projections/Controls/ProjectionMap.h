#pragma once

#include <string>
#include <any>
#include "tangible_event.h"
#include "tangible_filesystem.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Controls { namespace Projections { class Territory; } } }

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
			using namespace AxMapWinGIS;

			/// <summary>
			/// A control which encapsulates the loading of World map and drawing the bounds of coordinate systems (projections) on it
			/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in native C++:
//ORIGINAL LINE: [ToolboxItem(true)][ToolboxBitmap(typeof(AxMapWinGIS.AxMap))] public class ProjectionMap : AxMapWinGIS.AxMap
			class ProjectionMap : public AxMapWinGIS::AxMap
			{
				// handle of the layer to display projections
			private:
				int m_handleCS = -1;

				// shapefile layer with currently selected bounds
				int m_handleBounds = -1;

				/// <summary>
				/// Delegate for CoordinatesChanged event
				/// </summary>
				using CoordinatesChangedDelegate = std::function<void (double x, double y, const std::wstring &textX, const std::wstring &textY)>;

				/// <summary>
				/// Event fired when map coordinates are changed
				/// </summary>
			public:
				TangibleEvent<CoordinatesChangedDelegate> *CoordinatesChanged = new TangibleEvent<CoordinatesChangedDelegate>();

				/// <summary>
				/// Passes CoordinatesChanged event to all listeners
				/// </summary>
				void FireCoordinateChanged(double x, double y, const std::wstring &textX, const std::wstring &textY);

				/// <summary>
				/// Creates a new instance of projection map class
				/// </summary>
				ProjectionMap();

				/// <summary>
				/// Fires coordinate changed event
				/// </summary>
			private:
				void ProjectionMap_MouseMoveEvent(std::any sender, _DMapEvents_MouseMoveEvent *e);

				/// <summary>
				/// Loads map state based on relative path, build from executable name.
				/// It's assumed: \EPSG Reference\world.state.
				/// </summary>
				/// <param name="exeName">The filename of executable to build the path to state, MapWindow.exe is expected</param>
				/// <returns></returns>
			public:
				bool LoadStateFromExeName(const std::wstring &exeName);

				/// <summary>
				/// Loads world project
				/// </summary>
				/// <param name="filename">The filename to load map state from</param>
				/// <returns>True on success and false otherwise</returns>
				bool LoadStateFromFile(const std::wstring &filename);

				/// <summary>
				/// Draws selected bounds on map
				/// </summary>
				/// <param name="ext">Bounding box to search CS</param>
				void DrawSelectedBounds(MapWinGIS::Extents *ext);

				/// <summary>
				/// Zooms map to the bounds of coordinate system
				/// </summary>
				/// <param name="cs"></param>
				void ZoomToCoordinateSystem(Territory *cs);

				/// <summary>
				/// Zooms map to the bounds of coordinate system
				/// </summary>
				void ZoomToCoordinateSystem();

				/// <summary>
				/// Draws coordinate system at map
				/// </summary>
				/// <param name="cs">The territory (coordinate system or country) to draw</param>
				void DrawCoordinateSystem(Territory *cs);

				/// <summary>
				/// Insers part to polygon based on given rectange
				/// </summary>
			private:
				void InsertPart(MapWinGIS::Shape *shp, double xMin, double xMax, double yMin, double yMax);

				/// <summary>
				/// Removes layer with coordinate system
				/// </summary>
			public:
				void ClearCoordinateSystem();

				/// <summary>
				/// Removes layer with bounds
				/// </summary>
				void ClearBounds();
			};
		}
	}
}
