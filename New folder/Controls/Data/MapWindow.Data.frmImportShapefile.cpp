#include "MapWindow.Data.frmImportShapefile.h"
#include "../../MapWinInterfaces/Interfaces.h"
#include "DbUtilities.h"
#include "DataProvider.h"
#include "ShapefileDataClient.h"

namespace MapWindow
{
	namespace Data
	{

		frmImportShapefile::frmImportShapefile(MapWindow::Interfaces::IMapWin *mapWin)
		{
			InitializeComponent();

			if (mapWin == nullptr)
			{
				throw ArgumentException("No refernce to MapWindow was passed.");
			}

			m_mapWin = mapWin;

			// TODO: fill the list of tables

		}

		void frmImportShapefile::btnTest_Click(std::any sender, EventArgs *e)
		{
			DbUtilities::TestConnection(this->txtFilename->Text, false);
		}

		void frmImportShapefile::chkSelectAll_CheckedChanged(std::any sender, EventArgs *e)
		{
			for (int i = 0; i < this->listView1->Items->Count; i++)
			{
				this->listView1->Items[i]->Checked = this->chkSelectAll->Checked;
			}
		}

		void frmImportShapefile::btnBrowse_Click(std::any sender, EventArgs *e)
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

				//switch (System.IO.Path.GetExtension(this.txtFilename.Text).ToLower())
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

			this->RefreshTables();
		}

		void frmImportShapefile::RefreshTables()
		{
			this->listView1->Items->Clear();

			IDataProvider *provider = DbUtilities::GetDataProvider(this->txtFilename->Text);
			if (provider != nullptr)
			{
				DbConnection *connection = provider->CreateConnection(this->txtFilename->Text);
				connection->Open();
				try
				{
					List<TableInfo*> *list = DbUtilities::GetTableList(connection);
					for (auto tbl : list)
					{
						this->listView1->Items->Add(tbl->Name);
					}
				}
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to the exception 'finally' clause:
				finally
				{
					connection->Close();
				}
			}

		}

