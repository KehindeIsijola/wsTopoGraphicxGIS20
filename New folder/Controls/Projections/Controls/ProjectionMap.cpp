#include "ProjectionMap.h"
#include "../Classes/ProjectionClasses.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace Projections
		{
			using namespace AxMapWinGIS;

			void ProjectionMap::FireCoordinateChanged(double x, double y, const std::wstring &textX, const std::wstring &textY)
			{
				if (CoordinatesChanged != nullptr)
				{
					for (auto listener : CoordinatesChanged->listeners())
					{
						listener(x, y, textX, textY);
					}
				}
			}

			ProjectionMap::ProjectionMap()
			{
				this->MouseMoveEvent += new _DMapEvents_MouseMoveEventHandler(ProjectionMap_MouseMoveEvent);
			}

			void ProjectionMap::ProjectionMap_MouseMoveEvent(std::any sender, _DMapEvents_MouseMoveEvent *e)
			{
				double x = 0.0, y = 0.0;
				this->PixelToProj(static_cast<double>(e->x), static_cast<double>(e->y), x, y);

				std::wstring format = L"#.000";
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
				std::wstring sx = (x < -180.000) ? L"<180.0" : (x > 180.0) ? L">180.0" : x.ToString(format);
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
				std::wstring sy = (y < -90.0) ? L"<90.0" : (y > 90.0) ? L">90.0" : y.ToString(format);
				FireCoordinateChanged(x, y, sx, sy);
			}

			bool ProjectionMap::LoadStateFromExeName(const std::wstring &exeName)
			{
				std::wstring path = FileSystem::getDirectoryName(exeName) + LR"(\Projections\)";
				std::wstring filename = path + LR"(world.state)";
				return this->LoadStateFromFile(filename);
			}

			bool ProjectionMap::LoadStateFromFile(const std::wstring &filename)
			{
				if (FileSystem::fileExists(filename))
				{
					if (!this->LoadMapState(filename, nullptr))
					{
						System::Diagnostics::Debug::Print(L"Failed to load map state: " + filename + L"\r\n" + L"Application is closing...");
						return false;
					}
					else
					{
						this->ZoomToMaxExtents();
						this->ShowRedrawTime = false;
						this->ShowVersionNumber = false;
						return true;
					}
				}
				else
				{
					System::Diagnostics::Debug::Print(L"World state file wasn't found: " + filename + L"\r\n" + L"Application is closing...");
					return false;
				}
			}

			void ProjectionMap::DrawSelectedBounds(MapWinGIS::Extents *ext)
			{
				this->RemoveLayer(m_handleBounds);

				MapWinGIS::Shapefile *sf = new MapWinGIS::Shapefile();
				if (sf->CreateNew(L"", MapWinGIS::ShpfileType::SHP_POLYGON))
				{
					MapWinGIS::Shape *shp = new MapWinGIS::Shape();
					shp->Create(MapWinGIS::ShpfileType::SHP_POLYGON);
					this->InsertPart(shp, ext->xMin, ext->xMax, ext->yMin, ext->yMax);

					int index = 0;
					sf->EditInsertShape(shp, index);

					m_handleBounds = this->AddLayer(sf, true);

					MapWinGIS::ShapeDrawingOptions *options = sf->DefaultDrawingOptions;
					MapWinGIS::Utils *ut = new MapWinGIS::Utils();
					options->FillColor = ut->ColorByName(MapWinGIS::tkMapColor::Orange);
					options->LineColor = ut->ColorByName(MapWinGIS::tkMapColor::Orange);
					options->LineWidth = 3;
					options->LineStipple = MapWinGIS::tkDashStyle::dsDash;
					options->FillTransparency = 100;
				}
				else
				{
					System::Diagnostics::Debug::Print(L"Failed to create in-memory shapefile");
				}
			}

			void ProjectionMap::ZoomToCoordinateSystem(Territory *cs)
			{
				if (cs == nullptr)
				{
					return;
				}

				MapWinGIS::Extents *ext = new MapWinGIS::Extents();

				double dx = cs->Right - cs->Left;
				double dy = cs->Top - cs->Bottom;
				if (dx >= 0)
				{
					ext->SetBounds(cs->Left - dx / 4.0, cs->Bottom - dy / 4.0, 0.0, cs->Right + dx / 4.0, cs->Top + dy / 4.0, 0.0);
				}
				else
				{
					dx = 360.0;
					ext->SetBounds(-180.0 - dx / 4.0, cs->Bottom - dy / 4.0, 0.0, 180.0 + dx / 4.0, cs->Top + dy / 4.0, 0.0);
				}
				this->Extents = ext;
			}

			void ProjectionMap::ZoomToCoordinateSystem()
			{
				MapWinGIS::Shapefile *sf = this->get_Shapefile(m_handleCS);
				if (sf != nullptr)
				{
					MapWinGIS::Extents *sfExt = sf->Extents;
					double dx = sfExt->xMax - sfExt->xMin;
					double dy = sfExt->xMax - sfExt->xMin;
					MapWinGIS::Extents *ext = new MapWinGIS::Extents();
					ext->SetBounds(sfExt->xMin - dx / 4.0, sfExt->yMin - dy / 4.0, 0.0, sfExt->xMax + dx / 4.0, sfExt->yMax + dy / 4.0, 0.0);
					this->Extents = ext;
				}
			}

			void ProjectionMap::DrawCoordinateSystem(Territory *cs)
			{
				this->RemoveLayer(m_handleCS);

				MapWinGIS::Shapefile *sf = new MapWinGIS::Shapefile();
				sf->CreateNew(L"", MapWinGIS::ShpfileType::SHP_POLYGON);
				MapWinGIS::Shape *shp = new MapWinGIS::Shape();
				shp->Create(MapWinGIS::ShpfileType::SHP_POLYGON);

				double xMax = cs->Right;
				double xMin = cs->Left;
				double yMin = cs->Bottom;
				double yMax = cs->Top;

				if (xMax < xMin)
				{
					InsertPart(shp, -180, xMax, yMin, yMax);
					InsertPart(shp, xMin, 180, yMin, yMax);
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
					System::Diagnostics::Debug::Print(shp->NumParts.ToString());
				}
				else
				{
					InsertPart(shp, xMin, xMax, yMin, yMax);
				}

				int shpIndex = sf->NumShapes;
				sf->EditInsertShape(shp, shpIndex);

				m_handleCS = this->AddLayer(sf, true);

				MapWinGIS::Utils *utils = new MapWinGIS::Utils();
				sf->DefaultDrawingOptions->FillColor = utils->ColorByName(MapWinGIS::tkMapColor::LightBlue);
				sf->DefaultDrawingOptions->FillTransparency = 120;
				sf->DefaultDrawingOptions->LineColor = utils->ColorByName(MapWinGIS::tkMapColor::Blue);
				sf->DefaultDrawingOptions->LineStipple = MapWinGIS::tkDashStyle::dsDash;
				sf->DefaultDrawingOptions->LineWidth = 2;

				this->Redraw();
			}

			void ProjectionMap::InsertPart(MapWinGIS::Shape *shp, double xMin, double xMax, double yMin, double yMax)
			{
				int numParts = shp->NumParts;
				shp->InsertPart(shp->numPoints, numParts);

				// to left
				int index = shp->numPoints;
				MapWinGIS::Point *pnt = new MapWinGIS::Point();
				pnt->x = xMin;
				pnt->y = yMax;
				shp->InsertPoint(pnt, index);
				index++;

				pnt = new MapWinGIS::Point();
				pnt->x = xMax;
				pnt->y = yMax;
				shp->InsertPoint(pnt, index);
				index++;

				pnt = new MapWinGIS::Point();
				pnt->x = xMax;
				pnt->y = yMin;
				shp->InsertPoint(pnt, index);
				index++;

				pnt = new MapWinGIS::Point();
				pnt->x = xMin;
				pnt->y = yMin;
				shp->InsertPoint(pnt, index);
				index++;

				pnt = new MapWinGIS::Point();
				pnt->x = xMin;
				pnt->y = yMax;
				shp->InsertPoint(pnt, index);
				index++;

				if (!shp->get_PartIsClockWise(0))
				{
					bool val = shp->ReversePointsOrder(0);
					if (!val)
					{
						System::Diagnostics::Debug::Print(L"CCW");
					}
				}

				if (!shp->get_PartIsClockWise(0))
				{
					System::Diagnostics::Debug::Print(L"CCW");
				}
			}

			void ProjectionMap::ClearCoordinateSystem()
			{
				this->RemoveLayer(m_handleCS);
			}

			void ProjectionMap::ClearBounds()
			{
				this->RemoveLayer(m_handleBounds);
			}
		}
	}
}
