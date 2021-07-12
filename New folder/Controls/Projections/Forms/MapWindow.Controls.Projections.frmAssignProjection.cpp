#include "MapWindow.Controls.Projections.frmAssignProjection.h"
#include "../../../MapWinInterfaces/Interfaces.h"
#include "../Classes/ProjectionDatabase.h"
#include "../Classes/ProjectionClasses.h"
#include "MapWindow.Controls.Projections.frmTesterReport.h"
#include "../../General/LayerObject.h"
#include "frmTesterReport.h"
#include "MapWindow.Controls.Projections.frmProjectionResults.h"
#include "../Controls/ProjectionTreeView.h"
#include "../../General/MapWindow.Controls.General.LayersControl.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace Projections
		{

			frmAssignProjection::frmAssignProjection(MapWindow::Interfaces::IMapWin *mapWin)
			{
				InitializeComponent();

				if (mapWin == nullptr)
				{
					throw NullReferenceException("No reference to MapWindow was passed");
				}

				ProjectionDatabase *database = dynamic_cast<ProjectionDatabase*>(mapWin->getProjectionDatabase());
				if (database == nullptr)
				{
					throw InvalidCastException("Invalid instance of projection database was passed");
				}

				m_mapWin = mapWin;
				LayersControl1->Initialize(mapWin);
				LayersControl1->LayerAdded->addListener([&] (const std::wstring &filename, DataGridView *dgv, int rowIndex)
				{
					this->RefreshControlState();
				});
				LayersControl1->LayerRemoved->addListener([&] ()
				{
					this->RefreshControlState();
				});
				if (ProjectionTreeView1->Initialize(database, mapWin))
				{
					this->ProjectionTreeView1->RefreshList();
				}

				this->LayersControl1->setControlType(LayersControl::CustomType::Projection);

				this->RefreshControlState();
			}

			void frmAssignProjection::RefreshControlState()
			{
				btnTest->Enabled = LayersControl1->getSelectedFilename() != L"";
				btnOk->Enabled = LayersControl1->getSelectedFilename() != L"";
			}

			void frmAssignProjection::btnOk_Click(std::any sender, EventArgs *e)
			{
				CoordinateSystem *cs = this->ProjectionTreeView1->getSelectedCoordinateSystem();
				if (cs == nullptr)
				{
					MessageBox::Show(L"No projection is selected", m_mapWin->getApplicationInfo()->getApplicationName(), MessageBoxButtons::OK, MessageBoxIcon::Information);
				}
				else
				{
					if (this->LayersControl1->getFilenames()->Count() == 0)
					{
						MessageBox::Show(L"No files are selected", m_mapWin->getApplicationInfo()->getApplicationName(), MessageBoxButtons::OK, MessageBoxIcon::Information);
					}
					else
					{
						MapWinGIS::GeoProjection *projection = new MapWinGIS::GeoProjection();
						if (projection->ImportFromEPSG(cs->Code))
						{
							frmTesterReport *report = new frmTesterReport();
							int count = 0; // number of successfully processed files

							for (auto name : this->LayersControl1->getFilenames())
							{
								LayerSource *layer = new LayerSource(name);
								std::wstring projName = layer->getProjection() != nullptr ? layer->getProjection()->Name : L"";
								if (layer->getType() != LayerSourceType::Undefined)
								{
									layer->setProjection(projection);
									count++;
								}
								else
								{
									report->AddFile(name, projName, ProjectionOperaion::Skipped, L"");
								}
							}

							if (count > 0)
							{
								MessageBox::Show(StringHelper::formatSimple(L"The projection was successfully assigned to the files: {0}", count), m_mapWin->getApplicationInfo()->getApplicationName(), MessageBoxButtons::OK, MessageBoxIcon::Information);
							}
							if (report->getMismatchedCount() > 0)
							{
								report->ShowReport(projection, L"The following files were not processed:", ReportType::Assignment);
							}
							this->LayersControl1->UpdateProjections();
						}
						else
						{
							MessageBox::Show(L"Failed to initialize the selected projection", m_mapWin->getApplicationInfo()->getApplicationName(), MessageBoxButtons::OK, MessageBoxIcon::Information);
						}
					}
				}
			}

			void frmAssignProjection::btnTest_Click(std::any sender, EventArgs *e)
			{
				std::wstring filename = LayersControl1->getSelectedFilename();

				if (filename == L"")
				{
					MessageBox::Show(L"No file is selected", m_mapWin->getApplicationInfo()->getApplicationName(), MessageBoxButtons::OK, MessageBoxIcon::Information);
					return;
				}

				// initializing target projection
				CoordinateSystem *cs = this->ProjectionTreeView1->getSelectedCoordinateSystem();
				if (cs == nullptr)
				{
					MessageBox::Show(L"No projection is selected", m_mapWin->getApplicationInfo()->getApplicationName(), MessageBoxButtons::OK, MessageBoxIcon::Information);
					return;
				}

				MapWinGIS::GeoProjection *proj = new MapWinGIS::GeoProjection();
				if (!proj->ImportFromEPSG(cs->Code))
				{
					MessageBox::Show(L"Failed to initialize projection: " + cs->Name, L"Unsupported projection", MessageBoxButtons::OK, MessageBoxIcon::Error);
				}
				else
				{
					frmProjectionResults *form = new frmProjectionResults(m_mapWin);
					if (form->Assign(filename, proj))
					{
						form->ShowDialog(this);
					}
					delete form;
				}
			}

			void frmAssignProjection::ProjectionTreeView1_CoordinateSystemSelected(Territory *cs)
			{
				this->lblProjection->Text = cs != nullptr ? L"Projection: " + cs->Name : L"";
			}

			void frmAssignProjection::Dispose(bool disposing)
			{
				if (disposing && (components != nullptr))
				{
					delete components;
				}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//				base.Dispose(disposing);
			}

			void frmAssignProjection::InitializeComponent()
			{
				this->components = new System::ComponentModel::Container();
				this->btnOk = new System::Windows::Forms::Button();
				this->btnClose = new System::Windows::Forms::Button();
				this->SplitContainer1 = new System::Windows::Forms::SplitContainer();
				this->ProjectionTreeView1 = new MapWindow::Controls::Projections::ProjectionTreeView();
				this->LayersControl1 = new MapWindow::Controls::General::LayersControl();
				this->btnTest = new System::Windows::Forms::Button();
				this->lblProjection = new System::Windows::Forms::Label();
				this->toolTip1 = new System::Windows::Forms::ToolTip(this->components);
				this->SplitContainer1->Panel1->SuspendLayout();
				this->SplitContainer1->Panel2->SuspendLayout();
				this->SplitContainer1->SuspendLayout();
				this->SuspendLayout();
				// 
				// btnOk
				// 
				this->btnOk->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
				this->btnOk->Location = System::Drawing::Point(388, 388);
				this->btnOk->Name = L"btnOk";
				this->btnOk->Size = System::Drawing::Size(87, 26);
				this->btnOk->TabIndex = 13;
				this->btnOk->Text = L"Assign";
				this->toolTip1->SetToolTip(this->btnOk, L"Assigns the projection for all selected layers.");
				this->btnOk->UseVisualStyleBackColor = true;
				this->btnOk->Click += new System::EventHandler(this->btnOk_Click);
				// 
				// btnClose
				// 
				this->btnClose->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
				this->btnClose->DialogResult = System::Windows::Forms::DialogResult::Cancel;
				this->btnClose->Location = System::Drawing::Point(579, 388);
				this->btnClose->Name = L"btnClose";
				this->btnClose->Size = System::Drawing::Size(87, 26);
				this->btnClose->TabIndex = 12;
				this->btnClose->Text = L"Close";
				this->btnClose->UseVisualStyleBackColor = true;
				// 
				// SplitContainer1
				// 
				this->SplitContainer1->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom) | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
				this->SplitContainer1->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
				this->SplitContainer1->Location = System::Drawing::Point(4, 3);
				this->SplitContainer1->Name = L"SplitContainer1";
				// 
				// SplitContainer1.Panel1
				// 
				this->SplitContainer1->Panel1->Controls->Add(this->ProjectionTreeView1);
				// 
				// SplitContainer1.Panel2
				// 
				this->SplitContainer1->Panel2->Controls->Add(this->LayersControl1);
				this->SplitContainer1->Size = System::Drawing::Size(663, 380);
				this->SplitContainer1->SplitterDistance = 326;
				this->SplitContainer1->TabIndex = 10;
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
				this->ProjectionTreeView1->setSize(System::Drawing::Size(324, 378));
				this->ProjectionTreeView1->setTabIndex(11);
				this->ProjectionTreeView1->CoordinateSystemSelected->addListener(L"this.ProjectionTreeView1_CoordinateSystemSelected", [&] (MapWindow::Controls::Projections::Territory cs) {this->ProjectionTreeView1_CoordinateSystemSelected(cs);});
				// 
				// LayersControl1
				// 
				this->LayersControl1->setControlType(MapWindow::Controls::General::LayersControl::CustomType::Default);
				this->LayersControl1->Dock = System::Windows::Forms::DockStyle::Fill;
				this->LayersControl1->Location = System::Drawing::Point(0, 0);
				this->LayersControl1->MinimumSize = System::Drawing::Size(233, 262);
				this->LayersControl1->setMultiselect(false);
				this->LayersControl1->Name = L"LayersControl1";
				this->LayersControl1->Size = System::Drawing::Size(331, 378);
				this->LayersControl1->TabIndex = 0;
				// 
				// btnTest
				// 
				this->btnTest->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
				this->btnTest->Location = System::Drawing::Point(484, 388);
				this->btnTest->Name = L"btnTest";
				this->btnTest->Size = System::Drawing::Size(87, 26);
				this->btnTest->TabIndex = 14;
				this->btnTest->Text = L"Test";
				this->toolTip1->SetToolTip(this->btnTest, std::wstring(L"Tries to assign projection for the selected layer and to show it on the World map") + L" to ensure that the layer will be correctly located.");
				this->btnTest->UseVisualStyleBackColor = true;
				this->btnTest->Click += new System::EventHandler(this->btnTest_Click);
				// 
				// lblProjection
				// 
				this->lblProjection->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
				this->lblProjection->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(204)));
				this->lblProjection->Location = System::Drawing::Point(12, 393);
				this->lblProjection->Name = L"lblProjection";
				this->lblProjection->Size = System::Drawing::Size(359, 15);
				this->lblProjection->TabIndex = 15;
				// 
				// frmAssignProjection
				// 
				this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
				this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
				this->CancelButton = this->btnClose;
				this->ClientSize = System::Drawing::Size(671, 417);
				this->Controls->Add(this->lblProjection);
				this->Controls->Add(this->btnTest);
				this->Controls->Add(this->btnOk);
				this->Controls->Add(this->btnClose);
				this->Controls->Add(this->SplitContainer1);
				this->MinimizeBox = false;
				this->Name = L"frmAssignProjection";
				this->ShowInTaskbar = false;
				this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
				this->Text = L"Assign Projection";
				this->SplitContainer1->Panel1->ResumeLayout(false);
				this->SplitContainer1->Panel2->ResumeLayout(false);
				this->SplitContainer1->ResumeLayout(false);
				this->ResumeLayout(false);

			}
		}
	}
}
