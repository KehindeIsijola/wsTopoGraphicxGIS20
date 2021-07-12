#pragma once

#include "MismatchTester.h"
#include <string>
#include "stringhelper.h"
#include "tangible_filesystem.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Controls { namespace Projections { class frmTesterReport; } } }
namespace MapWindow { namespace Controls { class LayerSource; } }

namespace MapWindow
{
	namespace Controls
	{
		namespace Projections
		{

			/// <summary>
			/// Performs transformation of shaefiles, images and grids from one coordinate system to another
			/// </summary>
			class CoordinateTransformation
			{
		//		#region Reprojection generic
				/// <summary>
				/// Reprojects layer of undefined type
				/// </summary>
				/// <param name="filename">Filename of layer to reproject. A changed name will be returned when new file was created</param>
				/// <param name="projection">New projection</param>
				/// <param name="inPlace">Whether new files should be written</param>
				/// <param name="report">A reference to report form</param>
				/// <returns>True on success and false otherwise</returns>
			public:
				static TestingResult ReprojectLayer(const std::wstring &filename, std::wstring &newFilename, MapWinGIS::GeoProjection *projection, frmTesterReport *callback);

				/// <summary>
				/// Reprojects layer of undefined type
				/// </summary>
				/// <param name="filename">Filename of layer to reproject. A changed name will be returned when new file was created</param>
				/// <param name="projection">New projection</param>
				/// <param name="inPlace">Whether new files should be written</param>
				/// <param name="report">A reference to report form</param>
				/// <returns>True on success and false otherwise</returns>
				static TestingResult ReprojectLayer(LayerSource *layer, LayerSource *&newLayer, MapWinGIS::GeoProjection *projection, frmTesterReport *report);
		//		#endregion

		//		#region Shapefile reprojection
				/// <summary>
				/// Reprojects a shapefile
				/// </summary>
				/// <param name="grid">Shapefile object to reproject</param>
				/// <param name="inPlace">Whether reprojected file should replace the initial one</param>
				/// <returns>True on success and false otherwise</returns>
				static TestingResult Reproject(MapWinGIS::Shapefile *sfSource, MapWinGIS::Shapefile *&sfNew, MapWinGIS::GeoProjection *projection, frmTesterReport *report);
		//		#endregion

		//		#region Grid reprojection
				/// <summary>
				/// Reprojects a grid
				/// </summary>
				/// <param name="grid">Grid object to reproject</param>
				/// <param name="inPlace">Whether reprojected file should replace the initial one</param>
				/// <returns>True on success and false otherwise</returns>
				static TestingResult Reproject(MapWinGIS::Grid *grid, MapWinGIS::Grid *&gridNew, MapWinGIS::GeoProjection *projection, frmTesterReport *report);
		//		#endregion

		//		#region Image reprojection
				/// <summary>
				/// Reprojects image
				/// </summary>
				static TestingResult Reproject(MapWinGIS::Image *image, MapWinGIS::Image *&imageNew, MapWinGIS::GeoProjection *projection, frmTesterReport *report);
		//		#endregion

		//		#region Substitute Filename
				/// <summary>
				/// Gets filename with correct projection suffix included in it
				/// It's used to serach for substitute file, or to create reprojected file
				/// </summary>
				/// <returns></returns>
				static std::wstring FilenameWithProjectionSuffix(const std::wstring &filename, MapWinGIS::GeoProjection *oldProjection, MapWinGIS::GeoProjection *newProjection);

				/// <summary>
				/// Projection name is written as suffix to the filename in case of reprojection.
				/// Let's try to find file with the same name, but correct suffix for projection.
				/// It's assumed here that projection for the layer passed doesn't match the project one.
				/// </summary>
				static bool SeekSubstituteFile(LayerSource *layer, MapWinGIS::GeoProjection *targetProjection, LayerSource *&newLayer);

				/// <summary>
				/// Returns new filename and ensures that such file doesn't exist. 
				/// Adds index if necessary.
				/// </summary>
				static std::wstring GetSafeNewName(const std::wstring &filename);
		//		#endregion
			};
		}
	}
}
