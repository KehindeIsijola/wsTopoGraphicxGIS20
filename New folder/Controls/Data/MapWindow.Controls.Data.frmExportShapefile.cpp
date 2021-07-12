#include "MapWindow.Controls.Data.frmExportShapefile.h"
#include "../../MapWinInterfaces/Interfaces.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace Data
		{

			frmExportShapefile::frmExportShapefile(MapWindow::Interfaces::IMapWin *mapWin)
			{
				InitializeComponent();

				if (mapWin == nullptr)
				{
					throw ArgumentException("No refernce to MapWindow was passed");
				}

				m_mapWin = mapWin;

				IEnumerable<MapWindow::Interfaces::Layer*> *layers = m_mapWin->getLayers()->Where([&] (std::any layer)
				{
					return layer->LayerType == eLayerType::LineShapefile || layer->LayerType == eLayerType::PointShapefile || layer->LayerType == eLayerType::PolygonShapefile;
				});
				for (auto layer : layers)
				{
					ListViewItem *item = this->listView1->Items->Add(layer->Name);
					item->Tag = layer;
				}
			}

			void frmExportShapefile::btnBrowse_Click(std::any sender, EventArgs *e)
			{
				OpenFileDialog *dialog = new OpenFileDialog();
				dialog->Title = L"Select database to export shapefiles to:";
				dialog->Filter = std::wstring(L"All supported formats|*.db;*.db3;*.mdb|") +
								L"SQLite databases|*.db;*.db3|" +
								L"MS Access databases|*.mdb;*.accdb";
				dialog->Multiselect = false;
				if (dialog->ShowDialog() == System::Windows::Forms::DialogResult::OK)
				{
					this->txtFilename->Text = dialog->FileName;

					//switch (Path.GetExtension(this.txtFilename.Text).ToLower())
					//{
					//    case ".db":
					//    case ".db3":
					//        lblFormat.Text = "Format: SQLite";
					//        break;
					//    case ".mdb":
					//    case ".accdb":
					//        lblFormat.Text = "Foramt: MS Access";
					//        break;
					//    default:
					//        lblFormat.Text = "";
					//        break;
					//}
				}
				delete dialog;
			}

			void frmExportShapefile::btnTest_Click(std::any sender, EventArgs *e)
			{
				DbUtilities::TestConnection(this->txtFilename->Text, false);
			}

			void frmExportShapefile::chkSelectAll_CheckedChanged(std::any sender, EventArgs *e)
			{
				for (int i = 0; i < this->listView1->Items->Count; i++)
				{
					this->listView1->Items[i]->Checked = this->chkSelectAll->Checked;
				}
			}

			void frmExportShapefile::btnOk_Click(std::any sender, EventArgs *e)
			{
				IDataProvider *provider = DbUtilities::GetDataProvider(this->txtFilename->Text);
				if (provider == nullptr)
				{
					return;
				}

				IEnumerable<ListViewItem*> *items = this->listView1->Items->Cast<ListViewItem*>().Where([&] (std::any item)
				{
					item->Checked;
				});
				if (items->Count() == 0)
				{
					MessageBox::Show(L"No layers are selected.", m_mapWin->getApplicationInfo()->getApplicationName(), MessageBoxButtons::OK, MessageBoxIcon::Information);
				}
				else
				{
					ShapefileDataClient *client = new ShapefileDataClient(provider, this->txtFilename->Text, InitStringType::DatabaseName);
					client->Callback = dynamic_cast<MapWinGIS::ICallback*>(m_mapWin->getLayers());
					if (client->OpenConnection())
					{
						int percent, count, i;
						percent = count = i = 0;

						for (auto item : items)
						{
							if (items->Count() > 1)
							{
								int newPercent = FloatingPointToInteger::ToInt32(static_cast<double>(i) / static_cast<double>(items->Count() - 1) * 100.0);
								if (newPercent != percent)
								{
									(dynamic_cast<MapWinGIS::ICallback*>(m_mapWin->getLayers()))->Progress(L"", newPercent, L"Exporting shapes...");
									percent = newPercent;
								}
							}

							MapWindow::Interfaces::Layer *layer = dynamic_cast<MapWindow::Interfaces::Layer*>(item->Tag);
							MapWinGIS::Shapefile *sf = dynamic_cast<MapWinGIS::Shapefile*>(layer->GetObject());

							if (client->SaveShapefile(sf, layer->getName(), chkOverwrite->Checked))
							{
								count++;
								// TODO: log errors
							}
							i++;
						}

						// cleaning progress
						if (items->Count() > 1)
						{
							(dynamic_cast<MapWinGIS::ICallback*>(m_mapWin->getLayers()))->Progress(L"", 100, L"");
						}

						MessageBox::Show(L"Shapefiles exported: " + std::to_wstring(count), m_mapWin->getApplicationInfo()->getApplicationName(), MessageBoxButtons::OK, MessageBoxIcon::Information);
					}
				}
			}

			void frmExportShapefile::Dispose(bool disposing)
			{
				if (disposing && (components != nullptr))
				{
					delete components;
				}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//				base.Dispose(disposing);
			}

			void frmExportShapefile::InitializeComponent()
			{
				System::ComponentModel::ComponentResourceManager *resources = new System::ComponentModel::ComponentResourceManager(frmExportShapefile::typeid);
				this->listView1 = new System::Windows::Forms::ListView();
				this->columnHeader1 = new System::Windows::Forms::ColumnHeader();
				this->GroupBox3 = new System::Windows::Forms::GroupBox();
				this->btnTest = new System::Windows::Forms::Button();
				this->btnBrowse = new System::Windows::Forms::Button();
				this->txtFilename = new System::Windows::Forms::TextBox();
				this->groupBox1 = new System::Windows::Forms::GroupBox();
				this->btnOk = new System::Windows::Forms::Button();
				this->btnCancel = new System::Windows::Forms::Button();
				this->chkOverwrite = new System::Windows::Forms::CheckBox();
				this->chkSelectAll = new System::Windows::Forms::CheckBox();
				this->GroupBox3->SuspendLayout();
				this->groupBox1->SuspendLayout();
				this->SuspendLayout();
				// 
				// listView1
				// 
				this->listView1->Alignment = System::Windows::Forms::ListViewAlignment::Left;
				this->listView1->BorderStyle = System::Windows::Forms::BorderStyle::None;
				this->listView1->CheckBoxes = true;
				this->listView1->Columns->AddRange({this->columnHeader1});
				this->listView1->Dock = System::Windows::Forms::DockStyle::Fill;
				this->listView1->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 10.0F);
				this->listView1->FullRowSelect = true;
				this->listView1->GridLines = true;
				this->listView1->HeaderStyle = System::Windows::Forms::ColumnHeaderStyle::Nonclickable;
				this->listView1->Location = System::Drawing::Point(3, 16);
				this->listView1->MultiSelect = false;
				this->listView1->Name = L"listView1";
				this->listView1->Size = System::Drawing::Size(406, 150);
				this->listView1->TabIndex = 1;
				this->listView1->UseCompatibleStateImageBehavior = false;
				this->listView1->View = System::Windows::Forms::View::Details;
				// 
				// columnHeader1
				// 
				this->columnHeader1->Text = L"Select layers to export:";
				this->columnHeader1->Width = 375;
				// 
				// GroupBox3
				// 
				this->GroupBox3->Controls->Add(this->chkOverwrite);
				this->GroupBox3->Controls->Add(this->btnTest);
				this->GroupBox3->Controls->Add(this->btnBrowse);
				this->GroupBox3->Controls->Add(this->txtFilename);
				this->GroupBox3->Location = System::Drawing::Point(12, 12);
				this->GroupBox3->Name = L"GroupBox3";
				this->GroupBox3->Size = System::Drawing::Size(412, 100);
				this->GroupBox3->TabIndex = 34;
				this->GroupBox3->TabStop = false;
				this->GroupBox3->Text = L"Choose database";
				// 
				// btnTest
				// 
				this->btnTest->Location = System::Drawing::Point(282, 59);
				this->btnTest->Name = L"btnTest";
				this->btnTest->Size = System::Drawing::Size(109, 24);
				this->btnTest->TabIndex = 21;
				this->btnTest->Text = L"Test connection";
				this->btnTest->UseVisualStyleBackColor = true;
				this->btnTest->Click += new System::EventHandler(this->btnTest_Click);
				// 
				// btnBrowse
				// 
				this->btnBrowse->Image = (static_cast<System::Drawing::Image*>(resources->GetObject(L"btnBrowse.Image")));
				this->btnBrowse->ImeMode = System::Windows::Forms::ImeMode::NoControl;
				this->btnBrowse->Location = System::Drawing::Point(366, 29);
				this->btnBrowse->Name = L"btnBrowse";
				this->btnBrowse->Size = System::Drawing::Size(25, 24);
				this->btnBrowse->TabIndex = 20;
				this->btnBrowse->Click += new System::EventHandler(this->btnBrowse_Click);
				// 
				// txtFilename
				// 
				this->txtFilename->Location = System::Drawing::Point(18, 32);
				this->txtFilename->Name = L"txtFilename";
				this->txtFilename->ReadOnly = true;
				this->txtFilename->Size = System::Drawing::Size(342, 20);
				this->txtFilename->TabIndex = 16;
				// 
				// groupBox1
				// 
				this->groupBox1->Controls->Add(this->listView1);
				this->groupBox1->Location = System::Drawing::Point(12, 120);
				this->groupBox1->Name = L"groupBox1";
				this->groupBox1->Size = System::Drawing::Size(412, 169);
				this->groupBox1->TabIndex = 35;
				this->groupBox1->TabStop = false;
				// 
				// btnOk
				// 
				this->btnOk->Location = System::Drawing::Point(221, 295);
				this->btnOk->Name = L"btnOk";
				this->btnOk->Size = System::Drawing::Size(97, 28);
				this->btnOk->TabIndex = 36;
				this->btnOk->Text = L"Ok";
				this->btnOk->UseVisualStyleBackColor = true;
				this->btnOk->Click += new System::EventHandler(this->btnOk_Click);
				// 
				// btnCancel
				// 
				this->btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
				this->btnCancel->Location = System::Drawing::Point(324, 295);
				this->btnCancel->Name = L"btnCancel";
				this->btnCancel->Size = System::Drawing::Size(97, 28);
				this->btnCancel->TabIndex = 37;
				this->btnCancel->Text = L"Close";
				this->btnCancel->UseVisualStyleBackColor = true;
				// 
				// chkOverwrite
				// 
				this->chkOverwrite->AutoSize = true;
				this->chkOverwrite->Location = System::Drawing::Point(18, 64);
				this->chkOverwrite->Name = L"chkOverwrite";
				this->chkOverwrite->Size = System::Drawing::Size(97, 17);
				this->chkOverwrite->TabIndex = 38;
				this->chkOverwrite->Text = L"Overwrite table";
				this->chkOverwrite->UseVisualStyleBackColor = true;
				// 
				// chkSelectAll
				// 
				this->chkSelectAll->AutoSize = true;
				this->chkSelectAll->Location = System::Drawing::Point(15, 302);
				this->chkSelectAll->Name = L"chkSelectAll";
				this->chkSelectAll->Size = System::Drawing::Size(98, 17);
				this->chkSelectAll->TabIndex = 39;
				this->chkSelectAll->Text = L"Select all/none";
				this->chkSelectAll->UseVisualStyleBackColor = true;
				this->chkSelectAll->CheckedChanged += new System::EventHandler(this->chkSelectAll_CheckedChanged);
				// 
				// frmExportShapefile
				// 
				this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
				this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
				this->CancelButton = this->btnCancel;
				this->ClientSize = System::Drawing::Size(433, 331);
				this->Controls->Add(this->chkSelectAll);
				this->Controls->Add(this->btnCancel);
				this->Controls->Add(this->btnOk);
				this->Controls->Add(this->groupBox1);
				this->Controls->Add(this->GroupBox3);
				this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
				this->MaximizeBox = false;
				this->MinimizeBox = false;
				this->Name = L"frmExportShapefile";
				this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
				this->Text = L"Export shapefiles to database";
				this->GroupBox3->ResumeLayout(false);
				this->GroupBox3->PerformLayout();
				this->groupBox1->ResumeLayout(false);
				this->ResumeLayout(false);
				this->PerformLayout();

			}
		}
	}
}
