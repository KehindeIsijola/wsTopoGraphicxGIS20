#include "LayerObject.h"

namespace MapWindow
{
	namespace Controls
	{

		LayerSource::LayerSource(std::any obj)
		{
			if (dynamic_cast<MapWinGIS::Shapefile*>(obj) != nullptr)
			{
				m_shapefile = dynamic_cast<MapWinGIS::Shapefile*>(obj);
			}
			else if (dynamic_cast<MapWinGIS::Image*>(obj) != nullptr)
			{
				m_image = dynamic_cast<MapWinGIS::Image*>(obj);
			}
			else if (dynamic_cast<MapWinGIS::Grid*>(obj) != nullptr)
			{
				m_grid = dynamic_cast<MapWinGIS::Grid*>(obj);
			}
		}

		LayerSource::LayerSource(MapWinGIS::Shapefile *sf)
		{
			m_shapefile = sf;
		}

		LayerSource::LayerSource(MapWinGIS::Grid *grid)
		{
			m_grid = grid;
		}

		LayerSource::LayerSource(MapWinGIS::Image *image)
		{
			m_image = image;
		}

		LayerSource::LayerSource(const std::wstring &filename) : LayerSource(filename, nullptr)
		{
		}

		LayerSource::LayerSource(const std::wstring &filename, MapWinGIS::ICallback *callback)
		{
			this->Open(filename, callback);
		}

		std::wstring LayerSource::GetErrorMessage()
		{
			std::wstring s = L"";
			switch (m_error)
			{
				case LayerSourceError::DbfIsMissing:
					s = L"Dbf table is missing";
					break;
				case LayerSourceError::DbfRecordCountMismatch:
					s = L"Number of shapes is different from the number of rows in dbf table";
					break;
				case LayerSourceError::OcxBased:
					s = m_ErrorString;
					break;
			}
			m_ErrorString = L"";
			m_error = LayerSourceError::None;
			return s;
		}

		MapWinGIS::ICallback *LayerSource::getCallback() const
		{
			switch (this->getType())
			{
				case LayerSourceType::Shapefile:
					return m_shapefile->GlobalCallback;
				case LayerSourceType::Image:
					return m_image->GlobalCallback;
				case LayerSourceType::Grid:
					return m_grid->GlobalCallback;
				default:
					return nullptr;
			}
		}

		void LayerSource::setCallback(MapWinGIS::ICallback *value)
		{
			switch (this->getType())
			{
				case LayerSourceType::Shapefile:
					m_shapefile->GlobalCallback = value;
					break;
				case LayerSourceType::Image:
					m_image->GlobalCallback = value;
					break;
				case LayerSourceType::Grid:
					m_grid->GlobalCallback = value;
					break;
				default:
					// do nothing
					break;
			}
		}

		std::wstring LayerSource::getFilename() const
		{
			switch (this->getType())
			{
				case LayerSourceType::Shapefile:
					return m_shapefile->Filename;
				case LayerSourceType::Image:
					return m_image->Filename;
				case LayerSourceType::Grid:
					return m_grid->Filename;
				default:
					return L"";
			}
		}

		std::any LayerSource::getGetObject() const
		{
			switch (this->getType())
			{
				case LayerSourceType::Shapefile:
					return static_cast<std::any>(m_shapefile);
				case LayerSourceType::Image:
					return static_cast<std::any>(m_image);
				case LayerSourceType::Grid:
					return static_cast<std::any>(m_grid);
				default:
					return L"";
			}
		}

		LayerSourceType LayerSource::getType() const
		{
			if (m_shapefile != nullptr)
			{
				return LayerSourceType::Shapefile;
			}
			else if (m_image != nullptr)
			{
				return LayerSourceType::Image;
			}
			else if (m_grid != nullptr)
			{
				return LayerSourceType::Grid;
			}
			else
			{
				return LayerSourceType::Undefined;
			}
		}

		MapWinGIS::GeoProjection *LayerSource::getProjection() const
		{
			switch (this->getType())
			{
				case LayerSourceType::Shapefile:
					return m_shapefile->GeoProjection;
				case LayerSourceType::Grid:
					return m_grid->Header->GeoProjection;
				case LayerSourceType::Image:
				{
					MapWinGIS::GeoProjection *proj = new MapWinGIS::GeoProjection();
					proj->ImportFromAutoDetect(m_image->GetProjection());
					return proj;
				}
				default:
					return nullptr;
			}
		}

