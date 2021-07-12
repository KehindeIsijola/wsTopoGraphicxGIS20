#pragma once

#include <string>
#include <any>
#include "stringhelper.h"
#include "tangible_filesystem.h"

namespace MapWindow
{
	namespace Controls
	{

		enum class LayerSourceType
		{
			Shapefile = 0,
			Image = 1,
			Grid = 2,
			Undefined = 3,
		};

		enum class LayerSourceError
		{
			None = 0,
			DbfIsMissing = 1,
			DbfRecordCountMismatch = 2,
			OcxBased = 3,
		};

		/// <summary>
		/// A simple wrapper exposing common functionality for each type of MapWinGIS layers:
		/// shapefile, image, grid
		/// </summary>
		class LayerSource
		{
	//		#region Declarations
		private:
			MapWinGIS::Shapefile *m_shapefile = nullptr;
			MapWinGIS::Image *m_image = nullptr;
			MapWinGIS::Grid *m_grid = nullptr;
			LayerSourceError m_error = LayerSourceError::None;
			std::wstring m_ErrorString = L"";
	//		#endregion

	//		#region Initilization
			/// <summary>
			/// Creates a new instance of LayerSource class
			/// </summary>
		public:
			virtual ~LayerSource()
			{
				delete m_shapefile;
				delete m_image;
				delete m_grid;
			}

			LayerSource(std::any obj);

			/// <summary>
			/// Creates a new instance of LayerSource class
			/// </summary>
			LayerSource(MapWinGIS::Shapefile *sf);

			/// <summary>
			/// Creates a new instance of LayerSource class
			/// </summary>
			LayerSource(MapWinGIS::Grid *grid);

			/// <summary>
			/// Creates a new instance of LayerSource class
			/// </summary>
			LayerSource(MapWinGIS::Image *image);

			 /// <summary>
			/// Initializes object from the filename
			/// </summary>
			LayerSource(const std::wstring &filename);

			/// <summary>
			/// Initializes object from the filename
			/// </summary>
			LayerSource(const std::wstring &filename, MapWinGIS::ICallback *callback);

	//		#endregion

	//		#region Properties

			/// <summary>
			/// Returns string description of the last error code
			/// </summary>
			std::wstring GetErrorMessage();


			/// <summary>
			/// Gets or sets associated callback object
			/// </summary>
			MapWinGIS::ICallback *getCallback() const;
			void setCallback(MapWinGIS::ICallback *value);

			/// <summary>
			/// Returns filename of the underlying datasource
			/// </summary>
			std::wstring getFilename() const;

			/// <summary>
			/// Returns underlying MapWinGIS interface as pointer of undefined type
			/// </summary>
			std::any getGetObject() const;

			/// <summary>
			/// Returns type of the layer
			/// </summary>
			LayerSourceType getType() const;

			/// <summary>
			/// Returns geoprojection of the layer
			/// </summary>
			MapWinGIS::GeoProjection *getProjection() const;

			void setProjection(MapWinGIS::GeoProjection *value);

			/// <summary>
			/// Returns filename of the underlying datasource
			/// </summary>
			MapWinGIS::Extents *getExtents() const;

			/// <summary>
			/// Gets shapefile
			/// </summary>
			MapWinGIS::Shapefile *getShapefile() const;

			/// <summary>
			/// Gets image
			/// </summary>
			MapWinGIS::Image *getImage() const;

			/// <summary>
			/// Gets image
			/// </summary>
			MapWinGIS::Grid *getGrid() const;

	//		#endregion

	//		#region Methods()
			/// <summary>
			/// Closes the layer. Sets layer type to undefined
			/// </summary>
			void Close();

			/// <summary>
			/// Opens the layer from the specified data source
			/// </summary>
			/// <param name="filename"></param>
			/// <param name="callback"></param>
			/// <returns></returns>
			bool Open(const std::wstring &filename, MapWinGIS::ICallback *callback);
	//		#endregion
		};
	}
}
