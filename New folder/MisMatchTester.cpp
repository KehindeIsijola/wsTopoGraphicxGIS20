#include "MisMatchTester.h"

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
					return m_report->MismatchedCount;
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
				if (layer->Type == LayerSourceType::Undefined)
				{
					std::wstring message = layer->GetErrorMessage();
					if (message == L"")
					{
						message = L"Unspecified error";
					}

					MessageBox::Show(L"Invalid datasource: " + StringHelper::toLower(message) + L"\r\n" + filename, m_mapWin->ApplicationInfo.ApplicationName, MessageBoxButtons::OK, MessageBoxIcon::Error);
					return TestingResult::Error;
				}
				else
				{
					LayerSource *newLayer = nullptr;
					TestingResult result = this->TestLayer(layer, newLayer);
					if (result == TestingResult::Substituted)
					{
						newName = newLayer->Filename;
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

				MapWinGIS::GeoProjection *projectProj = m_mapWin->Project.GeoProjection;
				MapWinGIS::GeoProjection *layerProj = layer->Projection;
				bool isSame = projectProj->get_IsSameExt(layerProj, layer->Extents, 10);

				// let's check whether we have a dialect of the project projection
				if (!isSame && !projectProj->IsEmpty)
				{
					ProjectionDatabase *db = static_cast<ProjectionDatabase*>(m_mapWin->ProjectionDatabase);
					if (db != nullptr)
					{
						CoordinateSystem *cs = db->GetCoordinateSystem(projectProj, ProjectionSearchType::Enhanced);
						if (cs != nullptr)
						{
							db->ReadDialects(cs);
							for (std::wstring dialect : cs->Dialects)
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
						m_report->AddFile(layer->Filename, layer->Projection->Name, ProjectionOperaion::Substituted, newLayer->Filename);
						return TestingResult::Substituted;
					}
				}

				if (!layer->Projection->IsEmpty)
				{
					if (projectProj->IsEmpty)
					{
						// layer has a projection, project - doesn't; assign to projection, don't prompt user

						// let's try to find well known projection with EPSG code
						ProjectionDatabase *db = dynamic_cast<ProjectionDatabase*>(m_mapWin->ProjectionDatabase);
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

						m_mapWin->Project->GeoProjection = layerProj;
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
						if (!m_usePreviousAnswerMismatch && !m_mapWin->ApplicationInfo.NeverShowProjectionDialog)
						{
							bool dontShow = false;
							bool useForOthers = false;

							ArrayList *list = new ArrayList();
							list->Add(L"Ignore mismatch");
							list->Add(L"Reproject file");
							list->Add(L"Skip file");

							frmProjectionMismatch *form = new frmProjectionMismatch(static_cast<ProjectionDatabase*>(m_mapWin->ProjectionDatabase));

							int choice = form->ShowProjectionMismatch(list, static_cast<int>(m_mapWin->ApplicationInfo.ProjectionMismatchBehavior), projectProj, layer->Projection, useForOthers, dontShow);

							delete form;
							if (choice == -1)
							{
								return TestingResult::CancelOperation;
							}

							m_usePreviousAnswerMismatch = useForOthers;
							m_mapWin->ApplicationInfo->ProjectionMismatchBehavior = static_cast<ProjectionMismatchBehavior*>(choice);
							m_mapWin->ApplicationInfo->NeverShowProjectionDialog = dontShow;
						}

						MapWindow::Interfaces::ProjectionMismatchBehavior *behavior = m_mapWin->ApplicationInfo.ProjectionMismatchBehavior;

						switch (behavior)
						{
							case ProjectionMismatchBehavior::Reproject:
							{
								TestingResult result = CoordinateTransformation::ReprojectLayer(layer, newLayer, projectProj, m_report);
								if (result == TestingResult::Ok || result == TestingResult::Substituted)
								{
									ProjectionOperaion *oper = result == TestingResult::Ok ? ProjectionOperaion::Reprojected : ProjectionOperaion::Substituted;
									std::wstring newName = newLayer == nullptr ? L"" : newLayer->Filename;
									m_report->AddFile(layer->Filename, layer->Projection->Name, oper, newName);
									return newName == layer->Filename ? TestingResult::Ok : TestingResult::Substituted;
								}
								else
								{
									m_report->AddFile(layer->Filename, layer->Projection->Name, ProjectionOperaion::FailedToReproject, L"");
									return TestingResult::Error;
								}

							}
							case ProjectionMismatchBehavior::IgnoreMismatch:
								m_report->AddFile(layer->Filename, layer->Projection->Name, ProjectionOperaion::MismatchIgnored, L"");
								return TestingResult::Ok;

							case ProjectionMismatchBehavior::SkipFile:
								m_report->AddFile(layer->Filename, layer->Projection->Name, ProjectionOperaion::Skipped, L"");
								return TestingResult::SkipFile;
						}
					}
				}
				else if (!projectProj->IsEmpty) // layer projection is empty
				{
					bool projectProjectionExists = !projectProj->IsEmpty;

					// user should be prompted
					if (!m_usePreviousAnswerAbsence && !m_mapWin->ApplicationInfo.NeverShowProjectionDialog)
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

						frmProjectionMismatch *form = new frmProjectionMismatch(static_cast<ProjectionDatabase*>(m_mapWin->ProjectionDatabase));
						int choice = form->ShowProjectionAbsence(list, static_cast<int>(m_mapWin->ApplicationInfo.ProjectionAbsenceBehavior) - val, projectProj, useForOthers, dontShow);
						delete form;

						if (choice == -1)
						{
							return TestingResult::CancelOperation;
						}

						choice += val;

						m_usePreviousAnswerAbsence = useForOthers;
						m_mapWin->ApplicationInfo->ProjectionAbsenceBehavior = static_cast<ProjectionAbsenceBehavior*>(choice);
						m_mapWin->ApplicationInfo->NeverShowProjectionDialog = dontShow;
					}

					// when there is no projection in project, it can't be assign for layer
					ProjectionAbsenceBehavior *behavior = m_mapWin->ApplicationInfo.ProjectionAbsenceBehavior;
					if (!projectProjectionExists && m_mapWin->ApplicationInfo->ProjectionAbsenceBehavior == ProjectionAbsenceBehavior::AssignFromProject)
					{
						behavior = ProjectionAbsenceBehavior::IgnoreAbsence;
					}

					switch (behavior)
					{
						case ProjectionAbsenceBehavior::AssignFromProject:
							m_report->AddFile(layer->Filename, layer->Projection->Name, ProjectionOperaion::Assigned, L"");
							layer->Projection = projectProj;
							return TestingResult::Ok;

						case ProjectionAbsenceBehavior::IgnoreAbsence:
							m_report->AddFile(layer->Filename, layer->Projection->Name, ProjectionOperaion::AbsenceIgnored, L"");
							return TestingResult::Ok;

						case ProjectionAbsenceBehavior::SkipFile:
							m_report->AddFile(layer->Filename, layer->Projection->Name, ProjectionOperaion::Skipped, L"");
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