		void LayerSource::setProjection(MapWinGIS::GeoProjection *value)
		{
			switch (this->getType())
			{
				case LayerSourceType::Shapefile:
					m_shapefile->GeoProjection = value;
					break;
				case LayerSourceType::Grid:
				{
					std::wstring s = value != nullptr && !value->IsEmpty ? value->ExportToProj4() : L"";
					m_grid->AssignNewProjection(s);
					break;
				}
				case LayerSourceType::Image:
					// TODO: implement
				default:
					break;
			}
		}

		MapWinGIS::Extents *LayerSource::getExtents() const
		{
			switch (this->getType())
			{
				case LayerSourceType::Shapefile:
					return m_shapefile->Extents;
				case LayerSourceType::Image:
					return m_image->Extents;
				case LayerSourceType::Grid:
				{
					// temporary, for not returing empty object
					MapWinGIS::Extents *ext = new MapWinGIS::Extents();
					ext->SetBounds(0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
					return ext;
				}
				default:
					return nullptr;
			}
		}

		MapWinGIS::Shapefile *LayerSource::getShapefile() const
		{
			return m_shapefile;
		}

		MapWinGIS::Image *LayerSource::getImage() const
		{
			return m_image;
		}

		MapWinGIS::Grid *LayerSource::getGrid() const
		{
			return m_grid;
		}

		void LayerSource::Close()
		{
			m_error = LayerSourceError::None;
			switch (this->getType())
			{
				case LayerSourceType::Shapefile:
					m_shapefile->Close();
					m_shapefile = nullptr;
					break;
				case LayerSourceType::Image:
					m_image->Close();
					m_image = nullptr;
					break;
				case LayerSourceType::Grid:
					m_grid->Close();
					m_grid = nullptr;
					break;
				default:
					break;
			}
		}

		bool LayerSource::Open(const std::wstring &filename, MapWinGIS::ICallback *callback)
		{
			this->Close();

			if (StringHelper::toLower(filename)->EndsWith(L".shp"))
			{
				MapWinGIS::Shapefile *sf = new MapWinGIS::Shapefile();
				if (sf->Open(filename, callback))
				{
					// check that dbf exists
					bool error = false;
					if (!FileSystem::fileExists(Path::ChangeExtension(sf->Filename, L".dbf")))
					{
						m_error = LayerSourceError::DbfIsMissing;
						error = true;
					}

					// Check that the number of DBF records matches the number of shapes.
					MapWinGIS::Table *table = new MapWinGIS::Table();
					table->Open(Path::ChangeExtension(sf->Filename, L".dbf"), nullptr);
					if (sf->NumShapes != table->NumRows)
					{
						m_error = LayerSourceError::DbfRecordCountMismatch;
						error = true;
					}

					table->Close();

					if (error)
					{
						sf->Close();
					}
					else
					{
						m_shapefile = sf;
					}
					return !error;
				}
				else
				{
					m_error = LayerSourceError::OcxBased;
					m_ErrorString = sf->get_ErrorMsg(sf->LastErrorCode);
				}
			}
			else
			{
				bool asGrid = true;
				if (StringHelper::toLower(filename)->EndsWith(L".tif"))
				{
					asGrid = false;
				}

				// TODO: probably more intelligent choice between grid/image should be made using application settings
				if (asGrid)
				{
					MapWinGIS::Grid *grid = new MapWinGIS::Grid();
					if (grid->Open(filename, MapWinGIS::GridDataType::UnknownDataType, false, MapWinGIS::GridFileType::UseExtension, callback))
					{
						m_grid = grid;
						return true;
					}
				}

				// try image
				MapWinGIS::Image *image = new MapWinGIS::Image();
				if (image->Open(filename, MapWinGIS::ImageType::USE_FILE_EXTENSION, false, callback))
				{
					m_image = image;
					return true;
				}
				else
				{
					m_error = LayerSourceError::OcxBased;
					m_ErrorString = image->get_ErrorMsg(image->LastErrorCode);
				}
			}
			return false;
		}
	}
}
