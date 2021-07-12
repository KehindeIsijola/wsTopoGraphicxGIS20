#include "MapWindow.Controls.Projections.frmProjectionProperties.h"
#include "../Classes/ProjectionDatabase.h"
#include "../Classes/ProjectionClasses.h"
#include "MapWindow.Controls.Projections.frmEnterProjection.h"
#include "../Controls/ProjectionMap.h"
#include "../Controls/ProjectionTextBox.h"
#include "../../Properties/Resources.Designer.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace Projections
		{

			frmProjectionProperties::frmProjectionProperties(CoordinateSystem *projection, ProjectionDatabase *database)
			{
				InitializeComponent();

				m_database = database;
				m_coordinateSystem = projection;

				listView1->MouseDoubleClick += [&] (std::any sender, MouseEventArgs *e)
				{
					this->EditProjection();
				};

				listView1->SelectedIndexChanged += new EventHandler(listView1_SelectedIndexChanged);

				btnEdit->Click += [&] (std::any sender, EventArgs *e)
				{
					this->EditProjection();
				};

				this->projectionMap1->LoadStateFromExeName(Application->ExecutablePath);
				this->projectionMap1->ShowVersionNumber = false;

				this->ShowProjection(projection);
			}

			frmProjectionProperties::frmProjectionProperties(MapWinGIS::GeoProjection *projection)
			{
				InitializeComponent();
				this->projectionMap1->Visible = false;
				this->linkLabel1->Visible = false;

				// dialects available for EPSG codes
				this->tabControl1->TabPages->RemoveAt(3);

				this->ShowProjection(projection);
			}

			void frmProjectionProperties::listView1_SelectedIndexChanged(std::any sender, EventArgs *e)
			{
				btnRemove->Enabled = listView1->SelectedItems->Count > 0;
				if (listView1->SelectedItems->Count > 0)
				{
					this->txtDialect->Text = listView1->SelectedItems[0].SubItems[2]->Text;
				}
				else
				{
					this->txtDialect->Text = L"";
				}
			}

			void frmProjectionProperties::ShowProjection(CoordinateSystem *projection)
			{
				if (projection == nullptr)
				{
					throw NullReferenceException("Geoprojection wasn't passed");
				}

				txtName->Text = projection->Name;
				txtCode->Text = std::to_wstring(projection->Code);

				m_proj = new MapWinGIS::GeoProjection();
				if (!m_proj->ImportFromEPSG(projection->Code))
				{
					// usupported projection
				}
				else
				{
					projectionTextBox1->ShowProjection(m_proj->ExportToWKT());

					projectionMap1->DrawCoordinateSystem(projection);
					projectionMap1->ZoomToCoordinateSystem(projection);

					txtProj4->Text = m_proj->ExportToProj4();

					txtAreaName->Text = projection->AreaName;
					txtRemarks->Text = projection->Remarks;
					txtScope->Text = projection->Scope;
				}

				// showing dialects
				if (m_coordinateSystem != nullptr)
				{
					m_database->ReadDialects(m_coordinateSystem);

					for (int i = 0; i < m_coordinateSystem->Dialects.size(); i++)
					{
						std::wstring s = m_coordinateSystem->Dialects[i];
						ListViewItem *item = this->listView1->Items->Add(std::to_wstring(i));
						this->UpdateDialectString(item, s);
					}
					m_index = m_coordinateSystem->Dialects.size();

					if (listView1->Items->Count > 0)
					{
						listView1->Items[0]->Selected = true;
					}
				}
			}

			void frmProjectionProperties::ShowProjection(MapWinGIS::GeoProjection *projection)
			{
				if (projection == nullptr)
				{
					throw NullReferenceException("Geoprojection wasn't passed");
				}

				m_proj = projection;

				txtName->Text = projection->Name == L"" ? L"None" : projection->Name;
				txtCode->Text = L"None";

				if (!projection->IsEmpty)
				{
					projectionTextBox1->ShowProjection(m_proj->ExportToWKT());
					txtProj4->Text = m_proj->ExportToProj4();

					txtAreaName->Text = L"Not defined";
					txtScope->Text = L"Not defined";
					txtRemarks->Text = L"Unrecognized projection";
				}
			}

			void frmProjectionProperties::tabControl1_SelectedIndexChanged(std::any sender, EventArgs *e)
			{
				projectionMap1->Visible = tabControl1->SelectedIndex == 1;
			}

			void frmProjectionProperties::tabControl1_SizeChanged(std::any sender, EventArgs *e)
			{
				for (auto page : tabControl1->TabPages)
				{
					page->Invalidate();
				}
				Application->DoEvents();
			}

			void frmProjectionProperties::ProjectionViewer_SizeChanged(std::any sender, EventArgs *e)
			{
				for (auto page : tabControl1->TabPages)
				{
					page->Invalidate();
				}
				tabControl1->Invalidate();
				Application->DoEvents();
			}

			void frmProjectionProperties::btnCopy_Click(std::any sender, EventArgs *e)
			{
				projectionTextBox1->SelectAll();
				projectionTextBox1->Copy();
				projectionTextBox1->setSelectionLength(0);
			}

			void frmProjectionProperties::linkLabel1_LinkClicked(std::any sender, System::Windows::Forms::LinkLabelLinkClickedEventArgs *e)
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

			void frmProjectionProperties::btnAdd_Click(std::any sender, EventArgs *e)
			{
				IEnumerable<std::wstring> *list = (static_cast<System::Collections::IEnumerable*>(listView1->Items))->Cast<ListViewItem*>()->Select([&] (std::any item)
				{
					item::SubItems[2]->Text;
				});
				frmEnterProjection *form = new frmEnterProjection(m_coordinateSystem, list, m_database);
				if (form->ShowDialog() == System::Windows::Forms::DialogResult::OK)
				{
					ListViewItem *item = this->listView1->Items->Add(std::to_wstring(m_index++));
					this->UpdateDialectString(item, form->textBox1->Text);
					item->Selected = true;
					m_dialectsChanged = true;
				}
			}

			void frmProjectionProperties::btnRemove_Click(std::any sender, EventArgs *e)
			{
				if (listView1->SelectedItems->Count > 0)
				{
					listView1->Items->Remove(listView1->SelectedItems[0]);
					m_dialectsChanged = true;
				}
			}

			void frmProjectionProperties::btnOk_Click(std::any sender, EventArgs *e)
			{
				if (m_coordinateSystem != nullptr && m_dialectsChanged)
				{
					m_coordinateSystem->Dialects.clear();
					for (auto item : this->listView1->Items)
					{
						m_coordinateSystem->Dialects.push_back(item->SubItems[2]->Text);
					}
					m_database->SaveDialects(m_coordinateSystem);
				}
			}

			void frmProjectionProperties::UpdateDialectString(ListViewItem *item, const std::wstring &projection)
			{
				MapWinGIS::GeoProjection *projTest = new GeoProjection();
				std::wstring projType = projTest->ImportFromProj4(projection) ? L"proj4" : L"WKT";
				projTest = nullptr;

				item->SubItems->Add(projType);
				item->SubItems->Add(projection);
			}

			void frmProjectionProperties::EditProjection()
			{
				if (listView1->SelectedItems->Count > 0)
				{
					std::wstring text = listView1->SelectedItems[0].SubItems[2]->Text;

					// building the list of available dialects
					List<std::wstring> *list = new List<std::wstring>();
					for (auto item : listView1->Items)
					{
						if (!item->Selected)
						{
							list->Add(item->SubItems[2]->Text);
						}
					}

					frmEnterProjection *form = new frmEnterProjection(m_coordinateSystem, list, m_database);
					form->textBox1->Text = text;
					if (form->ShowDialog() == System::Windows::Forms::DialogResult::OK)
					{
						listView1->SelectedItems[0].SubItems[2]->Text = form->textBox1->Text;
					}
				}
			}

			void frmProjectionProperties::Dispose(bool disposing)
			{
				if (disposing && (components != nullptr))
				{
					delete components;
				}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//				base.Dispose(disposing);
			}

			void frmProjectionProperties::InitializeComponent()
			{
				System::ComponentModel::ComponentResourceManager *resources = new System::ComponentModel::ComponentResourceManager(frmProjectionProperties::typeid);
				this->label1 = new System::Windows::Forms::Label();
				this->txtName = new System::Windows::Forms::TextBox();
				this->label3 = new System::Windows::Forms::Label();
				this->txtCode = new System::Windows::Forms::TextBox();
				this->linkLabel1 = new System::Windows::Forms::LinkLabel();
				this->tabControl1 = new System::Windows::Forms::TabControl();
				this->tabPage1 = new System::Windows::Forms::TabPage();
				this->label8 = new System::Windows::Forms::Label();
				this->txtProj4 = new System::Windows::Forms::TextBox();
				this->txtRemarks = new System::Windows::Forms::TextBox();
				this->label4 = new System::Windows::Forms::Label();
				this->label2 = new System::Windows::Forms::Label();
				this->txtScope = new System::Windows::Forms::TextBox();
				this->tabPage4 = new System::Windows::Forms::TabPage();
				this->label5 = new System::Windows::Forms::Label();
				this->txtAreaName = new System::Windows::Forms::TextBox();
				this->tabPage2 = new System::Windows::Forms::TabPage();
				this->groupBox1 = new System::Windows::Forms::GroupBox();
				this->btnCopy = new System::Windows::Forms::Button();
				this->tabPage3 = new System::Windows::Forms::TabPage();
				this->listView1 = new System::Windows::Forms::ListView();
				this->columnHeader2 = new System::Windows::Forms::ColumnHeader();
				this->columnHeader1 = new System::Windows::Forms::ColumnHeader();
				this->columnHeader3 = new System::Windows::Forms::ColumnHeader();
				this->label7 = new System::Windows::Forms::Label();
				this->label6 = new System::Windows::Forms::Label();
				this->txtDialect = new System::Windows::Forms::TextBox();
				this->btnEdit = new System::Windows::Forms::Button();
				this->btnRemove = new System::Windows::Forms::Button();
				this->btnAdd = new System::Windows::Forms::Button();
				this->btnOk = new System::Windows::Forms::Button();
				this->btnCancel = new System::Windows::Forms::Button();
				this->projectionMap1 = new MapWindow::Controls::Projections::ProjectionMap();
				this->projectionTextBox1 = new MapWindow::Controls::Projections::ProjectionTextBox();
				this->tabControl1->SuspendLayout();
				this->tabPage1->SuspendLayout();
				this->tabPage4->SuspendLayout();
				this->tabPage2->SuspendLayout();
				this->groupBox1->SuspendLayout();
				this->tabPage3->SuspendLayout();
				(static_cast<System::ComponentModel::ISupportInitialize*>(this->projectionMap1))->BeginInit();
				this->SuspendLayout();
				// 
				// label1
				// 
				this->label1->AutoSize = true;
				this->label1->Location = System::Drawing::Point(20, 27);
				this->label1->Name = L"label1";
				this->label1->Size = System::Drawing::Size(35, 13);
				this->label1->TabIndex = 23;
				this->label1->Text = L"Name";
				// 
				// txtName
				// 
				this->txtName->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
				this->txtName->Location = System::Drawing::Point(73, 24);
				this->txtName->Name = L"txtName";
				this->txtName->ReadOnly = true;
				this->txtName->Size = System::Drawing::Size(306, 20);
				this->txtName->TabIndex = 1;
				// 
				// label3
				// 
				this->label3->AutoSize = true;
				this->label3->Location = System::Drawing::Point(20, 68);
				this->label3->Name = L"label3";
				this->label3->Size = System::Drawing::Size(36, 13);
				this->label3->TabIndex = 3;
				this->label3->Text = L"EPSG";
				// 
				// txtCode
				// 
				this->txtCode->Location = System::Drawing::Point(73, 65);
				this->txtCode->Name = L"txtCode";
				this->txtCode->ReadOnly = true;
				this->txtCode->Size = System::Drawing::Size(73, 20);
				this->txtCode->TabIndex = 23;
				// 
				// linkLabel1
				// 
				this->linkLabel1->AutoSize = true;
				this->linkLabel1->Location = System::Drawing::Point(152, 68);
				this->linkLabel1->Name = L"linkLabel1";
				this->linkLabel1->Size = System::Drawing::Size(66, 13);
				this->linkLabel1->TabIndex = 5;
				this->linkLabel1->TabStop = true;
				this->linkLabel1->Text = L"See online...";
				this->linkLabel1->LinkClicked += new System::Windows::Forms::LinkLabelLinkClickedEventHandler(this->linkLabel1_LinkClicked);
				// 
				// tabControl1
				// 
				this->tabControl1->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom) | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
				this->tabControl1->Controls->Add(this->tabPage1);
				this->tabControl1->Controls->Add(this->tabPage4);
				this->tabControl1->Controls->Add(this->tabPage2);
				this->tabControl1->Controls->Add(this->tabPage3);
				this->tabControl1->Location = System::Drawing::Point(4, 4);
				this->tabControl1->Name = L"tabControl1";
				this->tabControl1->SelectedIndex = 0;
				this->tabControl1->Size = System::Drawing::Size(393, 442);
				this->tabControl1->TabIndex = 0;
				// 
				// tabPage1
				// 
				this->tabPage1->Controls->Add(this->label8);
				this->tabPage1->Controls->Add(this->txtProj4);
				this->tabPage1->Controls->Add(this->txtRemarks);
				this->tabPage1->Controls->Add(this->label4);
				this->tabPage1->Controls->Add(this->label2);
				this->tabPage1->Controls->Add(this->txtScope);
				this->tabPage1->Controls->Add(this->linkLabel1);
				this->tabPage1->Controls->Add(this->txtCode);
				this->tabPage1->Controls->Add(this->label3);
				this->tabPage1->Controls->Add(this->txtName);
				this->tabPage1->Controls->Add(this->label1);
				this->tabPage1->Location = System::Drawing::Point(4, 22);
				this->tabPage1->Name = L"tabPage1";
				this->tabPage1->Padding = System::Windows::Forms::Padding(3);
				this->tabPage1->Size = System::Drawing::Size(385, 416);
				this->tabPage1->TabIndex = 0;
				this->tabPage1->Text = L"Description";
				this->tabPage1->UseVisualStyleBackColor = true;
				// 
				// label8
				// 
				this->label8->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
				this->label8->AutoSize = true;
				this->label8->Location = System::Drawing::Point(23, 200);
				this->label8->Name = L"label8";
				this->label8->Size = System::Drawing::Size(34, 13);
				this->label8->TabIndex = 22;
				this->label8->Text = L"Proj 4";
				// 
				// txtProj4
				// 
				this->txtProj4->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
				this->txtProj4->Location = System::Drawing::Point(23, 216);
				this->txtProj4->Multiline = true;
				this->txtProj4->Name = L"txtProj4";
				this->txtProj4->ReadOnly = true;
				this->txtProj4->Size = System::Drawing::Size(356, 70);
				this->txtProj4->TabIndex = 15;
				// 
				// txtRemarks
				// 
				this->txtRemarks->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
				this->txtRemarks->Location = System::Drawing::Point(23, 318);
				this->txtRemarks->Multiline = true;
				this->txtRemarks->Name = L"txtRemarks";
				this->txtRemarks->ReadOnly = true;
				this->txtRemarks->Size = System::Drawing::Size(356, 62);
				this->txtRemarks->TabIndex = 16;
				// 
				// label4
				// 
				this->label4->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
				this->label4->AutoSize = true;
				this->label4->Location = System::Drawing::Point(20, 302);
				this->label4->Name = L"label4";
				this->label4->Size = System::Drawing::Size(49, 13);
				this->label4->TabIndex = 15;
				this->label4->Text = L"Remarks";
				// 
				// label2
				// 
				this->label2->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
				this->label2->AutoSize = true;
				this->label2->Location = System::Drawing::Point(20, 107);
				this->label2->Name = L"label2";
				this->label2->Size = System::Drawing::Size(38, 13);
				this->label2->TabIndex = 14;
				this->label2->Text = L"Scope";
				// 
				// txtScope
				// 
				this->txtScope->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
				this->txtScope->Location = System::Drawing::Point(23, 126);
				this->txtScope->Multiline = true;
				this->txtScope->Name = L"txtScope";
				this->txtScope->ReadOnly = true;
				this->txtScope->Size = System::Drawing::Size(356, 59);
				this->txtScope->TabIndex = 13;
				// 
				// tabPage4
				// 
				this->tabPage4->BackColor = System::Drawing::Color::White;
				this->tabPage4->Controls->Add(this->projectionMap1);
				this->tabPage4->Controls->Add(this->label5);
				this->tabPage4->Controls->Add(this->txtAreaName);
				this->tabPage4->Location = System::Drawing::Point(4, 22);
				this->tabPage4->Name = L"tabPage4";
				this->tabPage4->Size = System::Drawing::Size(385, 416);
				this->tabPage4->TabIndex = 3;
				this->tabPage4->Text = L"Area of Use";
				this->tabPage4->UseVisualStyleBackColor = true;
				// 
				// label5
				// 
				this->label5->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left)));
				this->label5->AutoSize = true;
				this->label5->Location = System::Drawing::Point(7, 290);
				this->label5->Name = L"label5";
				this->label5->Size = System::Drawing::Size(83, 13);
				this->label5->TabIndex = 18;
				this->label5->Text = L"Area description";
				// 
				// txtAreaName
				// 
				this->txtAreaName->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
				this->txtAreaName->Location = System::Drawing::Point(10, 312);
				this->txtAreaName->Multiline = true;
				this->txtAreaName->Name = L"txtAreaName";
				this->txtAreaName->ReadOnly = true;
				this->txtAreaName->Size = System::Drawing::Size(374, 85);
				this->txtAreaName->TabIndex = 17;
				// 
				// tabPage2
				// 
				this->tabPage2->Controls->Add(this->groupBox1);
				this->tabPage2->Controls->Add(this->btnCopy);
				this->tabPage2->Location = System::Drawing::Point(4, 22);
				this->tabPage2->Name = L"tabPage2";
				this->tabPage2->Padding = System::Windows::Forms::Padding(3);
				this->tabPage2->Size = System::Drawing::Size(385, 416);
				this->tabPage2->TabIndex = 1;
				this->tabPage2->Text = L"ESRI WKT";
				this->tabPage2->UseVisualStyleBackColor = true;
				// 
				// groupBox1
				// 
				this->groupBox1->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom) | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
				this->groupBox1->Controls->Add(this->projectionTextBox1);
				this->groupBox1->Location = System::Drawing::Point(9, 12);
				this->groupBox1->Name = L"groupBox1";
				this->groupBox1->Size = System::Drawing::Size(374, 363);
				this->groupBox1->TabIndex = 3;
				this->groupBox1->TabStop = false;
				this->groupBox1->Text = L"WKT string";
				// 
				// btnCopy
				// 
				this->btnCopy->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
				this->btnCopy->Location = System::Drawing::Point(265, 381);
				this->btnCopy->Name = L"btnCopy";
				this->btnCopy->Size = System::Drawing::Size(117, 26);
				this->btnCopy->TabIndex = 2;
				this->btnCopy->Text = L"Copy to Clipboard";
				this->btnCopy->UseVisualStyleBackColor = true;
				this->btnCopy->Click += new System::EventHandler(this->btnCopy_Click);
				// 
				// tabPage3
				// 
				this->tabPage3->Controls->Add(this->listView1);
				this->tabPage3->Controls->Add(this->label7);
				this->tabPage3->Controls->Add(this->label6);
				this->tabPage3->Controls->Add(this->txtDialect);
				this->tabPage3->Controls->Add(this->btnEdit);
				this->tabPage3->Controls->Add(this->btnRemove);
				this->tabPage3->Controls->Add(this->btnAdd);
				this->tabPage3->Location = System::Drawing::Point(4, 22);
				this->tabPage3->Name = L"tabPage3";
				this->tabPage3->Size = System::Drawing::Size(385, 416);
				this->tabPage3->TabIndex = 4;
				this->tabPage3->Text = L"Dialects";
				this->tabPage3->UseVisualStyleBackColor = true;
				// 
				// listView1
				// 
				this->listView1->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
				this->listView1->Columns->AddRange({this->columnHeader2, this->columnHeader1, this->columnHeader3});
				this->listView1->FullRowSelect = true;
				this->listView1->HideSelection = false;
				this->listView1->Location = System::Drawing::Point(19, 52);
				this->listView1->MultiSelect = false;
				this->listView1->Name = L"listView1";
				this->listView1->Scrollable = false;
				this->listView1->Size = System::Drawing::Size(312, 123);
				this->listView1->TabIndex = 8;
				this->listView1->UseCompatibleStateImageBehavior = false;
				this->listView1->View = System::Windows::Forms::View::Details;
				// 
				// columnHeader2
				// 
				this->columnHeader2->Text = L"#";
				this->columnHeader2->Width = 30;
				// 
				// columnHeader1
				// 
				this->columnHeader1->Text = L"Format";
				// 
				// columnHeader3
				// 
				this->columnHeader3->Text = L"String";
				this->columnHeader3->Width = 200;
				// 
				// label7
				// 
				this->label7->AutoSize = true;
				this->label7->Location = System::Drawing::Point(16, 196);
				this->label7->Name = L"label7";
				this->label7->Size = System::Drawing::Size(85, 13);
				this->label7->TabIndex = 6;
				this->label7->Text = L"Projection string:";
				// 
				// label6
				// 
				this->label6->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
				this->label6->Location = System::Drawing::Point(16, 19);
				this->label6->Name = L"label6";
				this->label6->Size = System::Drawing::Size(344, 30);
				this->label6->TabIndex = 4;
				this->label6->Text = std::wstring(L"Dialects are alternative formulations of the projection. Add to this list any WKT") +
					L" or proj4 strings that should be bound with current EPSG code:\r\n";
				// 
				// txtDialect
				// 
				this->txtDialect->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom) | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
				this->txtDialect->Location = System::Drawing::Point(19, 212);
				this->txtDialect->Multiline = true;
				this->txtDialect->Name = L"txtDialect";
				this->txtDialect->Size = System::Drawing::Size(312, 184);
				this->txtDialect->TabIndex = 1;
				// 
				// btnEdit
				// 
				this->btnEdit->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right)));
				this->btnEdit->Image = MapWindow::Controls::Properties::Resources::getPen();
				this->btnEdit->Location = System::Drawing::Point(337, 212);
				this->btnEdit->Name = L"btnEdit";
				this->btnEdit->Size = System::Drawing::Size(32, 32);
				this->btnEdit->TabIndex = 7;
				this->btnEdit->UseVisualStyleBackColor = true;
				// 
				// btnRemove
				// 
				this->btnRemove->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right)));
				this->btnRemove->Image = MapWindow::Controls::Properties::Resources::getMinus();
				this->btnRemove->Location = System::Drawing::Point(337, 90);
				this->btnRemove->Name = L"btnRemove";
				this->btnRemove->Size = System::Drawing::Size(32, 32);
				this->btnRemove->TabIndex = 3;
				this->btnRemove->UseVisualStyleBackColor = true;
				this->btnRemove->Click += new System::EventHandler(this->btnRemove_Click);
				// 
				// btnAdd
				// 
				this->btnAdd->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right)));
				this->btnAdd->Image = MapWindow::Controls::Properties::Resources::getPlus_orange();
				this->btnAdd->Location = System::Drawing::Point(337, 52);
				this->btnAdd->Name = L"btnAdd";
				this->btnAdd->Size = System::Drawing::Size(32, 32);
				this->btnAdd->TabIndex = 2;
				this->btnAdd->UseVisualStyleBackColor = true;
				this->btnAdd->Click += new System::EventHandler(this->btnAdd_Click);
				// 
				// btnOk
				// 
				this->btnOk->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
				this->btnOk->DialogResult = System::Windows::Forms::DialogResult::OK;
				this->btnOk->Location = System::Drawing::Point(199, 448);
				this->btnOk->Name = L"btnOk";
				this->btnOk->Size = System::Drawing::Size(95, 26);
				this->btnOk->TabIndex = 1;
				this->btnOk->Text = L"Ok";
				this->btnOk->UseVisualStyleBackColor = true;
				this->btnOk->Click += new System::EventHandler(this->btnOk_Click);
				// 
				// btnCancel
				// 
				this->btnCancel->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
				this->btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
				this->btnCancel->Location = System::Drawing::Point(300, 448);
				this->btnCancel->Name = L"btnCancel";
				this->btnCancel->Size = System::Drawing::Size(95, 26);
				this->btnCancel->TabIndex = 2;
				this->btnCancel->Text = L"Cancel";
				this->btnCancel->UseVisualStyleBackColor = true;
				// 
				// projectionMap1
				// 
				this->projectionMap1->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom) | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
				this->projectionMap1->Enabled = true;
				this->projectionMap1->Location = System::Drawing::Point(10, 15);
				this->projectionMap1->Name = L"projectionMap1";
				this->projectionMap1->OcxState = (static_cast<System::Windows::Forms::AxHost::State*>(resources->GetObject(L"projectionMap1.OcxState")));
				this->projectionMap1->Size = System::Drawing::Size(374, 268);
				this->projectionMap1->TabIndex = 20;
				// 
				// projectionTextBox1
				// 
				this->projectionTextBox1->setBorderStyle(System::Windows::Forms::BorderStyle::None);
				this->projectionTextBox1->setDock(System::Windows::Forms::DockStyle::Fill);
				System::Drawing::Font tempVar(L"Calibri", 11.0F);
				this->projectionTextBox1->setFont(&tempVar);
				this->projectionTextBox1->setLocation(System::Drawing::Point(3, 16));
				this->projectionTextBox1->setName(L"projectionTextBox1");
				this->projectionTextBox1->setSize(System::Drawing::Size(368, 344));
				this->projectionTextBox1->setTabIndex(0);
				this->projectionTextBox1->setText(L"");
				// 
				// frmProjectionProperties
				// 
				this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
				this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
				this->CancelButton = this->btnCancel;
				this->ClientSize = System::Drawing::Size(401, 479);
				this->Controls->Add(this->btnCancel);
				this->Controls->Add(this->btnOk);
				this->Controls->Add(this->tabControl1);
				this->MinimizeBox = false;
				this->MinimumSize = System::Drawing::Size(250, 405);
				this->Name = L"frmProjectionProperties";
				this->ShowInTaskbar = false;
				this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
				this->Text = L"Projection Properties";
				this->SizeChanged += new System::EventHandler(this->tabControl1_SizeChanged);
				this->tabControl1->ResumeLayout(false);
				this->tabPage1->ResumeLayout(false);
				this->tabPage1->PerformLayout();
				this->tabPage4->ResumeLayout(false);
				this->tabPage4->PerformLayout();
				this->tabPage2->ResumeLayout(false);
				this->groupBox1->ResumeLayout(false);
				this->tabPage3->ResumeLayout(false);
				this->tabPage3->PerformLayout();
				(static_cast<System::ComponentModel::ISupportInitialize*>(this->projectionMap1))->EndInit();
				this->ResumeLayout(false);

			}
		}
	}
}
