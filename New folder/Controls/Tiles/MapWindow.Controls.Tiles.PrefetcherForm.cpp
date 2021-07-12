#include "MapWindow.Controls.Tiles.PrefetcherForm.h"
#include "TileSettings.h"
#include "MapWindow.Controls.Tiles.CachingProgressForm.h"
#include "MapWindow.Controls.Tiles.ChooseExtents.h"
#include "../Properties/Resources.Designer.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace Tiles
		{

#if defined(OCX_VERSION49)
			PrefetcherForm::PrefetcherForm(Extents *ext, int provider, const std::wstring &dbFilename)
			{
				InitializeComponent();

				this->btnChangeDiskLocation->Click += new System::EventHandler(this->btnChangeDiskLocation_Click);
				this->btnChoose->Click += new System::EventHandler(this->btnChoose_Click);
				this->chkSelectAll->CheckedChanged += new System::EventHandler(this->chkSelectAll_CheckedChanged_1);
				this->Ok->Click += new System::EventHandler(this->Ok_Click_1);
				this->FormClosing += new System::Windows::Forms::FormClosingEventHandler(this->PrefetcherForm_FormClosing);
				this->treeView1->AfterSelect += new System::Windows::Forms::TreeViewEventHandler(this->treeView1_AfterSelect);

				this->btnCancel->Click += new System::EventHandler(this->btnCancel_Click);
				//this.btnTestConnection.Click += new System.EventHandler(this.btnTestConnection_Click);
				//this.chkVisible.CheckedChanged += new System.EventHandler(this.chkVisible_CheckedChanged);

				this->tiles = new MapWinGIS::Tiles();
				tiles->AutodetectProxy();
				this->SetExtents(ext);
				delay(300);

				TileSettings::Read(tiles);
				TileSettings::FillProviderTree(this->treeView1, provider);

				if (dbFilename != L"")
				{
					this->tiles->DiskCacheFilename = dbFilename;
				}
				this->txtDatabase->Text = tiles->DiskCacheFilename;

				try
				{
					if (this->treeView1->SelectedNode == nullptr)
					{
						this->treeView1->SelectedNode = this->treeView1->Nodes[0].Nodes[0].Nodes[0];
					}
				}
				catch (const Exception &ex)
				{
				}
			}
#endif

#if defined(OCX_VERSION49)
			void PrefetcherForm::SetExtents(Extents *ext)
			{
				if (ext != nullptr)
				{
					double xMin, xMax, yMin, yMax, zMin, zMax;
					ext->GetBounds(xMin, yMin, zMin, xMax, yMax, zMax);

//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
					this->txtExtents->Text = std::wstring::Format(L"Lat: {0} to {1}; Lng: {2} to {3}", yMin.ToString(L"0.000"), yMax.ToString(L"0.000"), xMin.ToString(L"0.000"), xMax.ToString(L"0.000"));
					this->extents = ext;
				}
			}
#endif

#if defined(OCX_VERSION49)
			void PrefetcherForm::treeView1_AfterSelect(std::any sender, TreeViewEventArgs *e)
			{
				this->FillListView();
				this->UpdateTileCount();
			}
#endif

#if defined(OCX_VERSION49)
			void PrefetcherForm::FillListView()
			{
				this->listView1->Items->Clear();

				int provider = this->getSelectedProvider();
				if (provider != -1)
				{
					int index = tiles->Providers->get_IndexByProviderId(provider);
					int minZoom = tiles->Providers->get_minZoom(index);
					int maxZoom = tiles->Providers->get_maxZoom(index);

					if (this->extents != nullptr)
					{
						int number = 0;
						for (int zoom = static_cast<int>(minZoom); zoom <= maxZoom; zoom++)
						{
							Extents *ext = tiles->GetTilesIndices(this->extents, zoom, provider);
							if (ext != nullptr)
							{
								double xMin, xMax, yMin, yMax, zMin, zMax;
								ext->GetBounds(xMin, yMin, zMin, xMax, yMax, zMax);

								int count = static_cast<int>((xMax - xMin + 1) * (yMax - yMin + 1));

								if (count > 1)
								{
									ListViewItem *item = this->listView1->Items->Add(L"");
									item->Checked = false;
									item->SubItems->Add(std::to_wstring(zoom));
									item->SubItems->Add(std::to_wstring(count));
									item->SubItems->Add(L""); // number of tiles already in the database
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
									item->SubItems->Add((count * 0.02).ToString(L"0.00"));
									item->SubItems->Add(L"");
								}
								number = count;
							}
						}
					}
				}
			}
#endif

#if defined(OCX_VERSION49)
			void PrefetcherForm::UpdateTileCount()
			{
				if (extents != nullptr)
				{
					int provider = this->getSelectedProvider();

					if (!this->MoveFirst())
					{
						return;
					}

					do
					{
						int zoom = this->GetRowZoom();
						Extents *ext = this->tiles->GetTilesIndices(this->extents, zoom, provider);

						if (ext != nullptr)
						{
							double xMin, xMax, yMin, yMax, zMin, zMax;
							ext->GetBounds(xMin, yMin, zMin, xMax, yMax, zMax);
							int count = tiles->get_DiskCacheCount(this->getSelectedProvider(), zoom, static_cast<int>(xMin), static_cast<int>(xMax), static_cast<int>(yMin), static_cast<int>(yMax));
							this->SetRowCount(count);
						}
						else
						{
							this->SetRowCount(0);
						}
					} while (this->MoveToNextRow());
				}
			}
#endif

#if defined(OCX_VERSION49)
			void PrefetcherForm::Ok_Click_1(std::any sender, EventArgs *e)
			{
				int provider = this->getSelectedProvider();
				CachingProgressForm *form = new CachingProgressForm(this);
				this->tiles->GlobalCallback = form;
				form->ShowDialog(this);
				delete form;
				this->UpdateTileCount();
			}
#endif

#if defined(OCX_VERSION49)
			bool PrefetcherForm::RowChecked()
			{
				return this->listView1->Items[row]->Checked;
			}
#endif

#if defined(OCX_VERSION49)
			int PrefetcherForm::GetRowZoom()
			{
				return std::stoi(this->listView1->Items[row]->SubItems[1]->Text);
			}
#endif

#if defined(OCX_VERSION49)
			bool PrefetcherForm::MoveToNextRow()
			{
				row++;
				return this->HasRow();
			}
#endif

#if defined(OCX_VERSION49)
			bool PrefetcherForm::MoveFirst()
			{
				row = 0;
				return this->listView1->Items->Count > 0;
			}
#endif

#if defined(OCX_VERSION49)
			bool PrefetcherForm::HasRow()
			{
				return row >= 0 && row < this->listView1->Items->Count;
			}
#endif

#if defined(OCX_VERSION49)
			void PrefetcherForm::SetRowStatus(const std::wstring &s)
			{
				if (this->InvokeRequired)
				{
					SetTextDelegate del = [&] (std::wstring s) {SetRowStatus(s);};
					this->Invoke(del, std::vector<std::any> {s});
				}
				else
				{
					this->listView1->Items[row]->SubItems[5]->Text = s;
				}
			}
#endif

#if defined(OCX_VERSION49)
			void PrefetcherForm::SetRowCount(int count)
			{
				if (this->InvokeRequired)
				{
					SetTextDelegate del = [&] (std::wstring s) {SetRowStatus(s);};
					this->Invoke(del, std::vector<std::any> {count});
				}
				else
				{
					this->listView1->Items[row]->SubItems[3]->Text = std::to_wstring(count);
				}
			}
#endif

#if defined(OCX_VERSION49)
			int PrefetcherForm::getSelectedProvider() const
			{
				if (this->treeView1->SelectedNode != nullptr && this->treeView1->SelectedNode->Tag != nullptr)
				{
					return static_cast<int>(this->treeView1->SelectedNode->Tag);
				}
				else
				{
					return -1;
				}
			}
#endif

#if defined(OCX_VERSION49)
			void PrefetcherForm::PrefetcherForm_FormClosing(std::any sender, FormClosingEventArgs *e)
			{
				TileSettings::SaveTreeState(this->treeView1);
			}
#endif

#if defined(OCX_VERSION49)
			void PrefetcherForm::chkSelectAll_CheckedChanged_1(std::any sender, EventArgs *e)
			{
				for (int i = 0; i < this->listView1->Items->Count; i++)
				{
					this->listView1->Items[i]->Checked = this->chkSelectAll->Checked;
				}
			}
#endif

#if defined(OCX_VERSION49)
			void PrefetcherForm::btnChoose_Click(std::any sender, EventArgs *e)
			{
				ChooseExtents *form = new ChooseExtents(this->extents);
				if (form->ShowDialog(this) == System::Windows::Forms::DialogResult::OK)
				{
					this->SetExtents(form->GetExtents());
				}
				delete form;
			}
#endif

#if defined(OCX_VERSION49)
			void PrefetcherForm::btnChangeDiskLocation_Click(std::any sender, EventArgs *e)
			{
				SaveFileDialog *dialog = new SaveFileDialog();
				dialog->Filter = L"SQLite database (*.db3)|*.db3";
				std::wstring filename = tiles->DiskCacheFilename;
				dialog->InitialDirectory = FileSystem::getDirectoryName(tiles->DiskCacheFilename);
				dialog->OverwritePrompt = false;
				if (dialog->ShowDialog() == System::Windows::Forms::DialogResult::OK)
				{
					if (StringHelper::toLower(filename) != dialog->FileName->ToLower())
					{
						this->tiles->DiskCacheFilename = dialog->FileName;
						this->txtDatabase->Text = dialog->FileName;
					}
				}
				delete dialog;
			}
#endif

#if defined(OCX_VERSION49)
			void PrefetcherForm::btnCancel_Click(std::any sender, EventArgs *e)
			{
				this->Close();
			}
#endif

			void PrefetcherForm::Dispose(bool disposing)
			{
			   if (disposing && (components != nullptr))
			   {
				  delete components;
			   }
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			   base.Dispose(disposing);
			}

			void PrefetcherForm::InitializeComponent()
			{
				this->listView1 = new System::Windows::Forms::ListView();
				System::Windows::Forms::ColumnHeader tempVar();
				this->columnHeader1 = (static_cast<System::Windows::Forms::ColumnHeader*>(&tempVar));
				System::Windows::Forms::ColumnHeader tempVar2();
				this->columnHeader5 = (static_cast<System::Windows::Forms::ColumnHeader*>(&tempVar2));
				System::Windows::Forms::ColumnHeader tempVar3();
				this->columnHeader6 = (static_cast<System::Windows::Forms::ColumnHeader*>(&tempVar3));
				System::Windows::Forms::ColumnHeader tempVar4();
				this->columnHeader3 = (static_cast<System::Windows::Forms::ColumnHeader*>(&tempVar4));
				System::Windows::Forms::ColumnHeader tempVar5();
				this->columnHeader7 = (static_cast<System::Windows::Forms::ColumnHeader*>(&tempVar5));
				System::Windows::Forms::ColumnHeader tempVar6();
				this->columnHeader2 = (static_cast<System::Windows::Forms::ColumnHeader*>(&tempVar6));
				this->Ok = new System::Windows::Forms::Button();
				this->btnCancel = new System::Windows::Forms::Button();
				this->label3 = new System::Windows::Forms::Label();
				this->chkSelectAll = new System::Windows::Forms::CheckBox();
				this->treeView1 = new System::Windows::Forms::TreeView();
				this->txtExtents = new System::Windows::Forms::TextBox();
				this->label1 = new System::Windows::Forms::Label();
				this->txtDatabase = new System::Windows::Forms::TextBox();
				this->btnChangeDiskLocation = new System::Windows::Forms::Button();
				this->btnChoose = new System::Windows::Forms::Button();
				this->lblStatus = new System::Windows::Forms::Label();
				this->SuspendLayout();
				// 
				// listView1
				// 
				this->listView1->CheckBoxes = true;
				this->listView1->Columns->AddRange({this->columnHeader1, this->columnHeader5, this->columnHeader6, this->columnHeader3, this->columnHeader7, this->columnHeader2});
				this->listView1->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 10.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(204)));
				this->listView1->FullRowSelect = true;
				this->listView1->GridLines = true;
				this->listView1->HeaderStyle = System::Windows::Forms::ColumnHeaderStyle::Nonclickable;
				this->listView1->HideSelection = false;
				this->listView1->Location = System::Drawing::Point(254, 105);
				this->listView1->Name = L"listView1";
				this->listView1->Size = System::Drawing::Size(409, 301);
				this->listView1->TabIndex = 3;
				this->listView1->UseCompatibleStateImageBehavior = false;
				this->listView1->View = System::Windows::Forms::View::Details;
				// 
				// columnHeader1
				// 
				this->columnHeader1->Text = L"";
				this->columnHeader1->Width = 40;
				// 
				// columnHeader5
				// 
				this->columnHeader5->Text = L"Scale";
				this->columnHeader5->Width = 50;
				// 
				// columnHeader6
				// 
				this->columnHeader6->Text = L"Tiles count";
				this->columnHeader6->Width = 80;
				// 
				// columnHeader3
				// 
				this->columnHeader3->Text = L"Loaded";
				// 
				// columnHeader7
				// 
				this->columnHeader7->Text = L"Size, MB";
				this->columnHeader7->Width = 70;
				// 
				// columnHeader2
				// 
				this->columnHeader2->Text = L"Status";
				this->columnHeader2->Width = 70;
				// 
				// Ok
				// 
				this->Ok->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 10.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(204)));
				this->Ok->Location = System::Drawing::Point(481, 412);
				this->Ok->Name = L"Ok";
				this->Ok->Size = System::Drawing::Size(88, 28);
				this->Ok->TabIndex = 4;
				this->Ok->Text = L"Start";
				this->Ok->UseVisualStyleBackColor = true;
				// 
				// btnCancel
				// 
				this->btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
				this->btnCancel->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 10.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(204)));
				this->btnCancel->Location = System::Drawing::Point(575, 412);
				this->btnCancel->Name = L"btnCancel";
				this->btnCancel->Size = System::Drawing::Size(88, 28);
				this->btnCancel->TabIndex = 5;
				this->btnCancel->Text = L"Close";
				this->btnCancel->UseVisualStyleBackColor = true;

				// 
				// label3
				// 
				this->label3->AutoSize = true;
				this->label3->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 10.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(204)));
				this->label3->Location = System::Drawing::Point(254, 7);
				this->label3->Name = L"label3";
				this->label3->Size = System::Drawing::Size(58, 17);
				this->label3->TabIndex = 8;
				this->label3->Text = L"Extents:";
				// 
				// chkSelectAll
				// 
				this->chkSelectAll->AutoSize = true;
				this->chkSelectAll->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 8.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(204)));
				this->chkSelectAll->Location = System::Drawing::Point(254, 412);
				this->chkSelectAll->Name = L"chkSelectAll";
				this->chkSelectAll->Size = System::Drawing::Size(98, 17);
				this->chkSelectAll->TabIndex = 11;
				this->chkSelectAll->Text = L"Select all/none";
				this->chkSelectAll->UseVisualStyleBackColor = true;
				// 
				// treeView1
				// 
				this->treeView1->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 10.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(204)));
				this->treeView1->HideSelection = false;
				this->treeView1->Location = System::Drawing::Point(11, 7);
				this->treeView1->Name = L"treeView1";
				this->treeView1->Size = System::Drawing::Size(237, 399);
				this->treeView1->TabIndex = 12;
				// 
				// txtExtents
				// 
				this->txtExtents->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 10.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(204)));
				this->txtExtents->Location = System::Drawing::Point(257, 27);
				this->txtExtents->Name = L"txtExtents";
				this->txtExtents->ReadOnly = true;
				this->txtExtents->Size = System::Drawing::Size(319, 23);
				this->txtExtents->TabIndex = 13;
				// 
				// label1
				// 
				this->label1->AutoSize = true;
				this->label1->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 10.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(204)));
				this->label1->Location = System::Drawing::Point(254, 54);
				this->label1->Name = L"label1";
				this->label1->Size = System::Drawing::Size(73, 17);
				this->label1->TabIndex = 15;
				this->label1->Text = L"Database:";
				// 
				// txtDatabase
				// 
				this->txtDatabase->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 10.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(204)));
				this->txtDatabase->Location = System::Drawing::Point(257, 74);
				this->txtDatabase->Name = L"txtDatabase";
				this->txtDatabase->ReadOnly = true;
				this->txtDatabase->Size = System::Drawing::Size(319, 23);
				this->txtDatabase->TabIndex = 16;
				// 
				// btnChangeDiskLocation
				// 
				this->btnChangeDiskLocation->Image = MapWindow::Controls::Properties::Resources::getfolder_open();
				this->btnChangeDiskLocation->Location = System::Drawing::Point(582, 74);
				this->btnChangeDiskLocation->Name = L"btnChangeDiskLocation";
				this->btnChangeDiskLocation->Size = System::Drawing::Size(81, 25);
				this->btnChangeDiskLocation->TabIndex = 18;
				this->btnChangeDiskLocation->Text = L"Choose";
				this->btnChangeDiskLocation->TextAlign = System::Drawing::ContentAlignment::MiddleRight;
				this->btnChangeDiskLocation->TextImageRelation = System::Windows::Forms::TextImageRelation::ImageBeforeText;
				this->btnChangeDiskLocation->UseVisualStyleBackColor = true;
				// 
				// btnChoose
				// 
				this->btnChoose->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 8.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(204)));
				this->btnChoose->Image = MapWindow::Controls::Properties::Resources::getglobe();
				this->btnChoose->Location = System::Drawing::Point(582, 24);
				this->btnChoose->Name = L"btnChoose";
				this->btnChoose->Size = System::Drawing::Size(81, 26);
				this->btnChoose->TabIndex = 14;
				this->btnChoose->Text = L"Choose";
				this->btnChoose->TextImageRelation = System::Windows::Forms::TextImageRelation::ImageBeforeText;
				this->btnChoose->UseVisualStyleBackColor = true;
				// 
				// lblStatus
				// 
				this->lblStatus->AutoSize = true;
				this->lblStatus->Location = System::Drawing::Point(17, 417);
				this->lblStatus->Name = L"lblStatus";
				this->lblStatus->Size = System::Drawing::Size(0, 13);
				this->lblStatus->TabIndex = 19;
				// 
				// PrefetcherForm
				// 
				this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
				this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
				this->BackColor = System::Drawing::SystemColors::Control;
				this->ClientSize = System::Drawing::Size(673, 447);
				this->Controls->Add(this->lblStatus);
				this->Controls->Add(this->btnChangeDiskLocation);
				this->Controls->Add(this->txtDatabase);
				this->Controls->Add(this->label1);
				this->Controls->Add(this->btnChoose);
				this->Controls->Add(this->txtExtents);
				this->Controls->Add(this->treeView1);
				this->Controls->Add(this->chkSelectAll);
				this->Controls->Add(this->label3);
				this->Controls->Add(this->btnCancel);
				this->Controls->Add(this->Ok);
				this->Controls->Add(this->listView1);
				this->DoubleBuffered = true;
				this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
				this->KeyPreview = true;
				this->MaximizeBox = false;
				this->MinimizeBox = false;
				this->Name = L"PrefetcherForm";
				this->Padding = System::Windows::Forms::Padding(4);
				this->ShowIcon = false;
				this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
				this->Text = L"Tiles prefetcher";
				this->ResumeLayout(false);
				this->PerformLayout();

			}
		}
	}
}
