#include "MapWindow.Controls.Tiles.CacheUsageForm.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace Tiles
		{

#if defined(OCX_VERSION49)
			CacheUsageForm::CacheUsageForm(Tiles *tiles, tkCacheType *cacheType)
			{
				InitializeComponent();


				this->dgv->CellClick += new System::Windows::Forms::DataGridViewCellEventHandler(this->dgv_CellClick);
				this->dgv->CellPainting += new System::Windows::Forms::DataGridViewCellPaintingEventHandler(this->dgv_CellPainting);
				this->btnClearAll->Click += new System::EventHandler(this->btnClearAll_Click);

				this->tiles = tiles;
				this->cacheType = cacheType;

				DataGridViewButtonColumn *cmn = static_cast<DataGridViewButtonColumn*>(dgv->Columns[CMN_CLEAR]);
				cmn->Text = L"Clear";
				cmn->DefaultCellStyle->Padding = new Padding(2);
				cmn->UseColumnTextForButtonValue = true;

				cmn = static_cast<DataGridViewButtonColumn*>(dgv->Columns[CMN_SCALES]);
				cmn->Text = L"Scales";
				cmn->DefaultCellStyle->Padding = new Padding(2);
				cmn->UseColumnTextForButtonValue = true;

				this->FillGrid();
			}
#endif

#if defined(OCX_VERSION49)
			void CacheUsageForm::FillGrid()
			{
				dgv->Rows->Clear();
				std::vector<std::wstring> names = Enum::GetNames(tkTileProvider::typeid);
				std::vector<tkTileProvider*> values = static_cast<std::vector<tkTileProvider*>>(Enum::GetValues(tkTileProvider::typeid));

				for (int i = 0; i < names.size(); i++)
				{
					if (values[i] != tkTileProvider::ProviderNone)
					{
						if (tiles->get_CacheSize2(this->cacheType, values[i], -1) == 0)
						{
							continue;
						}

						int row = dgv->Rows->Add();
						dgv[CMN_NAME][row]->Value = names[i];
						dgv->Rows[row]->Tag = values[i];
						dgv->Rows[row]->Height = 30;
					}
				}
			}
#endif

#if defined(OCX_VERSION49)
			void CacheUsageForm::dgv_CellPainting(std::any sender, DataGridViewCellPaintingEventArgs *e)
			{
				if (e->ColumnIndex == CMN_STATUS && e->RowIndex != -1)
				{
					e->Paint(e->CellBounds, DataGridViewPaintParts::Background);
					e->Paint(e->CellBounds, DataGridViewPaintParts::Border);

					tkTileProvider *provider = static_cast<tkTileProvider*>(dgv->Rows[e->RowIndex]->Tag);

					// bounds for status 
					Rectangle *rect = new Rectangle(e->CellBounds.X, e->CellBounds.Y, e->CellBounds->Width, e->CellBounds->Height);
					rect->Y += 7;
					rect->X += 10;
					rect->Height -= 14;
					rect->Width -= 20;
					int width = rect->Width;

					double size = tiles->get_CacheSize2(this->cacheType, provider, -1);
					double maxCacheSize = tiles->get_MaxCacheSize(this->cacheType);

					// particular status
					double ratio = size / maxCacheSize;
					if (ratio < 1.0)
					{
						rect->Width = static_cast<int>(static_cast<double>(rect->Width) * ratio);
					}

					Brush *brush = new SolidBrush(Color::LightGreen);
					e->Graphics->FillRectangle(brush, rect);

					// bounds (initial)
					rect->Width = width;
					rect->X -= 1;
					Pen tempVar(Color::Gray);
					e->Graphics->DrawRectangle(&tempVar, rect);

					// drawing text
					e->Paint(e->CellBounds, DataGridViewPaintParts::ContentForeground);

					StringFormat *format = new StringFormat();
					format->Alignment = StringAlignment::Center;
					format->LineAlignment = StringAlignment::Center;
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
					SolidBrush tempVar2(Color::Black);
					PointF tempVar3(rect->X + rect->Width / 2, rect->Y + rect->Height / 2);
					e->Graphics->DrawString(size.ToString(L"0.0") + L" MB", dgv->Font, &tempVar2, &tempVar3, format);

					e->Handled = true;
				}
			}
#endif

#if defined(OCX_VERSION49)
			void CacheUsageForm::dgv_CellClick(std::any sender, DataGridViewCellEventArgs *e)
			{
				if (e->RowIndex < 0)
				{
					return;
				}

				tkTileProvider *provider = static_cast<tkTileProvider*>(dgv->Rows[e->RowIndex]->Tag);

				switch (e->ColumnIndex)
				{
					case CMN_CLEAR:
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
						if (MessageBox::Show(StringHelper::formatSimple(L"Do you want to clear the cache for the: {0}?", provider->ToString()), Application->ProductName, MessageBoxButtons::YesNo, MessageBoxIcon::Question) == System::Windows::Forms::DialogResult::Yes)
						{
							this->tiles->ClearCache2(this->cacheType, provider, 0, 100);
							dgv->Invalidate();
						}
						break;
					case CMN_SCALES:
						break;
				}
			}
#endif

#if defined(OCX_VERSION49)
			void CacheUsageForm::btnClearAll_Click(std::any sender, EventArgs *e)
			{

				if (MessageBox::Show(L"Do you want to clear the cache for all providers?", Application->ProductName, MessageBoxButtons::YesNo, MessageBoxIcon::Question) == System::Windows::Forms::DialogResult::Yes)
				{
					this->tiles->ClearCache(this->cacheType);
					dgv->Invalidate();
					this->DialogResult = System::Windows::Forms::DialogResult::OK;
				}

			}
#endif

			void CacheUsageForm::Dispose(bool disposing)
			{
				if (disposing && (components != nullptr))
				{
					delete components;
				}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//				base.Dispose(disposing);
			}

			void CacheUsageForm::InitializeComponent()
			{
				System::Windows::Forms::DataGridViewCellStyle *dataGridViewCellStyle1 = new System::Windows::Forms::DataGridViewCellStyle();
				this->dgv = new System::Windows::Forms::DataGridView();
				this->Column1 = new System::Windows::Forms::DataGridViewTextBoxColumn();
				this->Status = new System::Windows::Forms::DataGridViewTextBoxColumn();
				this->Column2 = new System::Windows::Forms::DataGridViewButtonColumn();
				this->Column3 = new System::Windows::Forms::DataGridViewButtonColumn();
				this->btnClearAll = new System::Windows::Forms::Button();
				this->button1 = new System::Windows::Forms::Button();
				(static_cast<System::ComponentModel::ISupportInitialize*>(this->dgv))->BeginInit();
				this->SuspendLayout();
				// 
				// dgv
				// 
				this->dgv->AllowUserToAddRows = false;
				this->dgv->AllowUserToDeleteRows = false;
				this->dgv->AllowUserToResizeColumns = false;
				this->dgv->AllowUserToResizeRows = false;
				this->dgv->BackgroundColor = System::Drawing::SystemColors::Window;
				this->dgv->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;
				this->dgv->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
				this->dgv->ColumnHeadersVisible = false;
				this->dgv->Columns->AddRange({this->Column1, this->Status, this->Column2, this->Column3});
				dataGridViewCellStyle1->Alignment = System::Windows::Forms::DataGridViewContentAlignment::MiddleLeft;
				dataGridViewCellStyle1->BackColor = System::Drawing::SystemColors::Window;
				dataGridViewCellStyle1->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(204)));
				dataGridViewCellStyle1->ForeColor = System::Drawing::SystemColors::ControlText;
				dataGridViewCellStyle1->SelectionBackColor = System::Drawing::SystemColors::Window;
				dataGridViewCellStyle1->SelectionForeColor = System::Drawing::SystemColors::ControlText;
				dataGridViewCellStyle1->WrapMode = System::Windows::Forms::DataGridViewTriState::False;
				this->dgv->DefaultCellStyle = dataGridViewCellStyle1;
				this->dgv->GridColor = System::Drawing::SystemColors::Window;
				this->dgv->Location = System::Drawing::Point(12, 12);
				this->dgv->MultiSelect = false;
				this->dgv->Name = L"dgv";
				this->dgv->ReadOnly = true;
				this->dgv->RowHeadersVisible = false;
				this->dgv->Size = System::Drawing::Size(292, 300);
				this->dgv->TabIndex = 6;

				// 
				// Column1
				// 
				this->Column1->HeaderText = L"Name";
				this->Column1->Name = L"Column1";
				this->Column1->ReadOnly = true;
				this->Column1->Width = 110;
				// 
				// Status
				// 
				this->Status->HeaderText = L"Column2";
				this->Status->Name = L"Status";
				this->Status->ReadOnly = true;
				// 
				// Column2
				// 
				this->Column2->HeaderText = L"";
				this->Column2->Name = L"Column2";
				this->Column2->ReadOnly = true;
				this->Column2->Width = 50;
				// 
				// Column3
				// 
				this->Column3->HeaderText = L"";
				this->Column3->Name = L"Column3";
				this->Column3->ReadOnly = true;
				this->Column3->Visible = false;
				this->Column3->Width = 60;
				// 
				// btnClearAll
				// 
				this->btnClearAll->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left)));
				this->btnClearAll->DialogResult = System::Windows::Forms::DialogResult::OK;
				this->btnClearAll->Location = System::Drawing::Point(218, 318);
				this->btnClearAll->Name = L"btnClearAll";
				this->btnClearAll->Size = System::Drawing::Size(86, 24);
				this->btnClearAll->TabIndex = 7;
				this->btnClearAll->Text = L"Clear All";
				this->btnClearAll->UseVisualStyleBackColor = true;

				// 
				// button1
				// 
				this->button1->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left)));
				this->button1->DialogResult = System::Windows::Forms::DialogResult::Cancel;
				this->button1->Location = System::Drawing::Point(238, 270);
				this->button1->Name = L"button1";
				this->button1->Size = System::Drawing::Size(10, 24);
				this->button1->TabIndex = 8;
				this->button1->Text = L"Clear All";
				this->button1->UseVisualStyleBackColor = true;
				// 
				// CacheUsageForm
				// 
				this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
				this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
				this->CancelButton = this->button1;
				this->ClientSize = System::Drawing::Size(316, 352);
				this->Controls->Add(this->btnClearAll);
				this->Controls->Add(this->dgv);
				this->Controls->Add(this->button1);
				this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
				this->MaximizeBox = false;
				this->MinimizeBox = false;
				this->Name = L"CacheUsageForm";
				this->ShowInTaskbar = false;
				this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
				this->Text = L"Cache usage";
				(static_cast<System::ComponentModel::ISupportInitialize*>(this->dgv))->EndInit();
				this->ResumeLayout(false);

			}
		}
	}
}
