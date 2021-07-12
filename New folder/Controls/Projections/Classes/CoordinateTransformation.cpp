#include "CoordinateTransformation.h"
#include "../Forms/MapWindow.Controls.Projections.frmTesterReport.h"
#include "../../General/LayerObject.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace Projections
		{

			TestingResult CoordinateTransformation::ReprojectLayer(const std::wstring &filename, std::wstring &newFilename, MapWinGIS::GeoProjection *projection, frmTesterReport *callback)
			{
				newFilename = L"";
				LayerSource *source = new LayerSource(filename, callback);

				if (source->getType() != LayerSourceType::Undefined)
				{
					LayerSource *sourceNew = nullptr;
					TestingResult result = CoordinateTransformation::ReprojectLayer(source, sourceNew, projection, callback);
					if (sourceNew != nullptr)
					{
						newFilename = sourceNew->getFilename();
					}

					return result;
				}
				else
				{
					return TestingResult::Error;
				}
			}

			TestingResult CoordinateTransformation::ReprojectLayer(LayerSource *layer, LayerSource *&newLayer, MapWinGIS::GeoProjection *projection, frmTesterReport *report)
			{
				newLayer = nullptr;
				TestingResult result = TestingResult::Error;
				switch (layer->getType())
				{
					case LayerSourceType::Shapefile:
					{
						MapWinGIS::Shapefile *sfNew = nullptr;
						result = CoordinateTransformation::Reproject(layer->getShapefile(), sfNew, projection, report);
						if (sfNew != nullptr)
						{
							newLayer = new LayerSource(sfNew);
						}
						break;

					}
					case LayerSourceType::Grid:
					{
						MapWinGIS::Grid *gridNew = nullptr;
						result = CoordinateTransformation::Reproject(layer->getGrid(), gridNew, projection, report);
						if (gridNew != nullptr)
						{
							newLayer = new LayerSource(gridNew);
						}
						break;

					}
					case LayerSourceType::Image:
					{
						MapWinGIS::Image *imageNew = nullptr;
						result = CoordinateTransformation::Reproject(layer->getImage(), imageNew, projection, report);
						if (imageNew != nullptr)
						{
							newLayer = new LayerSource(imageNew);
						}
						break;

					}
					default:
						System::Diagnostics::Debug::Print(L"Coordinate transformation: unsupported interface");
						break;

				}
				return result;
			}

			TestingResult CoordinateTransformation::Reproject(MapWinGIS::Shapefile *sfSource, MapWinGIS::Shapefile *&sfNew, MapWinGIS::GeoProjection *projection, frmTesterReport *report)
			{
				sfNew = nullptr;

				std::wstring origFilename = sfSource->Filename;
				MapWinGIS::Shapefile *sf = new MapWinGIS::Shapefile();
				int count = 0;

				LayerSource *obj = new LayerSource(sfSource);
				LayerSource *objNew = nullptr;

				if (CoordinateTransformation::SeekSubstituteFile(obj, projection, objNew))
				{
					sfNew = objNew->getShapefile();
					return TestingResult::Substituted;
				}

				std::wstring newFilename = CoordinateTransformation::FilenameWithProjectionSuffix(origFilename, sfSource->GeoProjection, projection);
				newFilename = CoordinateTransformation::GetSafeNewName(newFilename);

				// settings callback
				MapWinGIS::ICallback *callback = sfSource->GlobalCallback;
				if (report != nullptr)
				{
					sfSource->GlobalCallback = report;

					if (!report->Visible)
					{
						report->InitProgress(projection);
					}

					report->ShowFilename(sfSource->Filename);
				}

				// doing the job
				sf = sfSource->Reproject(projection, count);

				// restoring callback
				if (report != nullptr)
				{
					sfSource->GlobalCallback = callback;
					report->ClearFilename();
				}

				if (sf != nullptr && count == sfSource->NumShapes)
				{
					sf->GlobalCallback = sfSource->GlobalCallback;
					bool result = sf->SaveAs(newFilename, nullptr); // it doesn't close the editing mode
					if (!result)
					{
						System::Diagnostics::Debug::Print(L"Error while saving reprojected shapefile: " + sf->get_ErrorMsg(sf->LastErrorCode));
					}
					sfNew = sf;
					return TestingResult::Ok;
				}

				//sf.Close();
				return TestingResult::Error;
			}

			TestingResult CoordinateTransformation::Reproject(MapWinGIS::Grid *grid, MapWinGIS::Grid *&gridNew, MapWinGIS::GeoProjection *projection, frmTesterReport *report)
			{
				std::wstring sourcePrj = grid->Header->GeoProjection.ExportToProj4();
				std::wstring targetPrj = projection->ExportToProj4();
				std::wstring origFilename = grid->Filename;
				MapWinGIS::ICallback *callback = grid->GlobalCallback;
				gridNew = nullptr;

				LayerSource *obj = new LayerSource(grid);
				LayerSource *objNew = nullptr;

				if (CoordinateTransformation::SeekSubstituteFile(obj, projection, objNew))
				{
					gridNew = objNew->getGrid();
					return TestingResult::Substituted;
				}

				std::wstring newFilename = CoordinateTransformation::FilenameWithProjectionSuffix(origFilename, grid->Header->GeoProjection, projection);
				newFilename = CoordinateTransformation::GetSafeNewName(newFilename);

				// setting callback
				if (report != nullptr)
				{
					if (!report->Visible)
					{
						report->InitProgress(projection);
					}

					report->ShowFilename(grid->Filename);
				}

				bool result = MapWinGeoProc::SpatialReference::ProjectGrid(sourcePrj, targetPrj, origFilename, newFilename, true, report);

				if (report != nullptr)
				{
					report->ClearFilename();
				}

				if (!result)
				{
					return TestingResult::Error;
				}

				// TODO: no need to open it if only a name is supposed to be returned
				gridNew = new MapWinGIS::Grid();
				gridNew->Open(newFilename, MapWinGIS::GridDataType::UnknownDataType, false, MapWinGIS::GridFileType::UseExtension, callback);
				gridNew->AssignNewProjection(projection->ExportToProj4());

				return TestingResult::Ok;
			}

			TestingResult CoordinateTransformation::Reproject(MapWinGIS::Image *image, MapWinGIS::Image *&imageNew, MapWinGIS::GeoProjection *projection, frmTesterReport *report)
			{
				MapWinGIS::GeoProjection *projImage = new MapWinGIS::GeoProjection();
				projImage->ImportFromProj4(image->GetProjection());

				std::wstring sourcePrj = image->GetProjection();
				std::wstring targetPrj = projection->ExportToProj4();
				std::wstring origFilename = image->Filename;
				MapWinGIS::ICallback *callback = image->GlobalCallback;
				imageNew = nullptr;

				LayerSource *obj = new LayerSource(image);
				LayerSource *objNew = nullptr;

				if (CoordinateTransformation::SeekSubstituteFile(obj, projection, objNew))
				{
					imageNew = objNew->getImage();
					return TestingResult::Substituted;
				}

				std::wstring newFilename = CoordinateTransformation::FilenameWithProjectionSuffix(origFilename, projImage, projection);
				newFilename = CoordinateTransformation::GetSafeNewName(newFilename);

				// setting callback
				if (report != nullptr)
				{
					if (!report->Visible)
					{
						report->InitProgress(projection);
					}

					report->ShowFilename(image->Filename);
				}

				MapWinGeoProc::SpatialReference::ProjectImage(sourcePrj, targetPrj, origFilename, newFilename, report);

				if (report != nullptr)
				{
					report->ClearFilename();
				}

				imageNew = new MapWinGIS::Image();
				if (imageNew->Open(newFilename, MapWinGIS::ImageType::USE_FILE_EXTENSION, false, callback))
				{
					return TestingResult::Ok;
				}
				else
				{
					imageNew = nullptr;
					return TestingResult::Error;
				}
			}

			std::wstring CoordinateTransformation::FilenameWithProjectionSuffix(const std::wstring &filename, MapWinGIS::GeoProjection *oldProjection, MapWinGIS::GeoProjection *newProjection)
			{
				// projection name will be included in file name
				std::wstring oldProjName = oldProjection->Name;
				oldProjName = StringHelper::replace(oldProjName, LR"(/)", L"-");

				std::wstring testName = L"";
				std::wstring extention = System::IO::Path::GetExtension(filename);
				if (filename.EndsWith(L"." + oldProjName + extention, StringComparison::OrdinalIgnoreCase))
				{
					// in case current projection included in file name already, it shoud be be removed
					testName = filename.substr(0, filename.length() - oldProjName.length() - extention.length() - 1);
				}
				else
				{
					// otherwise take the whole name
					testName = FileSystem::getDirectoryName(filename) + LR"(\)" + Path::GetFileNameWithoutExtension(filename);
				}

				std::wstring newProjName = newProjection->Name->Replace(LR"(/)", LR"(-)");
				return testName = testName + L"." + newProjName + extention;
			}

			bool CoordinateTransformation::SeekSubstituteFile(LayerSource *layer, MapWinGIS::GeoProjection *targetProjection, LayerSource *&newLayer)
			{
				newLayer = nullptr;
				std::wstring testName = CoordinateTransformation::FilenameWithProjectionSuffix(layer->getFilename(), layer->getProjection(), targetProjection);

				if (FileSystem::fileExists(testName))
				{
					LayerSource *layerTest = new LayerSource(testName);
					if (layerTest->getType() != layer->getType())
					{
						return false;
					}

					FileInfo *f1 = new FileInfo(layer->getFilename());
					FileInfo *f2 = new FileInfo(testName);

					// the size of .shp files must be exactly the same
					bool equalSize = !(layerTest->getType() == LayerSourceType::Shapefile && f1->Length != f2->Length);

					if (layerTest->getProjection()->get_IsSameExt(targetProjection, layerTest->getExtents(), 10) && equalSize)
					{
						newLayer = layerTest;
						return true;
					}
				}
				return false;
			}

			std::wstring CoordinateTransformation::GetSafeNewName(const std::wstring &filename)
			{
				int index = 0;
				std::wstring testName = filename;
				while (FileSystem::fileExists(testName))
				{
					testName = Path::GetFileNameWithoutExtension(filename) + L"_" + std::to_wstring(index) + Path::GetExtension(filename);
					index++;
				}
				return testName;
			}
		}
	}
}
