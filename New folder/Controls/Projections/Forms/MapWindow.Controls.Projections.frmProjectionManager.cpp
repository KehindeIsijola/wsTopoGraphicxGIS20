#include "MapWindow.Controls.Projections.frmProjectionManager.h"
#include "../../../MapWinInterfaces/Interfaces.h"
#include "../Classes/ProjectionDatabase.h"
#include "../Classes/ProjectionClasses.h"
#include "../Controls/ProjectionTreeView.h"
#include "../Controls/ProjectionMap.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace Projections
		{

			frmProjectionManager::frmProjectionManager(MapWindow::Interfaces::IMapWin *mapWin)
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

				// initializing tree
				if (this->projectionTreeView1->Initialize(database, m_mapWin))
				{
					int gcsCount, pcsCount;
					this->projectionTreeView1->RefreshList(gcsCount, pcsCount);
					lblGcsCount->Text = L"Coordinate systems: " + std::to_wstring(gcsCount);
					lblPcsCount->Text = L"Projections: " + std::to_wstring(pcsCount);
				}
				projectionTreeView1->CoordinateSystemSelected->addListener(L"projectionTreeView1_CoordinateSystemSelected", [&] (MapWindow::Controls::Projections::Territory cs) {projectionTreeView1_CoordinateSystemSelected(cs);});

				// initializing map
				projectionMap1->LoadStateFromExeName(Application->ExecutablePath);
				projectionMap1->CoordinatesChanged->addListener(L"projectionMap1_CoordinatesChanged", [&] (double x, double y, std::wstring textX, std::wstring textY) {projectionMap1_CoordinatesChanged(x, y, textX, textY);});

				// showing information on WGS 84
				IEnumerable<GeographicCS*> *list = projectionTreeView1->getCoordinateSystems().Where([&] (std::any cs)
				{
					return cs->Code == 4326;
				});
				projectionTreeView1_CoordinateSystemSelected(static_cast<Territory*>(list->First()));
			}

			void frmProjectionManager::projectionMap1_CoordinatesChanged(double x, double y, const std::wstring &textX, const std::wstring &textY)
			{
				lblX->Text = L"Long: " + textX;
				lblY->Text = L"Lat: " + textY;
			}

			void frmProjectionManager::projectionTreeView1_CoordinateSystemSelected(Territory *cs)
			{
				projectionMap1->DrawCoordinateSystem(cs);
				projectionMap1->ZoomToCoordinateSystem(cs);

				m_lastCode = cs->Code;
				txtCode->Text = std::to_wstring(cs->Code);
				txtName->Text = cs->Name;
				CoordinateSystem *coord = dynamic_cast<CoordinateSystem*>(cs);
				if (coord != nullptr)
				{
					txtRemarks->Text = coord->Remarks != L"" ? coord->Remarks : L"No remarks";
					txtScope->Text = coord->Scope != L"" ? coord->Scope: L"No description";
				}
			}

			void frmProjectionManager::linkLabel1_LinkClicked(std::any sender, LinkLabelLinkClickedEventArgs *e)
			{
				try
				{
					std::wstring link = L"http://spatialreference.org/ref/epsg/" + txtCode->Text + L"/";
					System::Diagnostics::Process::Start(link);
				}
				catch (const Exception &ex)
				{
					MessageBox::Show(L"Unable to open link that was clicked." + L"\r\n" + ex->Message);
				}
			}

			void frmProjectionManager::btnZoomToMaxExtents_Click(std::any sender, EventArgs *e)
			{
				projectionMap1->ZoomToMaxExtents();
			}

			void frmProjectionManager::btnProperties_Click(std::any sender, EventArgs *e)
			{
				int code;
				if (int::TryParse(txtCode->Text, code))
				{
					projectionTreeView1->ShowProjectionProperties(code);
				}
			}

			void frmProjectionManager::btnZoomToProjection_Click(std::any sender, EventArgs *e)
			{
				projectionMap1->ZoomToCoordinateSystem();
			}

			void frmProjectionManager::txtCode_Validating(std::any sender, CancelEventArgs *e)
			{
				this->ShowProjectionByCode();
			}

			void frmProjectionManager::txtCode_KeyPress(std::any sender, KeyPressEventArgs *e)
			{
				if (e->KeyChar == static_cast<wchar_t>(Keys->Enter))
				{
					this->ShowProjectionByCode();
				}
			}

			void frmProjectionManager::ShowProjectionByCode()
			{
				int val;
				if (!int::TryParse(txtCode->Text, val))
				{
					txtCode->Text = std::to_wstring(m_lastCode);
					val = m_lastCode;
				}

				if (val == m_lastCode)
				{
					return;
				}

				// showing information on WGS 84
				IEnumerable<GeographicCS*> *list = projectionTreeView1->getCoordinateSystems().Where([&] (std::any cs)
				{
					return cs->Code == val;
				});
				if (list->Count() > 0)
				{
					projectionTreeView1_CoordinateSystemSelected(static_cast<CoordinateSystem*>(list->First()));
				}
				else
				{
					IEnumerable<ProjectedCS*> *list2 = projectionTreeView1->getProjections().Where([&] (std::any cs)
					{
						return cs->Code == val;
					});
					if (list2->Count() > 0)
					{
						projectionTreeView1_CoordinateSystemSelected(static_cast<CoordinateSystem*>(list2->First()));
					}
					else
					{
						txtCode->Text = std::to_wstring(m_lastCode);
						MessageBox::Show(L"Failed to find coordinate system with EPSG code: " + std::to_wstring(val), m_mapWin->getApplicationInfo()->getApplicationName(), MessageBoxButtons::OK, MessageBoxIcon::Information);
					}
				}
			}

			void frmProjectionManager::Dispose(bool disposing)
			{
				if (disposing && (components != nullptr))
				{
					delete components;
				}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//				base.Dispose(disposing);
			}

			void frmProjectionManager::InitializeComponent()
			{
				this->components = new System::ComponentModel::Container();
				System::ComponentModel::ComponentResourceManager *resources = new System::ComponentModel::ComponentResourceManager(frmProjectionManager::typeid);
				this->statusStrip1 = new System::Windows::Forms::StatusStrip();
				this->lblGcsCount = new System::Windows::Forms::ToolStripStatusLabel();
				this->lblPcsCount = new System::Windows::Forms::ToolStripStatusLabel();
				this->lblX = new System::Windows::Forms::ToolStripStatusLabel();
				this->lblY = new System::Windows::Forms::ToolStripStatusLabel();
				this->splitContainer1 = new System::Windows::Forms::SplitContainer();
				this->splitContainer2 = new System::Windows::Forms::SplitContainer();
				this->panel1 = new System::Windows::Forms::Panel();
				this->btnZoomToProjection = new System::Windows::Forms::Button();
				this->btnProperties = new System::Windows::Forms::Button();
				this->label2 = new System::Windows::Forms::Label();
				this->label1 = new System::Windows::Forms::Label();
				this->btnZoomToMaxExtents = new System::Windows::Forms::Button();
				this->txtRemarks = new System::Windows::Forms::TextBox();
				this->txtScope = new System::Windows::Forms::TextBox();
				this->txtName = new System::Windows::Forms::TextBox();
				this->linkLabel1 = new System::Windows::Forms::LinkLabel();
				this->txtCode = new System::Windows::Forms::TextBox();
				this->imageList1 = new System::Windows::Forms::ImageList(this->components);
				this->projectionTreeView1 = new MapWindow::Controls::Projections::ProjectionTreeView();
				this->projectionMap1 = new MapWindow::Controls::Projections::ProjectionMap();
				this->splitContainer1->Panel1->SuspendLayout();
				this->splitContainer1->Panel2->SuspendLayout();
				this->splitContainer1->SuspendLayout();
				this->splitContainer2->Panel1->SuspendLayout();
				this->splitContainer2->Panel2->SuspendLayout();
				this->splitContainer2->SuspendLayout();
				this->panel1->SuspendLayout();
				(static_cast<System::ComponentModel::ISupportInitialize*>(this->projectionMap1))->BeginInit();
				this->SuspendLayout();
				// 
				// statusStrip1
				// 
				this->statusStrip1->Location = System::Drawing::Point(0, 450);
				this->statusStrip1->Name = L"statusStrip1";
				this->statusStrip1->Size = System::Drawing::Size(674, 22);
				this->statusStrip1->TabIndex = 1;
				this->statusStrip1->Text = L"statusStrip1";
				this->statusStrip1->Items->Add(lblGcsCount);
				this->statusStrip1->Items->Add(lblPcsCount);
				this->statusStrip1->Items->Add(lblX);
				this->statusStrip1->Items->Add(lblY);
				// 
				// lblGcsCount
				// 
				this->lblGcsCount->Name = L"lblGcsCount";
				this->lblGcsCount->Size = System::Drawing::Size(97, 19);
				this->lblGcsCount->Text = L"Geopraphical CS:";
				// 
				// lblPcsCount
				// 
				this->lblPcsCount->BorderSides = System::Windows::Forms::ToolStripStatusLabelBorderSides::Right;
				this->lblPcsCount->BorderStyle = System::Windows::Forms::Border3DStyle::Etched;
				this->lblPcsCount->Name = L"lblPcsCount";
				this->lblPcsCount->Size = System::Drawing::Size(81, 19);
				this->lblPcsCount->Text = L"Projected CS:";
				// 
				// lblX
				// 
				this->lblX->Name = L"lblX";
				this->lblX->Size = System::Drawing::Size(55, 19);
				this->lblX->Text = L"Long: 0.0";
				// 
				// lblY
				// 
				this->lblY->Name = L"lblY";
				this->lblY->Size = System::Drawing::Size(44, 19);
				this->lblY->Text = L"Lat: 0.0";
				// 
				// splitContainer1
				// 
				this->splitContainer1->Dock = System::Windows::Forms::DockStyle::Fill;
				this->splitContainer1->Location = System::Drawing::Point(0, 0);
				this->splitContainer1->Name = L"splitContainer1";
				// 
				// splitContainer1.Panel1
				// 
				this->splitContainer1->Panel1->Controls->Add(this->projectionTreeView1);
				// 
				// splitContainer1.Panel2
				// 
				this->splitContainer1->Panel2->Controls->Add(this->splitContainer2);
				this->splitContainer1->Size = System::Drawing::Size(674, 450);
				this->splitContainer1->SplitterDistance = 326;
				this->splitContainer1->TabIndex = 3;
				// 
				// splitContainer2
				// 
				this->splitContainer2->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
				this->splitContainer2->Dock = System::Windows::Forms::DockStyle::Fill;
				this->splitContainer2->FixedPanel = System::Windows::Forms::FixedPanel::Panel1;
				this->splitContainer2->IsSplitterFixed = true;
				this->splitContainer2->Location = System::Drawing::Point(0, 0);
				this->splitContainer2->Name = L"splitContainer2";
				this->splitContainer2->Orientation = System::Windows::Forms::Orientation::Horizontal;
				// 
				// splitContainer2.Panel1
				// 
				this->splitContainer2->Panel1->Controls->Add(this->panel1);
				this->splitContainer2->Panel1MinSize = 0;
				// 
				// splitContainer2.Panel2
				// 
				this->splitContainer2->Panel2->Controls->Add(this->projectionMap1);
				this->splitContainer2->Size = System::Drawing::Size(344, 450);
				this->splitContainer2->SplitterDistance = 191;
				this->splitContainer2->TabIndex = 13;
				// 
				// panel1
				// 
				this->panel1->Controls->Add(this->btnZoomToProjection);
				this->panel1->Controls->Add(this->btnProperties);
				this->panel1->Controls->Add(this->label2);
				this->panel1->Controls->Add(this->label1);
				this->panel1->Controls->Add(this->btnZoomToMaxExtents);
				this->panel1->Controls->Add(this->txtRemarks);
				this->panel1->Controls->Add(this->txtScope);
				this->panel1->Controls->Add(this->txtName);
				this->panel1->Controls->Add(this->linkLabel1);
				this->panel1->Controls->Add(this->txtCode);
				this->panel1->Dock = System::Windows::Forms::DockStyle::Fill;
				this->panel1->Location = System::Drawing::Point(0, 0);
				this->panel1->Name = L"panel1";
				this->panel1->Size = System::Drawing::Size(342, 189);
				this->panel1->TabIndex = 10;
				// 
				// btnZoomToProjection
				// 
				this->btnZoomToProjection->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
				this->btnZoomToProjection->ImageIndex = 1;
				this->btnZoomToProjection->ImageList = this->imageList1;
				this->btnZoomToProjection->Location = System::Drawing::Point(112, 156);
				this->btnZoomToProjection->Margin = System::Windows::Forms::Padding(5);
				this->btnZoomToProjection->Name = L"btnZoomToProjection";
				this->btnZoomToProjection->RightToLeft = System::Windows::Forms::RightToLeft::No;
				this->btnZoomToProjection->Size = System::Drawing::Size(123, 28);
				this->btnZoomToProjection->TabIndex = 20;
				this->btnZoomToProjection->Text = L"Zoom to projection";
				this->btnZoomToProjection->TextAlign = System::Drawing::ContentAlignment::MiddleRight;
				this->btnZoomToProjection->UseVisualStyleBackColor = true;
				this->btnZoomToProjection->Click += new System::EventHandler(this->btnZoomToProjection_Click);
				// 
				// btnProperties
				// 
				this->btnProperties->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
				this->btnProperties->ImageIndex = 2;
				this->btnProperties->ImageList = this->imageList1;
				this->btnProperties->Location = System::Drawing::Point(245, 156);
				this->btnProperties->Margin = System::Windows::Forms::Padding(5);
				this->btnProperties->Name = L"btnProperties";
				this->btnProperties->Size = System::Drawing::Size(84, 28);
				this->btnProperties->TabIndex = 19;
				this->btnProperties->Text = L"Properties";
				this->btnProperties->TextAlign = System::Drawing::ContentAlignment::MiddleRight;
				this->btnProperties->UseVisualStyleBackColor = true;
				this->btnProperties->Click += new System::EventHandler(this->btnProperties_Click);
				// 
				// label2
				// 
				this->label2->AutoSize = true;
				this->label2->Location = System::Drawing::Point(11, 49);
				this->label2->Name = L"label2";
				this->label2->Size = System::Drawing::Size(35, 13);
				this->label2->TabIndex = 18;
				this->label2->Text = L"Name";
				// 
				// label1
				// 
				this->label1->AutoSize = true;
				this->label1->Location = System::Drawing::Point(11, 19);
				this->label1->Name = L"label1";
				this->label1->Size = System::Drawing::Size(32, 13);
				this->label1->TabIndex = 17;
				this->label1->Text = L"Code";
				// 
				// btnZoomToMaxExtents
				// 
				this->btnZoomToMaxExtents->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
				this->btnZoomToMaxExtents->ImageIndex = 0;
				this->btnZoomToMaxExtents->ImageList = this->imageList1;
				this->btnZoomToMaxExtents->Location = System::Drawing::Point(12, 156);
				this->btnZoomToMaxExtents->Margin = System::Windows::Forms::Padding(5);
				this->btnZoomToMaxExtents->Name = L"btnZoomToMaxExtents";
				this->btnZoomToMaxExtents->Size = System::Drawing::Size(90, 28);
				this->btnZoomToMaxExtents->TabIndex = 16;
				this->btnZoomToMaxExtents->Text = L"Zoom to All";
				this->btnZoomToMaxExtents->TextAlign = System::Drawing::ContentAlignment::MiddleRight;
				this->btnZoomToMaxExtents->UseVisualStyleBackColor = true;
				this->btnZoomToMaxExtents->Click += new System::EventHandler(this->btnZoomToMaxExtents_Click);
				// 
				// txtRemarks
				// 
				this->txtRemarks->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
				this->txtRemarks->Location = System::Drawing::Point(13, 117);
				this->txtRemarks->Multiline = true;
				this->txtRemarks->Name = L"txtRemarks";
				this->txtRemarks->ReadOnly = true;
				this->txtRemarks->Size = System::Drawing::Size(317, 32);
				this->txtRemarks->TabIndex = 14;
				// 
				// txtScope
				// 
				this->txtScope->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
				this->txtScope->Location = System::Drawing::Point(14, 81);
				this->txtScope->Multiline = true;
				this->txtScope->Name = L"txtScope";
				this->txtScope->ReadOnly = true;
				this->txtScope->Size = System::Drawing::Size(316, 30);
				this->txtScope->TabIndex = 13;
				// 
				// txtName
				// 
				this->txtName->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
				this->txtName->Location = System::Drawing::Point(49, 46);
				this->txtName->Name = L"txtName";
				this->txtName->ReadOnly = true;
				this->txtName->Size = System::Drawing::Size(281, 20);
				this->txtName->TabIndex = 10;
				// 
				// linkLabel1
				// 
				this->linkLabel1->AutoSize = true;
				this->linkLabel1->Location = System::Drawing::Point(118, 19);
				this->linkLabel1->Name = L"linkLabel1";
				this->linkLabel1->Size = System::Drawing::Size(66, 13);
				this->linkLabel1->TabIndex = 8;
				this->linkLabel1->TabStop = true;
				this->linkLabel1->Text = L"See online...";
				this->linkLabel1->LinkClicked += new System::Windows::Forms::LinkLabelLinkClickedEventHandler(this->linkLabel1_LinkClicked);
				// 
				// txtCode
				// 
				this->txtCode->Location = System::Drawing::Point(49, 16);
				this->txtCode->Name = L"txtCode";
				this->txtCode->Size = System::Drawing::Size(63, 20);
				this->txtCode->TabIndex = 7;
				this->txtCode->KeyPress += new System::Windows::Forms::KeyPressEventHandler(this->txtCode_KeyPress);
				this->txtCode->Validating += new System::ComponentModel::CancelEventHandler(this->txtCode_Validating);
				// 
				// imageList1
				// 
				this->imageList1->ImageStream = (static_cast<System::Windows::Forms::ImageListStreamer*>(resources->GetObject(L"imageList1.ImageStream")));
				this->imageList1->TransparentColor = System::Drawing::Color::Transparent;
				this->imageList1->Images->SetKeyName(0, L"zoom-extentNew.png");
				this->imageList1->Images->SetKeyName(1, L"zoom-selectionNew.png");
				this->imageList1->Images->SetKeyName(2, L"page_white_magnify.png");
				// 
				// projectionTreeView1
				// 
				this->projectionTreeView1->setDock(System::Windows::Forms::DockStyle::Fill);
				this->projectionTreeView1->setHideSelection(false);
				this->projectionTreeView1->setImageIndex(0);
				this->projectionTreeView1->setLocation(System::Drawing::Point(0, 0));
				this->projectionTreeView1->setName(L"projectionTreeView1");
				this->projectionTreeView1->setSelectedImageIndex(0);
				this->projectionTreeView1->setSize(System::Drawing::Size(326, 450));
				this->projectionTreeView1->setTabIndex(0);
				// 
				// projectionMap1
				// 
				this->projectionMap1->Dock = System::Windows::Forms::DockStyle::Fill;
				this->projectionMap1->Enabled = true;
				this->projectionMap1->Location = System::Drawing::Point(0, 0);
				this->projectionMap1->Name = L"projectionMap1";
				this->projectionMap1->OcxState = (static_cast<System::Windows::Forms::AxHost::State*>(resources->GetObject(L"projectionMap1.OcxState")));
				this->projectionMap1->Size = System::Drawing::Size(342, 253);
				this->projectionMap1->TabIndex = 12;
				// 
				// frmProjectionManager
				// 
				this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
				this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
				this->ClientSize = System::Drawing::Size(674, 472);
				this->Controls->Add(this->splitContainer1);
				this->Controls->Add(this->statusStrip1);
				this->MinimizeBox = false;
				this->Name = L"frmProjectionManager";
				this->ShowInTaskbar = false;
				this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
				this->Text = L"Projection Viewer";
				this->splitContainer1->Panel1->ResumeLayout(false);
				this->splitContainer1->Panel2->ResumeLayout(false);
				this->splitContainer1->ResumeLayout(false);
				this->splitContainer2->Panel1->ResumeLayout(false);
				this->splitContainer2->Panel2->ResumeLayout(false);
				this->splitContainer2->ResumeLayout(false);
				this->panel1->ResumeLayout(false);
				this->panel1->PerformLayout();
				(static_cast<System::ComponentModel::ISupportInitialize*>(this->projectionMap1))->EndInit();
				this->ResumeLayout(false);
				this->PerformLayout();

			}
		}
	}
}
