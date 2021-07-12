#include "MapWindow.Controls.Tiles.TilesForm.h"
#include "../../MapWinInterfaces/Interfaces.h"
#include "TileSettings.h"
#include "MapWindow.Controls.Tiles.CacheSizeControl.h"
#include "TabControlEx.h"
#include "../Properties/Resources.Designer.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace Tiles
		{

#if defined(OCX_VERSION49)
int TilesForm::tabIndex = 0;
#endif

#if defined(OCX_VERSION49)
			TilesForm::TilesForm(MapWindow::Interfaces::IMapWin *mapWin, Tiles *tiles)
			{
				InitializeComponent();

				this->btnChangeDiskLocation->Click += new System::EventHandler(this->btnChangeDiskLocation_Click);
				this->btnRunCaching->Click += new System::EventHandler(this->btnRunCaching_Click);
				this->chkServer->CheckedChanged += new System::EventHandler(this->chkServer_CheckedChanged);
				this->FormClosing += new System::Windows::Forms::FormClosingEventHandler(this->TilesForm_FormClosing);
				this->treeView1->NodeMouseDoubleClick += new System::Windows::Forms::TreeNodeMouseClickEventHandler(this->treeView1_NodeMouseDoubleClick);

				if (mapWin == nullptr)
				{
					throw ArgumentNullException("Reference to MapWindow wasn't passed");
				}

				this->tiles = tiles;
				this->mapWin = mapWin;
				TileSettings::FillProviderTree(this->treeView1, tiles->ProviderId);

				this->state = tiles->Serialize();

				this->cacheSizeControl1->Init(tiles, tkCacheType::RAM);
				this->cacheSizeControl2->Init(tiles, tkCacheType::Disk);

				std::wstring s = tiles->DiskCacheFilename;
				this->txtDiskCachePath->Text = s;

				this->chkServer->Checked = tiles->UseServer;
				this->chkVisible->Checked = tiles->Visible;

				if (tabIndex >= 0 && tabIndex < tabControl1->getTabPages()->Count)
				{
					this->tabControl1->setSelectedIndex(tabIndex);
				}
			}
#endif

#if defined(OCX_VERSION49)
			void TilesForm::FillTree()
			{
				this->treeView1->HideSelection = false;
				std::vector<std::wstring> names = Enum::GetNames(tkTileProvider::typeid);
				std::vector<tkTileProvider*> values = static_cast<std::vector<tkTileProvider*>>(Enum::GetValues(tkTileProvider::typeid));

				this->treeView1->Nodes->Clear();
				TreeNode *parent = new TreeNode(L"Providers");
				this->treeView1->Nodes->Add(parent);

				List<tkTileProvider*> *tempList = {tkTileProvider::ProviderNone};
				std::vector<std::wstring> groups = {L"OpenStreetMap", L"Bing", L"Google", L"Ovi", L"Yandex", L"Yahoo", L"Other"};
				for (auto s : groups)
				{
					IEnumerable<tkTileProvider*> *list = nullptr;
					if (s == L"Other")
					{
						list = values.Except(tempList);
						if (list->Count() == 0)
						{
							continue;
						}
					}
					else if (s == L"OpenStreetMap")
					{
						list = {tkTileProvider::OpenStreetMap, tkTileProvider::OpenCycleMap, tkTileProvider::OpenTransportMap};
						tempList->AddRange(list);
					}
					else
					{
						list = values.Where([&] (std::any item)
						{
							item.ToString()->StartsWith(s);
						});
						tempList->AddRange(list);
					}

					TreeNode *group = new TreeNode(s);
					group->Expand();
					parent->Nodes->Add(group);
					for (auto val : list)
					{
						TreeNode *node = new TreeNode();
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
						node->Text = val->ToString();
						node->Tag = val;
						group->Nodes->Add(node);
						if (val == this->tiles->Provider)
						{
							this->treeView1->SelectedNode = node;
						}
					}
				}
			}
#endif

#if defined(OCX_VERSION49)
			void TilesForm::treeView1_NodeMouseDoubleClick(std::any sender, TreeNodeMouseClickEventArgs *e)
			{
				if (e->Node != nullptr && e->Node->Tag != nullptr)
				{
					int id = static_cast<int>(e->Node->Tag);
					this->tiles->ProviderId = id;
				}
				this->DialogResult = System::Windows::Forms::DialogResult::OK;
			}
#endif

#if defined(OCX_VERSION49)
			void TilesForm::btnChangeDiskLocation_Click(std::any sender, EventArgs *e)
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
						tiles->DiskCacheFilename = dialog->FileName;
						this->cacheSizeControl2->UpdateState();
						this->txtDiskCachePath->Text = dialog->FileName;
						mapWin->getProject()->setModified(true);
					}
				}
				delete dialog;
			}
