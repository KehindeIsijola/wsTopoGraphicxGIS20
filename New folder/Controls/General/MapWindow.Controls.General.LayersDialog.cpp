#include "MapWindow.Controls.General.LayersDialog.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace General
		{

			LayersDialog::LayersDialog(MapWindow::Interfaces::IMapWin *mapWin, std::vector<MapWindow::Interfaces::eLayerType> &layerTypes) : LayersDialog(mapWin, layerTypes, nullptr)
			{
			}

			LayersDialog::LayersDialog(MapWindow::Interfaces::IMapWin *mapWin, std::vector<MapWindow::Interfaces::eLayerType> &layerTypes, IEnumerable<std::wstring> *selection)
			{
				InitializeComponent();
				if (mapWin == nullptr)
				{
					throw NullReferenceException();
				}

				m_mapWin = mapWin;

				this->listView1->Items->Clear();
				for (auto layer : mapWin->getLayers())
				{
					for (auto type : layerTypes)
					{
						if (layer->LayerType == type)
						{
							ListViewItem *item = new ListViewItem(layer->Name);
							item->Tag = layer;

							if (selection != nullptr && selection->Contains(layer->FileName))
							{
								item->Checked = true;
							}

							listView1->Items->Add(item);
							break;
						}
					}
				}
			}

			void LayersDialog::checkBox1_CheckedChanged(std::any sender, EventArgs *e)
			{
				for (auto item : listView1->Items)
				{
					item->Checked = checkBox1->Checked;
				}
			}

			IList<Layer*> *LayersDialog::getSelectedLayers() const
			{
				IEnumerable<ListViewItem*> *items = listView1->Items->Cast<ListViewItem*>().Where([&] (std::any item)
				{
					item->Checked;
				});
				if (items->Count() > 0)
				{
					List<Layer*> *list = new List<Layer*>();
					for (auto item : items)
					{
						list->Add(static_cast<Layer*>(item->Tag));
					}
					return list;
				}
				else
				{
					return nullptr;
				}
			}

			IList<Layer*> *LayersDialog::getNonSelectedLayers() const
			{
				IEnumerable<ListViewItem*> *items = listView1->Items->Cast<ListViewItem*>().Where([&] (std::any item)
				{
					!item->Checked;
				});
				if (items->Count() > 0)
				{
					List<Layer*> *list = new List<Layer*>();
					for (auto item : items)
					{
						list->Add(static_cast<Layer*>(item->Tag));
					}
					return list;
				}
				else
				{
					return nullptr;
				}
			}

			void LayersDialog::btnOk_Click(std::any sender, EventArgs *e)
			{
				//if (listView1.Items.Cast<ListViewItem>().Where(item => item.Checked).Count() == 0)
				//{
				//    MessageBox.Show("No layers were selected", m_mapWin.ApplicationInfo.ApplicationName,
				//                     MessageBoxButtons.OK, MessageBoxIcon.Information);
				//    this.DialogResult = DialogResult.None;
				//}
			}

			void LayersDialog::Dispose(bool disposing)
			{
				if (disposing && (components != nullptr))
				{
					delete components;
				}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//				base.Dispose(disposing);
			}

			void LayersDialog::InitializeComponent()
			{
				System::Windows::Forms::ListViewItem *listViewItem1 = new System::Windows::Forms::ListViewItem(L"sdfsdf");
				System::Windows::Forms::ListViewItem *listViewItem2 = new System::Windows::Forms::ListViewItem(L"fsdfsdf");
				this->listView1 = new System::Windows::Forms::ListView();
				this->columnHeader1 = new System::Windows::Forms::ColumnHeader();
				this->checkBox1 = new System::Windows::Forms::CheckBox();
				this->btnOk = new System::Windows::Forms::Button();
				this->btnCancel = new System::Windows::Forms::Button();
				this->SuspendLayout();
				// 
				// listView1
				// 
				this->listView1->Alignment = System::Windows::Forms::ListViewAlignment::Left;
				this->listView1->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom) | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
				this->listView1->BorderStyle = System::Windows::Forms::BorderStyle::None;
				this->listView1->CheckBoxes = true;
				this->listView1->Columns->AddRange({this->columnHeader1});
				this->listView1->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 10.0F);
				this->listView1->FullRowSelect = true;
				this->listView1->GridLines = true;
				this->listView1->HeaderStyle = System::Windows::Forms::ColumnHeaderStyle::Nonclickable;
				listViewItem1->Checked = true;
				listViewItem1->StateImageIndex = 1;
				listViewItem2->IndentCount = 10;
				listViewItem2->StateImageIndex = 0;
				this->listView1->Items->AddRange({listViewItem1, listViewItem2});
				this->listView1->Location = System::Drawing::Point(3, 3);
				this->listView1->MultiSelect = false;
				this->listView1->Name = L"listView1";
				this->listView1->Size = System::Drawing::Size(316, 267);
				this->listView1->TabIndex = 0;
				this->listView1->UseCompatibleStateImageBehavior = false;
				this->listView1->View = System::Windows::Forms::View::Details;
				// 
				// columnHeader1
				// 
				this->columnHeader1->Text = L"Project layers:";
				this->columnHeader1->Width = 306;
				// 
				// checkBox1
				// 
				this->checkBox1->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left)));
				this->checkBox1->AutoSize = true;
				this->checkBox1->Location = System::Drawing::Point(12, 282);
				this->checkBox1->Name = L"checkBox1";
				this->checkBox1->Size = System::Drawing::Size(98, 17);
				this->checkBox1->TabIndex = 2;
				this->checkBox1->Text = L"Select all/none";
				this->checkBox1->UseVisualStyleBackColor = true;
				this->checkBox1->CheckedChanged += new System::EventHandler(this->checkBox1_CheckedChanged);
				// 
				// btnOk
				// 
				this->btnOk->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
				this->btnOk->DialogResult = System::Windows::Forms::DialogResult::OK;
				this->btnOk->Location = System::Drawing::Point(148, 276);
				this->btnOk->Name = L"btnOk";
				this->btnOk->Size = System::Drawing::Size(79, 26);
				this->btnOk->TabIndex = 3;
				this->btnOk->Text = L"Ok";
				this->btnOk->UseVisualStyleBackColor = true;
				this->btnOk->Click += new System::EventHandler(this->btnOk_Click);
				// 
				// btnCancel
				// 
				this->btnCancel->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
				this->btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
				this->btnCancel->Location = System::Drawing::Point(232, 276);
				this->btnCancel->Name = L"btnCancel";
				this->btnCancel->Size = System::Drawing::Size(79, 26);
				this->btnCancel->TabIndex = 4;
				this->btnCancel->Text = L"Cancel";
				this->btnCancel->UseVisualStyleBackColor = true;
				// 
				// LayersDialog
				// 
				this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
				this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
				this->ClientSize = System::Drawing::Size(315, 311);
				this->Controls->Add(this->btnCancel);
				this->Controls->Add(this->btnOk);
				this->Controls->Add(this->checkBox1);
				this->Controls->Add(this->listView1);
				this->MaximizeBox = false;
				this->MinimizeBox = false;
				this->MinimumSize = System::Drawing::Size(331, 292);
				this->Name = L"LayersDialog";
				this->ShowInTaskbar = false;
				this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
				this->Text = L"Select layers";
				this->ResumeLayout(false);
				this->PerformLayout();

			}
		}
	}
}
