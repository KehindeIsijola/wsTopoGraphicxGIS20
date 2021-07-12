#include "MismatchTester.h"
#include "../../../MapWinInterfaces/Interfaces.h"
#include "../Forms/MapWindow.Controls.Projections.frmTesterReport.h"
#include "../Forms/frmTesterReport.h"
#include "../../General/LayerObject.h"
#include "ProjectionDatabase.h"
#include "ProjectionClasses.h"
#include "CoordinateTransformation.h"
#include "../Forms/MapWindow.Controls.Projections.frmProjectionMismatch.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace Projections
		{
			using namespace MapWindow::Interfaces;

			MismatchTester::MismatchTester(MapWindow::Interfaces::IMapWin *mapWin)
			{
				if (mapWin == nullptr)
				{
					throw NullReferenceException("No reference to MapWindow was passed");
				}

				m_mapWin = mapWin;
			}

			int MismatchTester::getFileCount() const
			{
				if (m_report == nullptr)
				{
					return 0;
				}
				else
				{
					return m_report->getMismatchedCount();
				}
			}

			void MismatchTester::ShowReprojectionProgress(MapWinGIS::GeoProjection *proj)
			{
				m_report->InitProgress(proj);
			}

			void MismatchTester::ShowReport(MapWinGIS::GeoProjection *proj)
			{
				m_report->ShowReport(proj, L"", ReportType::Loading);
			}

			void MismatchTester::HideProgress()
			{
				m_report->Visible = false;
			}

			TestingResult MismatchTester::TestLayer(const std::wstring &filename, std::wstring &newName)
			{
				newName = filename;
				LayerSource *layer = new LayerSource(filename, dynamic_cast<MapWinGIS::ICallback*>(this));
				if (layer->getType() == LayerSourceType::Undefined)
				{
					std::wstring message = layer->GetErrorMessage();
					if (message == L"")
					{
						message = L"Unspecified error";
					}

					MessageBox::Show(L"Invalid datasource: " + StringHelper::toLower(message) + L"\r\n" + filename, m_mapWin->getApplicationInfo()->getApplicationName(), MessageBoxButtons::OK, MessageBoxIcon::Error);
					return TestingResult::Error;
				}
				else
				{
					LayerSource *newLayer = nullptr;
					TestingResult result = this->TestLayer(layer, newLayer);
					if (result == TestingResult::Substituted)
					{
						newName = newLayer->getFilename();
						newLayer->Close();
					}

					layer->Close();
					return result;
				}
			}

			TestingResult MismatchTester::TestLayer(LayerSource *layer, LayerSource *&newLayer)
			{
				if (layer == nullptr)
				{
					throw std::invalid_argument("Empty layer reference was passed");
				}

				newLayer = nullptr;

				MapWinGIS::GeoProjection *projectProj = m_mapWin->getProject()->getGeoProjection();
				MapWinGIS::GeoProjection *layerProj = layer->getProjection();
				bool isSame = projectProj->get_IsSameExt(layerProj, layer->getExtents(), 10);

				// let's check whether we have a dialect of the project projection
				if (!isSame && !projectProj->IsEmpty)
				{
					ProjectionDatabase *db = static_cast<ProjectionDatabase*>(m_mapWin->getProjectionDatabase());
					if (db != nullptr)
					{
						CoordinateSystem *cs = db->GetCoordinateSystem(projectProj, ProjectionSearchType::Enhanced);
						if (cs != nullptr)
						{
							db->ReadDialects(cs);
							for (auto dialect : cs->Dialects)
							{
								MapWinGIS::GeoProjection *projTemp = new MapWinGIS::GeoProjection();
								if (!projTemp->ImportFromAutoDetect(dialect))
								{
									continue;
								}

								if (layerProj->get_IsSame(projTemp))
								{
									isSame = true;
									break;
								}
							}
						}
					}
				}

				// projection can be included in the name of the file as suffix, let's try to search the file with correct suffix
				if (!isSame)
				{
					if (CoordinateTransformation::SeekSubstituteFile(layer, projectProj, newLayer))
					{
						m_report->AddFile(layer->getFilename(), layer->getProjection()->Name, ProjectionOperaion::Substituted, newLayer->getFilename());
						return TestingResult::Substituted;
					}
				}

				if (!layer->getProjection()->IsEmpty)
				{
					if (projectProj->IsEmpty)
					{
						// layer has a projection, project - doesn't; assign to projection, don't prompt user

						// let's try to find well known projection with EPSG code
						ProjectionDatabase *db = dynamic_cast<ProjectionDatabase*>(m_mapWin->getProjectionDatabase());
						if (db != nullptr)
						{
							CoordinateSystem *cs = db->GetCoordinateSystem(layerProj, ProjectionSearchType::UseDialects);
							if (cs != nullptr)
							{
								MapWinGIS::GeoProjection *proj = new MapWinGIS::GeoProjection();
								if (proj->ImportFromEPSG(cs->Code))
								{
									layerProj = proj;
								}
							}
						}

						m_mapWin->getProject()->setGeoProjection(layerProj);
						return TestingResult::Ok;
					}
					else if (isSame)
					{
						// the same projection 
						return TestingResult::Ok;
					}
					else
					{
						// user should be prompted
						if (!m_usePreviousAnswerMismatch && !m_mapWin->getApplicationInfo()->getNeverShowProjectionDialog())
						{
							bool dontShow = false;
							bool useForOthers = false;

							ArrayList *list = new ArrayList();
							list->Add(L"Ignore mismatch");
							list->Add(L"Reproject file");
							list->Add(L"Skip file");

							frmProjectionMismatch *form = new frmProjectionMismatch(static_cast<ProjectionDatabase*>(m_mapWin->getProjectionDatabase()));

							int choice = form->ShowProjectionMismatch(list, static_cast<int>(m_mapWin->getApplicationInfo()->getProjectionMismatchBehavior()), projectProj, layer->getProjection(), useForOthers, dontShow);

							delete form;
							if (choice == -1)
							{
								return TestingResult::CancelOperation;
							}

							m_usePreviousAnswerMismatch = useForOthers;
							m_mapWin->getApplicationInfo()->setProjectionMismatchBehavior(static_cast<ProjectionMismatchBehavior>(choice));
							m_mapWin->getApplicationInfo()->setNeverShowProjectionDialog(dontShow);
						}

						MapWindow::Interfaces::ProjectionMismatchBehavior behavior = m_mapWin->getApplicationInfo()->getProjectionMismatchBehavior();

						switch (behavior)
						{
							case ProjectionMismatchBehavior::Reproject:
							{
								TestingResult result = CoordinateTransformation::ReprojectLayer(layer, newLayer, projectProj, m_report);
								if (result == TestingResult::Ok || result == TestingResult::Substituted)
								{
									ProjectionOperaion oper = result == TestingResult::Ok ? ProjectionOperaion::Reprojected : ProjectionOperaion::Substituted;
									std::wstring newName = newLayer == nullptr ? L"" : newLayer->getFilename();
									m_report->AddFile(layer->getFilename(), layer->getProjection()->Name, oper, newName);
									return newName == layer->getFilename() ? TestingResult::Ok : TestingResult::Substituted;
								}
								else
								{
									m_report->AddFile(layer->getFilename(), layer->getProjection()->Name, ProjectionOperaion::FailedToReproject, L"");
									return TestingResult::Error;
								}

							}
							case ProjectionMismatchBehavior::IgnoreMismatch:
								m_report->AddFile(layer->getFilename(), layer->getProjection()->Name, ProjectionOperaion::MismatchIgnored, L"");
								return TestingResult::Ok;

							case ProjectionMismatchBehavior::SkipFile:
								m_report->AddFile(layer->getFilename(), layer->getProjection()->Name, ProjectionOperaion::Skipped, L"");
								return TestingResult::SkipFile;
						}
					}
				}
				else if (!projectProj->IsEmpty) // layer projection is empty
				{
					bool projectProjectionExists = !projectProj->IsEmpty;

					// user should be prompted
					if (!m_usePreviousAnswerAbsence && !m_mapWin->getApplicationInfo()->getNeverShowProjectionDialog())
					{
						bool dontShow = false;
						bool useForOthers = false;

						ArrayList *list = new ArrayList();

						// when there in projection the first variant should be excluded
						int val = projectProjectionExists ? 0 : 1;

						if (projectProjectionExists)
						{
							list->Add(L"Assign projection from project");
						}
						list->Add(L"Ignore the absence");
						list->Add(L"Skip the file");

						frmProjectionMismatch *form = new frmProjectionMismatch(static_cast<ProjectionDatabase*>(m_mapWin->getProjectionDatabase()));
						int choice = form->ShowProjectionAbsence(list, static_cast<int>(m_mapWin->getApplicationInfo()->getProjectionAbsenceBehavior()) - val, projectProj, useForOthers, dontShow);
						delete form;

						if (choice == -1)
						{
							return TestingResult::CancelOperation;
						}

						choice += val;

						m_usePreviousAnswerAbsence = useForOthers;
						m_mapWin->getApplicationInfo()->setProjectionAbsenceBehavior(static_cast<ProjectionAbsenceBehavior>(choice));
						m_mapWin->getApplicationInfo()->setNeverShowProjectionDialog(dontShow);
					}

					// when there is no projection in project, it can't be assign for layer
					ProjectionAbsenceBehavior behavior = m_mapWin->getApplicationInfo()->getProjectionAbsenceBehavior();
					if (!projectProjectionExists && m_mapWin->getApplicationInfo()->getProjectionAbsenceBehavior() == ProjectionAbsenceBehavior::AssignFromProject)
					{
						behavior = ProjectionAbsenceBehavior::IgnoreAbsence;
					}

					switch (behavior)
					{
						case ProjectionAbsenceBehavior::AssignFromProject:
							m_report->AddFile(layer->getFilename(), layer->getProjection()->Name, ProjectionOperaion::Assigned, L"");
							layer->setProjection(projectProj);
							return TestingResult::Ok;

						case ProjectionAbsenceBehavior::IgnoreAbsence:
							m_report->AddFile(layer->getFilename(), layer->getProjection()->Name, ProjectionOperaion::AbsenceIgnored, L"");
							return TestingResult::Ok;

						case ProjectionAbsenceBehavior::SkipFile:
							m_report->AddFile(layer->getFilename(), layer->getProjection()->Name, ProjectionOperaion::Skipped, L"");
							return TestingResult::SkipFile;
					}
				}
				else
				{
					// layer doesn't have projection, project either, nothing to do further here
				}

				System::Diagnostics::Debug::Print(L"Invalid result in projection tester");
				return TestingResult::Ok;
			}
		}
	}
}