#endif

#if defined(OCX_VERSION49)
			void TilesForm::TilesForm_FormClosing(std::any sender, FormClosingEventArgs *e)
			{
				tabIndex = this->tabControl1->getSelectedIndex();
				TileSettings::SaveTreeState(this->treeView1);
				if (this->state != this->tiles->Serialize())
				{
					mapWin->getProject()->setModified(true);
				}
			}
#endif

#if defined(OCX_VERSION49)
			void TilesForm::chkServer_CheckedChanged(std::any sender, EventArgs *e)
			{
				tiles->UseServer = this->chkServer->Checked;
			}
#endif

#if defined(OCX_VERSION49)
			void TilesForm::btnRunCaching_Click(std::any sender, EventArgs *e)
			{
				std::wstring filename = Application->StartupPath + LR"(\TilesPrefetcher.exe)";
				if (!FileSystem::fileExists(filename))
				{
					MessageBox::Show(L"File is missing: " + filename);
				}
				else
				{
					AxMapWinGIS::AxMap *map = dynamic_cast<AxMapWinGIS::AxMap*>(mapWin->getGetOCX());
					Extents *ext = map->GeographicExtents;
					if (ext == nullptr)
					{
						MessageBox::Show(L"Geographic extents of the map aren't set.");
					}
					else
					{
						double xMin, xMax, yMin, yMax, zMin, zMax;
						ext->GetBounds(xMin, yMin, zMin, xMax, yMax, zMax);
						std::wstring s = std::wstring::Format(L"{0} {1} {2} {3} {4} {5}", yMin, yMax, xMin, xMax, tiles->ProviderId, tiles->DiskCacheFilename);
						Debug::Print(s);

						ProcessStartInfo *startInfo = new ProcessStartInfo();
						startInfo->FileName = filename;
						startInfo->Arguments = s;
						Process::Start(startInfo);
					}
				}
			}
#endif

#if defined(OCX_VERSION49)
			void TilesForm::chkVisible_CheckedChanged(std::any sender, EventArgs *e)
			{
				tiles->Visible = this->chkVisible->Checked;
				mapWin->getStatusBar()->Refresh();
			}
#endif

#if defined(OCX_VERSION49)
			void TilesForm::btnTestConnection_Click(std::any sender, EventArgs *e)
			{
				#if defined(OCX_VERSION49)
					this->Cursor = Cursors::WaitCursor;
					try
					{
						MessageBox::Show(L"Connection exists: " + tiles->CheckConnection(L"http://www.google.com"), L"MapWindow 4", MessageBoxButtons::OK, MessageBoxIcon::Information);
					}
					catch (const Exception &ex)
					{
					}
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to the exception 'finally' clause:
					finally
					{
						this->Cursor = Cursors::Default;
					}
				#endif
			}
