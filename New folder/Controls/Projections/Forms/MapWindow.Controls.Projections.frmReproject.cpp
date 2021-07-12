#include "MapWindow.Controls.Projections.frmReproject.h"
#include "../../../MapWinInterfaces/Interfaces.h"
#include "../Classes/ProjectionDatabase.h"
#include "../Classes/ProjectionClasses.h"
#include "MapWindow.Controls.Projections.frmTesterReport.h"
#include "../../General/LayerObject.h"
#include "frmTesterReport.h"
#include "../Classes/CoordinateTransformation.h"
#include "../Classes/MismatchTester.h"
#include "../Controls/ProjectionTreeView.h"
#include "../../General/MapWindow.Controls.General.LayersControl.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace Projections
		{

			frmReproject::frmReproject(MapWindow::Interfaces::IMapWin *mapWin)
			{
				InitializeComponent();

				if (mapWin == nullptr)
				{
					throw ArgumentException("No reference to MapWindow was passed");
				}

				ProjectionDatabase *database = dynamic_cast<ProjectionDatabase*>(mapWin->getProjectionDatabase());
				if (database == nullptr)
				{
					throw InvalidCastException("Invalid instance of projection database was passed");
				}

				m_mapWin = mapWin;
				LayersControl1->Initialize(mapWin);

				if (ProjectionTreeView1->Initialize(database, mapWin))
				{
					this->ProjectionTreeView1->RefreshList();
				}

				this->LayersControl1->setControlType(LayersControl::CustomType::Projection);
			}

			void frmReproject::btnOk_Click(std::any sender, EventArgs *e)
			{
				CoordinateSystem *cs = this->ProjectionTreeView1->getSelectedCoordinateSystem();
				if (cs == nullptr)
				{
					MessageBox::Show(L"No projection is selected", m_mapWin->getApplicationInfo()->getApplicationName(), MessageBoxButtons::OK, MessageBoxIcon::Information);
					return;
				}

				IEnumerable<std::wstring> *filenames = LayersControl1->getFilenames();
				if (filenames->Count() == 0)
				{
					MessageBox::Show(L"No files are selected", m_mapWin->getApplicationInfo()->getApplicationName(), MessageBoxButtons::OK, MessageBoxIcon::Information);
					return;
				}

				MapWinGIS::GeoProjection *proj = new MapWinGIS::GeoProjection();
				if (!proj->ImportFromEPSG(cs->Code))
				{
					MessageBox::Show(L"Failed to initialize the selected projection", m_mapWin->getApplicationInfo()->getApplicationName(), MessageBoxButtons::OK, MessageBoxIcon::Error);
					return;
				}

				this->DoReprojection(filenames, proj, false);
			}

			void frmReproject::DoReprojection(IEnumerable<std::wstring> *filenames, MapWinGIS::GeoProjection *projection, bool inPlace)
			{
				frmTesterReport *report = new frmTesterReport();
				report->InitProgress(projection);
				List<std::wstring> *files = new List<std::wstring>();

				int count = 0; // number of successfully reprojected shapefiles
				for (auto filename : filenames)
				{
					LayerSource *layer = new LayerSource(filename);
					LayerSource *layerNew = nullptr;

					if (projection->get_IsSame(layer->getProjection()))
					{
						report->AddFile(layer->getFilename(), projection->Name, ProjectionOperaion::SameProjection, L"");
						files->Add(layer->getFilename());
					}
					else
					{
						TestingResult result = CoordinateTransformation::ReprojectLayer(layer, layerNew, projection, report);
						if (result == TestingResult::Ok || result == TestingResult::Substituted)
						{
							ProjectionOperaion oper = result == TestingResult::Ok ? ProjectionOperaion::Reprojected : ProjectionOperaion::Substituted;
							std::wstring newName = layerNew == nullptr ? L"" : layerNew->getFilename();
							report->AddFile(layer->getFilename(), layer->getProjection()->Name, oper, newName);
							files->Add(newName == L"" ? layer->getFilename() : newName);
							count++;
						}
						else
						{
							ProjectionOperaion operation = result == TestingResult::Error ? ProjectionOperaion::FailedToReproject : ProjectionOperaion::Skipped;
							report->AddFile(layer->getFilename(), layer->getProjection()->Name, ProjectionOperaion::Skipped, L"");
						}
					}

					layer->Close();
					if (layerNew != nullptr)
					{
						layerNew->Close();
					}
				}
				report->ShowReport(projection, L"Reprojection results:", ReportType::Loading);

				IEnumerable<std::wstring> *names = m_mapWin->getLayers()->Select([&] (std::any l)
				{
					l::FileName;
				});
				names = files->Except(names);

				if (count > 0)
				{
					if (projection->get_IsSame(m_mapWin->getProject()->getGeoProjection()))
					{
						if (names->Count() > 0)
						{
							if (MessageBox::Show(L"Do you want to add layers to the project?", m_mapWin->getApplicationInfo()->getApplicationName(), MessageBoxButtons::YesNo, MessageBoxIcon::Question) == System::Windows::Forms::DialogResult::Yes)
							{
								m_mapWin->getLayers()->StartAddingSession();

								for (auto filename : names)
								{
									m_mapWin->getLayers()->push_back(filename);
								}
								m_mapWin->getLayers()->StopAddingSession();
							}
						}
						else
						{
							MessageBox::Show(L"No files to add to the map.", m_mapWin->getApplicationInfo()->getApplicationName(), MessageBoxButtons::OK, MessageBoxIcon::Information);
						}
					}
					else
					{
						MessageBox::Show(L"Chosen projection is different from the project one. The layers can't be added to map.", m_mapWin->getApplicationInfo()->getApplicationName(), MessageBoxButtons::OK, MessageBoxIcon::Information);
					}
				}
				else
				{
					MessageBox::Show(L"No files to add to the map.", m_mapWin->getApplicationInfo()->getApplicationName(), MessageBoxButtons::OK, MessageBoxIcon::Information);
				}
			}

			void frmReproject::ProjectionTreeView1_AfterSelect(std::any sender, TreeViewEventArgs *e)
			{
				CoordinateSystem *cs = ProjectionTreeView1->getSelectedCoordinateSystem();
				lblProjection->Text = cs == nullptr ? L"" : L"Projection: " + cs->Name;
			}

			void frmReproject::Dispose(bool disposing)
			{
				if (disposing && (components != nullptr))
				{
					delete components;
				}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//				base.Dispose(disposing);
			}

			void frmReproject::InitializeComponent()
			{
				this->components = new System::ComponentModel::Container();
				this->btnOk = new System::Windows::Forms::Button();
				this->btnClose = new System::Windows::Forms::Button();
				this->SplitContainer1 = new System::Windows::Forms::SplitContainer();
				this->ProjectionTreeView1 = new MapWindow::Controls::Projections::ProjectionTreeView();
				this->LayersControl1 = new MapWindow::Controls::General::LayersControl();
				this->lblProjection = new System::Windows::Forms::Label();
				this->SplitContainer1->Panel1->SuspendLayout();
				this->SplitContainer1->Panel2->SuspendLayout();
				this->SplitContainer1->SuspendLayout();
				this->SuspendLayout();
				// 
				// btnOk
				// 
				this->btnOk->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
				this->btnOk->Location = System::Drawing::Point(409, 366);
				this->btnOk->Name = L"btnOk";
				this->btnOk->Size = System::Drawing::Size(104, 26);
				this->btnOk->TabIndex = 16;
				this->btnOk->Text = L"Reproject";
				this->btnOk->UseVisualStyleBackColor = true;
				this->btnOk->Click += new System::EventHandler(this->btnOk_Click);
				// 
				// btnClose
				// 
				this->btnClose->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
				this->btnClose->DialogResult = System::Windows::Forms::DialogResult::Cancel;
				this->btnClose->Location = System::Drawing::Point(519, 366);
				this->btnClose->Name = L"btnClose";
				this->btnClose->Size = System::Drawing::Size(104, 26);
				this->btnClose->TabIndex = 15;
				this->btnClose->Text = L"Close";
				this->btnClose->UseVisualStyleBackColor = true;
				// 
				// SplitContainer1
				// 
				this->SplitContainer1->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom) | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
				this->SplitContainer1->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
				this->SplitContainer1->Location = System::Drawing::Point(3, 3);
				this->SplitContainer1->Name = L"SplitContainer1";
				// 
				// SplitContainer1.Panel1
				// 
				this->SplitContainer1->Panel1->Controls->Add(this->ProjectionTreeView1);
				// 
				// SplitContainer1.Panel2
				// 
				this->SplitContainer1->Panel2->Controls->Add(this->LayersControl1);
				this->SplitContainer1->Size = System::Drawing::Size(619, 356);
				this->SplitContainer1->SplitterDistance = 304;
				this->SplitContainer1->TabIndex = 14;
				// 
				// ProjectionTreeView1
				// 
				this->ProjectionTreeView1->setBorderStyle(System::Windows::Forms::BorderStyle::None);
				this->ProjectionTreeView1->setDock(System::Windows::Forms::DockStyle::Fill);
				this->ProjectionTreeView1->setFullRowSelect(true);
				this->ProjectionTreeView1->setHideSelection(false);
				this->ProjectionTreeView1->setImageIndex(0);
				this->ProjectionTreeView1->setLocation(System::Drawing::Point(0, 0));
				this->ProjectionTreeView1->setName(L"ProjectionTreeView1");
				this->ProjectionTreeView1->setSelectedImageIndex(0);
				this->ProjectionTreeView1->setSize(System::Drawing::Size(302, 354));
				this->ProjectionTreeView1->setTabIndex(11);
				this->ProjectionTreeView1->AfterSelect += new System::Windows::Forms::TreeViewEventHandler(this->ProjectionTreeView1_AfterSelect);
				// 
				// LayersControl1
				// 
				this->LayersControl1->setControlType(MapWindow::Controls::General::LayersControl::CustomType::Default);
				this->LayersControl1->Dock = System::Windows::Forms::DockStyle::Fill;
				this->LayersControl1->Location = System::Drawing::Point(0, 0);
				this->LayersControl1->MinimumSize = System::Drawing::Size(233, 262);
				this->LayersControl1->setMultiselect(false);
				this->LayersControl1->Name = L"LayersControl1";
				this->LayersControl1->Size = System::Drawing::Size(309, 354);
				this->LayersControl1->TabIndex = 0;
				// 
				// lblProjection
				// 
				this->lblProjection->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
				this->lblProjection->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(204)));
				this->lblProjection->Location = System::Drawing::Point(12, 373);
				this->lblProjection->Name = L"lblProjection";
				this->lblProjection->Size = System::Drawing::Size(391, 16);
				this->lblProjection->TabIndex = 17;
				// 
				// frmReproject
				// 
				this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
				this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
				this->CancelButton = this->btnClose;
				this->ClientSize = System::Drawing::Size(626, 398);
				this->Controls->Add(this->lblProjection);
				this->Controls->Add(this->btnOk);
				this->Controls->Add(this->btnClose);
				this->Controls->Add(this->SplitContainer1);
				this->MinimizeBox = false;
				this->Name = L"frmReproject";
				this->ShowInTaskbar = false;
				this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
				this->Text = L"Reproject layers";
				this->SplitContainer1->Panel1->ResumeLayout(false);
				this->SplitContainer1->Panel2->ResumeLayout(false);
				this->SplitContainer1->ResumeLayout(false);
				this->ResumeLayout(false);

			}
		}
	}
}
