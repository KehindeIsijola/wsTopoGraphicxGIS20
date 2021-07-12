#include "MapWindow.Controls.General.LayersControl.h"
#include "../../MapWinInterfaces/Interfaces.h"
#include "MapWindow.Controls.General.LayersDialog.h"
#include "DataGridViewMW.h"
#include "../Properties/Resources.Designer.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace General
		{

			bool LayersControl::getMultiselect() const
			{
				return m_multiselect;
			}

			void LayersControl::setMultiselect(bool value)
			{
				m_multiselect = value;
			}

			int LayersControl::getCustomColumnIndex() const
			{
				return CMN_CUSTOM;
			}

			LayersControl::CustomType LayersControl::getControlType() const
			{
				return m_controlType;
			}

			void LayersControl::setControlType(CustomType value)
			{
				dgv->getColumns()[CMN_CUSTOM]->Visible = (value != CustomType::Default);
				m_controlType = value;
				if (m_controlType == CustomType::Projection)
				{
					dgv->getColumns()[CMN_CUSTOM]->HeaderText = L"Projection";
				}
			}

			IEnumerable<std::wstring> *LayersControl::getFilenames() const
			{
				IEnumerable<DataGridViewRow*> *rows = dgv->getRows()->Cast<DataGridViewRow*>().Where([&] (std::any row)
				{
					static_cast<bool>(row::Cells[CMN_CHECK]->Value);
				});
				return rows->Select([&] (std::any row)
				{
					(string)row.Tag;
				});
			}

			LayersControl::LayersControl()
			{
				InitializeComponent();
			}

			void LayersControl::Initialize(MapWindow::Interfaces::IMapWin *mapWin)
			{
				m_mapWin = mapWin;
				m_multiselect = true;
				m_controlType = CustomType::Default;
				this->LayerAdded->addListener(L"LayersControl_LayerAdded", [&] (std::wstring filename, DataGridView dgv, int rowIndex) {LayersControl_LayerAdded(filename, dgv, rowIndex);});
			}

			void LayersControl::btnOpen_Click(std::any sender, EventArgs *e)
			{
				MapWinGIS::Shapefile *sf = new MapWinGIS::Shapefile();
				OpenFileDialog *dlg = new OpenFileDialog();
				dlg->Filter = sf->CdlgFilter;
				dlg->Multiselect = m_multiselect;

				if (dlg->ShowDialog() == DialogResult::OK)
				{
					m_filenames = dlg->FileNames;
					FillGrid();
				}
			}

			void LayersControl::btnAdd_Click(std::any sender, EventArgs *e)
			{
				std::vector<MapWindow::Interfaces::eLayerType> types = {eLayerType::LineShapefile, eLayerType::PointShapefile, eLayerType::PolygonShapefile};

				IEnumerable<std::wstring> *existingNames = from DataGridViewRow row in dgv->getRows() select (std::wstring)row->Tag;

				LayersDialog *dlg = new LayersDialog(m_mapWin, types, existingNames);
				if (dlg->ShowDialog() == DialogResult::OK)
				{
					// first we remove non selected layers if any
					if (dlg->getNonSelectedLayers() != nullptr)
					{
						List<DataGridViewRow*> *deleteList = new List<DataGridViewRow*>();
						IEnumerable<std::wstring> *layers = dlg->getNonSelectedLayers()->Select([&] (std::any l)
						{
							l::FileName;
						});

						for (auto row : dgv->getRows())
						{
							if (layers->Contains(static_cast<std::wstring>(row->Tag)))
							{
								deleteList->Add(row);
							}
						}

						for (auto row : deleteList)
						{
							dgv->getRows()->Remove(row);
						}
					}

				   // the we add any selected ones if there are not here:
					if (dlg->getSelectedLayers() != nullptr)
					{
						IEnumerable<std::wstring> *layers = dlg->getSelectedLayers()->Select([&] (std::any l)
						{
							l::FileName;
						})->Where([&] (std::any l)
						{
							!existingNames->Contains(l);
						});
						for (auto filename : layers)
						{
							int index = dgv->getRows()->Add();
							dgv[CMN_CHECK][index]->Value = true;
							dgv[CMN_NAME][index]->Value = FileSystem::getFileName(filename);
							dgv->getRows()[index]->Tag = filename;
							this->FireLayerAdded(filename, this->dgv, index);
						}
					}

				   this->AutoResizeColumns();
				}
				delete dlg;
			}

			void LayersControl::FillGrid()
			{
				if (m_filenames == nullptr)
				{
					return;
				}

				// prevents duplicated names
				IEnumerable<std::wstring> *existingNames = from DataGridViewRow row in dgv->getRows() select (std::wstring)row->Tag;
				IEnumerable<std::wstring> *duplicates = m_filenames->Where([&] (std::any name)
				{
					existingNames->Contains(name);
				});

				// notifiing the user about duplicates
				if (duplicates->Count() > 0)
				{
					std::wstring s = L"";
					for (auto name : duplicates)
					{
						s += L"\r\n" + name;
					}

					MessageBox::Show(L"Some of the layers are already present in the list:" + s, m_mapWin->getApplicationInfo()->getApplicationName(), MessageBoxButtons::OK, MessageBoxIcon::Information);
				}

				for (auto filename : m_filenames)
				{
					if (existingNames->Contains(filename))
					{
						continue;
					}

					int index = dgv->getRows()->Add();
					dgv[CMN_CHECK][index]->Value = true;
					dgv[CMN_NAME][index]->Value = FileSystem::getFileName(filename);
					dgv->getRows()[index]->Tag = filename;
					this->FireLayerAdded(filename, this->dgv, index);
				}
				m_filenames = nullptr;

				this->AutoResizeColumns();
			}

			void LayersControl::AutoResizeColumns()
			{
				dgv->AutoResizeColumn(CMN_NAME, DataGridViewAutoSizeColumnMode::AllCells);
				dgv->AutoResizeColumn(CMN_CUSTOM, DataGridViewAutoSizeColumnMode::AllCells);
			}

			void LayersControl::FireLayerAdded(const std::wstring &filename, DataGridView *dgv, int rowIndex)
			{
				if (LayerAdded != nullptr)
				{
					for (auto listener : LayerAdded->listeners())
					{
						listener(filename, dgv, rowIndex);
					}
				}
			}

			void LayersControl::FireLayerRemoved()
			{
				if (LayerRemoved != nullptr)
				{
					for (auto listener : LayerRemoved->listeners())
					{
						listener();
					}
				}
			}

			void LayersControl::LayersControl_LayerAdded(const std::wstring &filename, DataGridView *dgv, int rowIndex)
			{
				this->UpdateProjection(filename, dgv, rowIndex);
			}

			void LayersControl::UpdateProjection(const std::wstring &filename, DataGridView *dgv, int rowIndex)
			{
				if (this->getControlType() == CustomType::Projection)
				{
					std::wstring name = L"";
					MapWinGIS::Shapefile *sf = new MapWinGIS::Shapefile();
					if (sf->Open(filename, nullptr))
					{
						name = sf->GeoProjection->Name;
						ProjectionDatabase *db = dynamic_cast<ProjectionDatabase*>(m_mapWin->getProjectionDatabase());
						if (db != nullptr)
						{
							CoordinateSystem *cs = db->GetCoordinateSystem(sf->GeoProjection, ProjectionSearchType::UseDialects);
							if (cs != nullptr)
							{
								name = cs->Name;
							}
						}

						dgv[this->getCustomColumnIndex()][rowIndex]->Value = name;
						sf->Close();
					}
					sf = nullptr;

					if (name == L"")
					{
						dgv[this->getCustomColumnIndex()][rowIndex]->Value = L"Undefined";
					}
				}
			}

			void LayersControl::UpdateProjections()
			{
				for (int i = 0; i < dgv->getRows()->Count; i++)
				{
					this->UpdateProjection(dynamic_cast<std::wstring>(dgv->getRows()[i]->Tag), this->dgv, i);
				}
			}

			void LayersControl::btnClear_Click(std::any sender, EventArgs *e)
			{
				dgv->getRows()->Clear();
				this->FireLayerRemoved();
				this->AutoResizeColumns();
			}

			void LayersControl::btnRemove_Click(std::any sender, EventArgs *e)
			{
				if (dgv->getCurrentCell() != nullptr)
				{
					dgv->getRows()->RemoveAt(dgv->getCurrentCell()->RowIndex);
					this->FireLayerRemoved();
					this->AutoResizeColumns();
				}
			}

			std::wstring LayersControl::getSelectedFilename() const
			{
				if (dgv->getCurrentCell() != nullptr)
				{
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
					return dgv->getRows()[dgv->getCurrentCell()->RowIndex]->Tag->ToString();
				}
				else
				{
					return L"";
				}
			}

			void LayersControl::Dispose(bool disposing)
			{
				if (disposing && (components != nullptr))
				{
					delete components;
				}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//				base.Dispose(disposing);
			}

			void LayersControl::InitializeComponent()
			{
				this->components = new System::ComponentModel::Container();
				System::Windows::Forms::DataGridViewCellStyle *dataGridViewCellStyle1 = new System::Windows::Forms::DataGridViewCellStyle();
				this->toolTip1 = new System::Windows::Forms::ToolTip(this->components);
				this->btnClear = new System::Windows::Forms::Button();
				this->btnRemove = new System::Windows::Forms::Button();
				this->btnAdd = new System::Windows::Forms::Button();
				this->btnOpen = new System::Windows::Forms::Button();
				this->dgv = new MapWindow::Controls::General::DataGridViewMW();
				this->cmnCheck = new System::Windows::Forms::DataGridViewCheckBoxColumn();
				this->Column1 = new System::Windows::Forms::DataGridViewTextBoxColumn();
				this->cmnCustom = new System::Windows::Forms::DataGridViewTextBoxColumn();
				(static_cast<System::ComponentModel::ISupportInitialize*>(this->dgv))->BeginInit();
				this->SuspendLayout();
				// 
				// btnClear
				// 
				this->btnClear->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left)));
				this->btnClear->Image = MapWindow::Controls::Properties::Resources::getClose();
				this->btnClear->Location = System::Drawing::Point(135, 246);
				this->btnClear->Name = L"btnClear";
				this->btnClear->Size = System::Drawing::Size(38, 31);
				this->btnClear->TabIndex = 4;
				this->toolTip1->SetToolTip(this->btnClear, L"Remove all files");
				this->btnClear->UseVisualStyleBackColor = true;
				this->btnClear->Click += new System::EventHandler(this->btnClear_Click);
				// 
				// btnRemove
				// 
				this->btnRemove->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left)));
				this->btnRemove->Image = MapWindow::Controls::Properties::Resources::getMinus();
				this->btnRemove->Location = System::Drawing::Point(91, 246);
				this->btnRemove->Name = L"btnRemove";
				this->btnRemove->Size = System::Drawing::Size(38, 31);
				this->btnRemove->TabIndex = 3;
				this->toolTip1->SetToolTip(this->btnRemove, L"Remove file");
				this->btnRemove->UseVisualStyleBackColor = true;
				this->btnRemove->Click += new System::EventHandler(this->btnRemove_Click);
				// 
				// btnAdd
				// 
				this->btnAdd->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left)));
				this->btnAdd->Image = MapWindow::Controls::Properties::Resources::getPlus_orange();
				this->btnAdd->Location = System::Drawing::Point(47, 246);
				this->btnAdd->Name = L"btnAdd";
				this->btnAdd->Size = System::Drawing::Size(38, 31);
				this->btnAdd->TabIndex = 2;
				this->toolTip1->SetToolTip(this->btnAdd, L"Select files from project");
				this->btnAdd->UseVisualStyleBackColor = true;
				this->btnAdd->Click += new System::EventHandler(this->btnAdd_Click);
				// 
				// btnOpen
				// 
				this->btnOpen->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left)));
				this->btnOpen->Image = MapWindow::Controls::Properties::Resources::getFolder_orange();
				this->btnOpen->Location = System::Drawing::Point(3, 246);
				this->btnOpen->Name = L"btnOpen";
				this->btnOpen->Size = System::Drawing::Size(38, 31);
				this->btnOpen->TabIndex = 1;
				this->toolTip1->SetToolTip(this->btnOpen, L"Select files from open dialog");
				this->btnOpen->UseVisualStyleBackColor = true;
				this->btnOpen->Click += new System::EventHandler(this->btnOpen_Click);
				// 
				// dgv
				// 
				this->dgv->setAllowUserToAddRows(false);
				this->dgv->setAllowUserToDeleteRows(false);
				this->dgv->setAllowUserToResizeRows(false);
				this->dgv->setAnchor((static_cast<System::Windows::Forms::AnchorStyles>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom) | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right))));
				this->dgv->setBackgroundColor(System::Drawing::Color::White);
				this->dgv->setBorderStyle(System::Windows::Forms::BorderStyle::None);
				this->dgv->setColumnHeadersHeightSizeMode(System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize);
				this->dgv->getColumns()->AddRange({this->cmnCheck, this->Column1, this->cmnCustom});
				this->dgv->setLocation(System::Drawing::Point(0, 0));
				this->dgv->setName(L"dgv");
				this->dgv->setRowHeadersVisible(false);
				dataGridViewCellStyle1->SelectionBackColor = System::Drawing::Color::White;
				dataGridViewCellStyle1->SelectionForeColor = System::Drawing::Color::Black;
				this->dgv->setRowsDefaultCellStyle(dataGridViewCellStyle1);
				this->dgv->setSelectionMode(System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect);
				this->dgv->setShapefileDrawingColumn(-1);
				this->dgv->setSize(System::Drawing::Size(285, 240));
				this->dgv->setTabIndex(0);
				// 
				// cmnCheck
				// 
				this->cmnCheck->HeaderText = L"";
				this->cmnCheck->Name = L"cmnCheck";
				this->cmnCheck->Width = 30;
				// 
				// Column1
				// 
				this->Column1->HeaderText = L"Name";
				this->Column1->Name = L"Column1";
				this->Column1->ReadOnly = true;
				this->Column1->Width = 150;
				// 
				// cmnCustom
				// 
				this->cmnCustom->HeaderText = L"Custom";
				this->cmnCustom->Name = L"cmnCustom";
				this->cmnCustom->ReadOnly = true;
				// 
				// LayersControl
				// 
				this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
				this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
				this->Controls->Add(this->btnClear);
				this->Controls->Add(this->btnRemove);
				this->Controls->Add(this->btnAdd);
				this->Controls->Add(this->btnOpen);
				this->Controls->Add(this->dgv);
				this->MinimumSize = System::Drawing::Size(233, 262);
				this->Name = L"LayersControl";
				this->Size = System::Drawing::Size(285, 280);
				(static_cast<System::ComponentModel::ISupportInitialize*>(this->dgv))->EndInit();
				this->ResumeLayout(false);

			}
		}
	}
}