#endif

			void TilesForm::Dispose(bool disposing)
			{
				if (disposing && (components != nullptr))
				{
					delete components;
				}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//				base.Dispose(disposing);
			}

			void TilesForm::InitializeComponent()
			{
				this->treeView1 = new System::Windows::Forms::TreeView();
				this->button1 = new System::Windows::Forms::Button();
				this->btnTestConnection = new System::Windows::Forms::Button();
				this->chkVisible = new System::Windows::Forms::CheckBox();
				this->btnRunCaching = new System::Windows::Forms::Button();
				this->chkServer = new System::Windows::Forms::CheckBox();
				this->panel2 = new System::Windows::Forms::Panel();
				this->btnChangeDiskLocation = new System::Windows::Forms::Button();
				this->label2 = new System::Windows::Forms::Label();
				this->txtDiskCachePath = new System::Windows::Forms::TextBox();
				this->cacheSizeControl2 = new MapWindow::Controls::Tiles::CacheSizeControl();
				this->cacheSizeControl1 = new MapWindow::Controls::Tiles::CacheSizeControl();
				this->tabControl1 = new MapWindow::Controls::Tiles::FixedTabControl();
				this->tabPage1 = new System::Windows::Forms::TabPage();
				this->tabPage2 = new System::Windows::Forms::TabPage();
				this->panel2->SuspendLayout();
				this->tabControl1->SuspendLayout();
				this->tabPage1->SuspendLayout();
				this->tabPage2->SuspendLayout();
				this->SuspendLayout();
				// 
				// treeView1
				// 
				this->treeView1->BorderStyle = System::Windows::Forms::BorderStyle::None;
				this->treeView1->Dock = System::Windows::Forms::DockStyle::Fill;
				this->treeView1->Location = System::Drawing::Point(3, 3);
				this->treeView1->Name = L"treeView1";
				this->treeView1->Size = System::Drawing::Size(265, 434);
				this->treeView1->TabIndex = 0;
				// 
				// button1
				// 
				this->button1->DialogResult = System::Windows::Forms::DialogResult::Cancel;
				this->button1->Location = System::Drawing::Point(159, 194);
				this->button1->Name = L"button1";
				this->button1->Size = System::Drawing::Size(66, 66);
				this->button1->TabIndex = 1;
				this->button1->Text = L"button1";
				this->button1->UseVisualStyleBackColor = true;
				// 
				// btnTestConnection
				// 
				this->btnTestConnection->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
				this->btnTestConnection->Location = System::Drawing::Point(159, 366);
				this->btnTestConnection->Name = L"btnTestConnection";
				this->btnTestConnection->Size = System::Drawing::Size(95, 35);
				this->btnTestConnection->TabIndex = 16;
				this->btnTestConnection->Text = L"Test connection...";
				this->btnTestConnection->UseVisualStyleBackColor = true;

				// 
				// chkVisible
				// 
				this->chkVisible->AutoSize = true;
				this->chkVisible->Location = System::Drawing::Point(19, 392);
				this->chkVisible->Name = L"chkVisible";
				this->chkVisible->Size = System::Drawing::Size(80, 17);
				this->chkVisible->TabIndex = 15;
				this->chkVisible->Text = L"Tiles visible";
				this->chkVisible->UseVisualStyleBackColor = true;

				// 
				// btnRunCaching
				// 
				this->btnRunCaching->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
				this->btnRunCaching->Location = System::Drawing::Point(159, 407);
				this->btnRunCaching->Name = L"btnRunCaching";
				this->btnRunCaching->Size = System::Drawing::Size(95, 25);
				this->btnRunCaching->TabIndex = 14;
				this->btnRunCaching->Text = L"Run caching...";
				this->btnRunCaching->UseVisualStyleBackColor = true;
				// 
				// chkServer
				// 
				this->chkServer->AutoSize = true;
				this->chkServer->Location = System::Drawing::Point(19, 366);
				this->chkServer->Name = L"chkServer";
				this->chkServer->Size = System::Drawing::Size(129, 17);
				this->chkServer->TabIndex = 13;
				this->chkServer->Text = L"Download form server";
				this->chkServer->UseVisualStyleBackColor = true;
				// 
				// panel2
				// 
				this->panel2->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
				this->panel2->Controls->Add(this->btnChangeDiskLocation);
				this->panel2->Controls->Add(this->label2);
				this->panel2->Controls->Add(this->txtDiskCachePath);
				this->panel2->Location = System::Drawing::Point(10, 264);
				this->panel2->Name = L"panel2";
				this->panel2->Size = System::Drawing::Size(250, 96);
				this->panel2->TabIndex = 12;
				// 
				// btnChangeDiskLocation
				// 
				this->btnChangeDiskLocation->Image = MapWindow::Controls::Properties::Resources::getfolder_open();
				this->btnChangeDiskLocation->Location = System::Drawing::Point(154, 57);
				this->btnChangeDiskLocation->Name = L"btnChangeDiskLocation";
				this->btnChangeDiskLocation->Size = System::Drawing::Size(81, 25);
				this->btnChangeDiskLocation->TabIndex = 11;
				this->btnChangeDiskLocation->Text = L"Change...";
				this->btnChangeDiskLocation->TextAlign = System::Drawing::ContentAlignment::MiddleRight;
				this->btnChangeDiskLocation->TextImageRelation = System::Windows::Forms::TextImageRelation::ImageBeforeText;
				this->btnChangeDiskLocation->UseVisualStyleBackColor = true;
				// 
				// label2
				// 
				this->label2->AutoSize = true;
				this->label2->Location = System::Drawing::Point(7, 15);
				this->label2->Name = L"label2";
				this->label2->Size = System::Drawing::Size(104, 13);
				this->label2->TabIndex = 10;
				this->label2->Text = L"Disk cache location:";
				// 
				// txtDiskCachePath
				// 
				this->txtDiskCachePath->Location = System::Drawing::Point(8, 31);
				this->txtDiskCachePath->Name = L"txtDiskCachePath";
				this->txtDiskCachePath->ReadOnly = true;
				this->txtDiskCachePath->Size = System::Drawing::Size(227, 20);
				this->txtDiskCachePath->TabIndex = 9;
				// 
				// cacheSizeControl2
				// 
				this->cacheSizeControl2->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
				this->cacheSizeControl2->Location = System::Drawing::Point(10, 137);
				this->cacheSizeControl2->Name = L"cacheSizeControl2";
				this->cacheSizeControl2->Size = System::Drawing::Size(250, 121);
				this->cacheSizeControl2->TabIndex = 8;
				// 
				// cacheSizeControl1
				// 
				this->cacheSizeControl1->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
				this->cacheSizeControl1->Location = System::Drawing::Point(10, 8);
				this->cacheSizeControl1->Name = L"cacheSizeControl1";
				this->cacheSizeControl1->Size = System::Drawing::Size(250, 123);
				this->cacheSizeControl1->TabIndex = 7;
				// 
				// tabControl1
				// 
				this->tabControl1->setAlignment(System::Windows::Forms::TabAlignment::Right);
				this->tabControl1->getControls()->Add(this->tabPage1);
				this->tabControl1->getControls()->Add(this->tabPage2);
				this->tabControl1->setDock(System::Windows::Forms::DockStyle::Fill);
				this->tabControl1->setLocation(System::Drawing::Point(0, 0));
				this->tabControl1->setMultiline(true);
				this->tabControl1->setName(L"tabControl1");
				this->tabControl1->setSelectedIndex(0);
				this->tabControl1->setSize(System::Drawing::Size(298, 448));
				this->tabControl1->setTabIndex(17);
				// 
				// tabPage1
				// 
				this->tabPage1->Controls->Add(this->treeView1);
				this->tabPage1->Location = System::Drawing::Point(4, 4);
				this->tabPage1->Name = L"tabPage1";
				this->tabPage1->Padding = System::Windows::Forms::Padding(3);
				this->tabPage1->Size = System::Drawing::Size(271, 440);
				this->tabPage1->TabIndex = 0;
				this->tabPage1->Text = L"Providers";
				this->tabPage1->UseVisualStyleBackColor = true;
				// 
				// tabPage2
				// 
				this->tabPage2->Controls->Add(this->btnTestConnection);
				this->tabPage2->Controls->Add(this->cacheSizeControl2);
				this->tabPage2->Controls->Add(this->chkVisible);
				this->tabPage2->Controls->Add(this->cacheSizeControl1);
				this->tabPage2->Controls->Add(this->panel2);
				this->tabPage2->Controls->Add(this->btnRunCaching);
				this->tabPage2->Controls->Add(this->chkServer);
				this->tabPage2->Location = System::Drawing::Point(4, 4);
				this->tabPage2->Name = L"tabPage2";
				this->tabPage2->Padding = System::Windows::Forms::Padding(3);
				this->tabPage2->Size = System::Drawing::Size(271, 440);
				this->tabPage2->TabIndex = 1;
				this->tabPage2->Text = L"Settings";
				this->tabPage2->UseVisualStyleBackColor = true;
				// 
				// TilesForm
				// 
				this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
				this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
				this->CancelButton = this->button1;
				this->ClientSize = System::Drawing::Size(298, 448);
				this->Controls->Add(this->tabControl1);
				this->Controls->Add(this->button1);
				this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
				this->MaximizeBox = false;
				this->MinimizeBox = false;
				this->Name = L"TilesForm";
				this->ShowInTaskbar = false;
				this->StartPosition = System::Windows::Forms::FormStartPosition::Manual;
				this->Text = L"Tiles setup";
				this->panel2->ResumeLayout(false);
				this->panel2->PerformLayout();
				this->tabControl1->ResumeLayout(false);
				this->tabPage1->ResumeLayout(false);
				this->tabPage2->ResumeLayout(false);
				this->tabPage2->PerformLayout();
				this->ResumeLayout(false);

			}
		}
	}
}
