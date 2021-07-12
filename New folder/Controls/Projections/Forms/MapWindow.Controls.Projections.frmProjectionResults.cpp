#include "MapWindow.Controls.Projections.frmProjectionResults.h"
#include "../../../MapWinInterfaces/Interfaces.h"
#include "../Controls/ProjectionMap.h"
#include "../../General/DataGridViewMW.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace Projections
		{

			frmProjectionResults::frmProjectionResults(MapWindow::Interfaces::IMapWin *mapWin)
			{
				InitializeComponent();

				if (mapWin == nullptr)
				{
					throw ArgumentException("Reference to MapWindow wasn't passed.");
				}

				m_mapWin = mapWin;

				projectionMap1->LoadStateFromExeName(Application->ExecutablePath);
				projectionMap1->CoordinatesChanged->addListener(L"projectionMap1_CoordinatesChanged", [&] (double x, double y, std::wstring textX, std::wstring textY) {projectionMap1_CoordinatesChanged(x, y, textX, textY);});
				dgv->setSelectionMode(DataGridViewSelectionMode::FullRowSelect);
				//dgv.SelectionChanged += new EventHandler(dgv_SelectionChanged);
			}

			void frmProjectionResults::projectionMap1_CoordinatesChanged(double x, double y, const std::wstring &textX, const std::wstring &textY)
			{
				lblX->Text = L"X: " + textX + L"deg.";
				lblY->Text = L"Y: " + textY + L"deg.";
			}

//C# TO C++ CONVERTER WARNING: Unlike C#, there is no automatic call to this finalizer method in native C++:
			void frmProjectionResults::Finalize()
			{
						this->Dispose(false);
				projectionMap1->RemoveAllLayers();
				if (m_shapefile != nullptr)
				{
					m_shapefile->Close();
					m_shapefile = nullptr;
				}
				//foreach (DataGridViewRow row in dgv.Rows)
				//{
				//    if (row.Tag != null)
				//    {
				//        MapWinGIS.Shapefile sf = row.Tag as MapWinGIS.Shapefile;
				//        if (sf != null)
				//        {
				//            sf.Close();
				//            sf = null;
				//        }
				//    }
				//}
			}

			bool frmProjectionResults::Assign(const std::wstring &filename, MapWinGIS::GeoProjection *proj)
			{
				MapWinGIS::GeoProjection *projWGS84 = new MapWinGIS::GeoProjection();
				if (!projWGS84->ImportFromEPSG(4326))
				{
					MessageBox::Show(L"Failed to initialize WGS84 coordinate system.", L"Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
					return false;
				}

				bool sameProj = proj->get_IsSame(projWGS84);
				int count = 0;

				bool success = false;
				int rowIndex = dgv->getRows()->Add();

				m_shapefile = new MapWinGIS::Shapefile();
				if (m_shapefile->Open(filename, dynamic_cast<MapWinGIS::ICallback*>(m_mapWin->getLayers())))
				{
					this->Text = L"Assigning projection: " + FileSystem::getFileName(filename);
					this->lblProjection->Text = L"Projection: " + proj->Name;

					// it will be faster to assing new instance of class
					// as ImportFromEPSG() is slow according to GDAL documentation
					m_shapefile->GeoProjection = proj;

					if (!sameProj)
					{
						// we can't show preview on map without reprojection
						if ((m_shapefile->StartEditingShapes(true, nullptr)))
						{
							if (m_shapefile->ReprojectInPlace(projWGS84, count))
							{
								success = true;
							}
						}
					}
					else
					{
						success = true;
					}
				}

				if (success)
				{
					this->AddShapefile(m_shapefile);
					return true;
				}
				else
				{
					// no success in reprojection
					m_shapefile->Close();
					return false;
				}
			}

			void frmProjectionResults::AddShapefile(MapWinGIS::Shapefile *sf)
			{
				if (sf != nullptr)
				{
					m_layerHandle = projectionMap1->AddLayer(sf, true);
					MapWinGIS::Utils *utils = new MapWinGIS::Utils();
					MapWinGIS::ShapeDrawingOptions *options = sf->DefaultDrawingOptions;
					options->FillColor = utils->ColorByName(MapWinGIS::tkMapColor::Orange);
					options->FillTransparency = 110;
					options->LineColor = utils->ColorByName(MapWinGIS::tkMapColor::Orange);
					projectionMap1->ZoomToLayer(m_layerHandle);
				}
			}

			void frmProjectionResults::Dispose(bool disposing)
			{
				if (disposing && (components != nullptr))
				{
					delete components;
				}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//				base.Dispose(disposing);
			}

			void frmProjectionResults::InitializeComponent()
			{
				System::ComponentModel::ComponentResourceManager *resources = new System::ComponentModel::ComponentResourceManager(frmProjectionResults::typeid);
				System::Windows::Forms::DataGridViewCellStyle *dataGridViewCellStyle1 = new System::Windows::Forms::DataGridViewCellStyle();
				this->splitContainer1 = new System::Windows::Forms::SplitContainer();
				this->projectionMap1 = new MapWindow::Controls::Projections::ProjectionMap();
				this->statusStrip1 = new System::Windows::Forms::StatusStrip();
				this->lblX = new System::Windows::Forms::ToolStripStatusLabel();
				this->lblY = new System::Windows::Forms::ToolStripStatusLabel();
				this->lblProjection = new System::Windows::Forms::ToolStripStatusLabel();
				this->dgv = new MapWindow::Controls::General::DataGridViewMW();
				this->Column1 = new System::Windows::Forms::DataGridViewTextBoxColumn();
				this->Column2 = new System::Windows::Forms::DataGridViewTextBoxColumn();
				this->btnCancel = new System::Windows::Forms::Button();
				this->splitContainer1->Panel1->SuspendLayout();
				this->splitContainer1->Panel2->SuspendLayout();
				this->splitContainer1->SuspendLayout();
				(static_cast<System::ComponentModel::ISupportInitialize*>(this->projectionMap1))->BeginInit();
				this->statusStrip1->SuspendLayout();
				(static_cast<System::ComponentModel::ISupportInitialize*>(this->dgv))->BeginInit();
				this->SuspendLayout();
				// 
				// splitContainer1
				// 
				this->splitContainer1->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom) | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
				this->splitContainer1->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
				this->splitContainer1->Location = System::Drawing::Point(2, 2);
				this->splitContainer1->Name = L"splitContainer1";
				// 
				// splitContainer1.Panel1
				// 
				this->splitContainer1->Panel1->Controls->Add(this->projectionMap1);
				this->splitContainer1->Panel1->Controls->Add(this->statusStrip1);
				// 
				// splitContainer1.Panel2
				// 
				this->splitContainer1->Panel2->Controls->Add(this->dgv);
				this->splitContainer1->Panel2Collapsed = true;
				this->splitContainer1->Size = System::Drawing::Size(737, 419);
				this->splitContainer1->SplitterDistance = 363;
				this->splitContainer1->TabIndex = 0;
				// 
				// projectionMap1
				// 
				this->projectionMap1->Dock = System::Windows::Forms::DockStyle::Fill;
				this->projectionMap1->Enabled = true;
				this->projectionMap1->Location = System::Drawing::Point(0, 0);
				this->projectionMap1->Name = L"projectionMap1";
				this->projectionMap1->OcxState = (static_cast<System::Windows::Forms::AxHost::State*>(resources->GetObject(L"projectionMap1.OcxState")));
				this->projectionMap1->Size = System::Drawing::Size(735, 393);
				this->projectionMap1->TabIndex = 0;
				// 
				// statusStrip1
				// 
				this->statusStrip1->Items->AddRange({this->lblX, this->lblY, this->lblProjection});
				this->statusStrip1->Location = System::Drawing::Point(0, 393);
				this->statusStrip1->Name = L"statusStrip1";
				this->statusStrip1->Size = System::Drawing::Size(735, 24);
				this->statusStrip1->TabIndex = 1;
				this->statusStrip1->Text = L"statusStrip1";
				// 
				// lblX
				// 
				this->lblX->Name = L"lblX";
				this->lblX->Size = System::Drawing::Size(14, 19);
				this->lblX->Text = L"X";
				// 
				// lblY
				// 
				this->lblY->Name = L"lblY";
				this->lblY->Size = System::Drawing::Size(14, 19);
				this->lblY->Text = L"Y";
				// 
				// lblProjection
				// 
				this->lblProjection->BorderSides = System::Windows::Forms::ToolStripStatusLabelBorderSides::Left;
				this->lblProjection->Name = L"lblProjection";
				this->lblProjection->Size = System::Drawing::Size(65, 19);
				this->lblProjection->Text = L"projection";
				// 
				// dgv
				// 
				this->dgv->setAllowUserToAddRows(false);
				this->dgv->setAllowUserToDeleteRows(false);
				this->dgv->setAllowUserToResizeRows(false);
				this->dgv->setBackgroundColor(System::Drawing::Color::White);
				this->dgv->setBorderStyle(System::Windows::Forms::BorderStyle::None);
				this->dgv->setColumnHeadersHeightSizeMode(System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize);
				this->dgv->getColumns()->AddRange({this->Column1, this->Column2});
				this->dgv->setDock(System::Windows::Forms::DockStyle::Fill);
				this->dgv->setLocation(System::Drawing::Point(0, 0));
				this->dgv->setMultiSelect(false);
				this->dgv->setName(L"dgv");
				this->dgv->setRowHeadersVisible(false);
				dataGridViewCellStyle1->SelectionBackColor = System::Drawing::Color::White;
				dataGridViewCellStyle1->SelectionForeColor = System::Drawing::Color::Black;
				this->dgv->setRowsDefaultCellStyle(dataGridViewCellStyle1);
				this->dgv->setSelectionMode(System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect);
				this->dgv->setShapefileDrawingColumn(-1);
				this->dgv->setSize(System::Drawing::Size(94, 98));
				this->dgv->setTabIndex(0);
				this->dgv->setVisible(false);
				// 
				// Column1
				// 
				this->Column1->HeaderText = L"Name";
				this->Column1->Name = L"Column1";
				this->Column1->ReadOnly = true;
				// 
				// Column2
				// 
				this->Column2->HeaderText = L"Comments";
				this->Column2->Name = L"Column2";
				this->Column2->ReadOnly = true;
				// 
				// btnCancel
				// 
				this->btnCancel->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
				this->btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
				this->btnCancel->Location = System::Drawing::Point(635, 427);
				this->btnCancel->Name = L"btnCancel";
				this->btnCancel->Size = System::Drawing::Size(104, 26);
				this->btnCancel->TabIndex = 1;
				this->btnCancel->Text = L"Close";
				this->btnCancel->UseVisualStyleBackColor = true;
				// 
				// frmProjectionResults
				// 
				this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
				this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
				this->ClientSize = System::Drawing::Size(743, 458);
				this->Controls->Add(this->btnCancel);
				this->Controls->Add(this->splitContainer1);
				this->MinimizeBox = false;
				this->Name = L"frmProjectionResults";
				this->ShowInTaskbar = false;
				this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
				this->Text = L"Assigning projection: results";
				this->splitContainer1->Panel1->ResumeLayout(false);
				this->splitContainer1->Panel1->PerformLayout();
				this->splitContainer1->Panel2->ResumeLayout(false);
				this->splitContainer1->ResumeLayout(false);
				(static_cast<System::ComponentModel::ISupportInitialize*>(this->projectionMap1))->EndInit();
				this->statusStrip1->ResumeLayout(false);
				this->statusStrip1->PerformLayout();
				(static_cast<System::ComponentModel::ISupportInitialize*>(this->dgv))->EndInit();
				this->ResumeLayout(false);

			}
		}
	}
}