		void frmImportShapefile::btnOk_Click(std::any sender, EventArgs *e)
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
				client->setCallback(dynamic_cast<MapWinGIS::ICallback*>(m_mapWin->getLayers()));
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
								(dynamic_cast<MapWinGIS::ICallback*>(m_mapWin->getLayers()))->Progress(L"", newPercent, L"Importing shapefiles...");
								percent = newPercent;
							}
						}

						MapWinGIS::Shapefile *sf = client->LoadShapefile(item->Text, CommandType::TableDirect);
						if (sf != nullptr)
						{
							m_mapWin->getLayers()->StartAddingSession();
							m_mapWin->getLayers()->push_back(sf);
							m_mapWin->getLayers()->StopAddingSession();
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

					MessageBox::Show(L"Shapefiles imported: " + std::to_wstring(count), m_mapWin->getApplicationInfo()->getApplicationName(), MessageBoxButtons::OK, MessageBoxIcon::Information);
				}
			}
		}

		void frmImportShapefile::btnColumns_Click(std::any sender, EventArgs *e)
		{
			IDataProvider *provider = DbUtilities::GetDataProvider(this->txtFilename->Text);
			if (provider != nullptr)
			{
				DbConnection *connection = provider->CreateConnection(this->txtFilename->Text);
				connection->Open();
				try
				{
					System::Diagnostics::Debug::Print(L"List of tables:");
					List<std::wstring> *list = DbUtilities::GetTablesByField(connection, L"Geometry", L"blob");
					for (auto s : list)
					{
						System::Diagnostics::Debug::Print(s);
					}

					//if (listView1.SelectedIndices.Count > 0)
					//{
					//    bool exists = DbUtilities.ColumnExists(connection, listView1.SelectedItems[0].Text, "Geometry");
					//    MessageBox.Show("Geometry field exists: " +  exists.ToString());
					//}
				}
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to the exception 'finally' clause:
				finally
				{
					connection->Close();
				}
			}
		}

		void frmImportShapefile::Dispose(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void frmImportShapefile::InitializeComponent()
		{
			System::ComponentModel::ComponentResourceManager *resources = new System::ComponentModel::ComponentResourceManager(frmImportShapefile::typeid);
			this->btnCancel = new System::Windows::Forms::Button();
			this->GroupBox3 = new System::Windows::Forms::GroupBox();
			this->lblFormat = new System::Windows::Forms::Label();
			this->btnTest = new System::Windows::Forms::Button();
			this->btnBrowse = new System::Windows::Forms::Button();
			this->txtFilename = new System::Windows::Forms::TextBox();
			this->groupBox1 = new System::Windows::Forms::GroupBox();
			this->listView1 = new System::Windows::Forms::ListView();
			this->columnHeader1 = new System::Windows::Forms::ColumnHeader();
			this->chkSelectAll = new System::Windows::Forms::CheckBox();
			this->btnOk = new System::Windows::Forms::Button();
			this->GroupBox3->SuspendLayout();
			this->groupBox1->SuspendLayout();
			this->SuspendLayout();
			// 
			// btnCancel
			// 
			this->btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnCancel->Location = System::Drawing::Point(324, 296);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = System::Drawing::Size(97, 28);
			this->btnCancel->TabIndex = 43;
			this->btnCancel->Text = L"Close";
			this->btnCancel->UseVisualStyleBackColor = true;
			// 
			// GroupBox3
			// 
			this->GroupBox3->Controls->Add(this->lblFormat);
			this->GroupBox3->Controls->Add(this->btnTest);
			this->GroupBox3->Controls->Add(this->btnBrowse);
			this->GroupBox3->Controls->Add(this->txtFilename);
			this->GroupBox3->Location = System::Drawing::Point(12, 13);
			this->GroupBox3->Name = L"GroupBox3";
			this->GroupBox3->Size = System::Drawing::Size(412, 100);
			this->GroupBox3->TabIndex = 40;
			this->GroupBox3->TabStop = false;
			this->GroupBox3->Text = L"Choose database";
			// 
			// lblFormat
			// 
			this->lblFormat->AutoSize = true;
			this->lblFormat->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(204)));
			this->lblFormat->ForeColor = System::Drawing::Color::Green;
			this->lblFormat->Location = System::Drawing::Point(15, 65);
			this->lblFormat->Name = L"lblFormat";
			this->lblFormat->Size = System::Drawing::Size(0, 13);
			this->lblFormat->TabIndex = 22;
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
			this->groupBox1->Location = System::Drawing::Point(12, 121);
			this->groupBox1->Name = L"groupBox1";
			this->groupBox1->Size = System::Drawing::Size(412, 169);
			this->groupBox1->TabIndex = 44;
			this->groupBox1->TabStop = false;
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
			this->columnHeader1->Text = L"Select tables to import:";
			this->columnHeader1->Width = 375;
			// 
			// chkSelectAll
			// 
			this->chkSelectAll->AutoSize = true;
			this->chkSelectAll->Location = System::Drawing::Point(15, 303);
			this->chkSelectAll->Name = L"chkSelectAll";
			this->chkSelectAll->Size = System::Drawing::Size(98, 17);
			this->chkSelectAll->TabIndex = 45;
			this->chkSelectAll->Text = L"Select all/none";
			this->chkSelectAll->UseVisualStyleBackColor = true;
			this->chkSelectAll->CheckedChanged += new System::EventHandler(this->chkSelectAll_CheckedChanged);
			// 
			// btnOk
			// 
			this->btnOk->Location = System::Drawing::Point(221, 296);
			this->btnOk->Name = L"btnOk";
			this->btnOk->Size = System::Drawing::Size(97, 28);
			this->btnOk->TabIndex = 46;
			this->btnOk->Text = L"Ok";
			this->btnOk->UseVisualStyleBackColor = true;
			this->btnOk->Click += new System::EventHandler(this->btnOk_Click);
			// 
			// frmImportShapefile
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(431, 330);
			this->Controls->Add(this->btnOk);
			this->Controls->Add(this->chkSelectAll);
			this->Controls->Add(this->groupBox1);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->GroupBox3);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"frmImportShapefile";
			this->ShowInTaskbar = false;
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Import shapefile from the database";
			this->GroupBox3->ResumeLayout(false);
			this->GroupBox3->PerformLayout();
			this->groupBox1->ResumeLayout(false);
			this->ResumeLayout(false);
			this->PerformLayout();

		}
	}
}
