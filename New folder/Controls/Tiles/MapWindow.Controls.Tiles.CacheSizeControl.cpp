#include "MapWindow.Controls.Tiles.CacheSizeControl.h"
#include "MapWindow.Controls.Tiles.CacheUsageForm.h"
#include "../Properties/Resources.Designer.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace Tiles
		{

#if defined(OCX_VERSION49)
			CacheSizeControl::CacheSizeControl()
			{
				InitializeComponent();
			}
#endif

#if defined(OCX_VERSION49)
			void CacheSizeControl::Init(Tiles *tiles, tkCacheType *cacheType)
			{
				if (tiles == nullptr)
				{
					throw ArgumentNullException("Tiles reference wasn't passed");
				}

				if (cacheType != tkCacheType::Disk && cacheType != tkCacheType::RAM)
				{
					throw ArgumentException("Tiles reference wasn't passed");
				}

				this->cacheType = cacheType;
				this->tiles = tiles;
				this->groupBox2->Text = cacheType == tkCacheType::Disk ? L"Disk cache" : L"RAM cache";
				this->lblName->Text = cacheType == tkCacheType::Disk ? L"Disk cache" : L"RAM cache";

				std::vector<std::wstring> sizes = {L"5", L"10", L"25", L"50", L"100", L"250", L"500", L"1000"};
				for (auto s : sizes)
				{
					this->comboBox1->Items->Add(s);
				}

				chkUse->Checked = tiles->get_UseCache(cacheType);
				chkAdd->Checked = tiles->get_DoCaching(cacheType);

				this->UpdateState();
			}
#endif

#if defined(OCX_VERSION49)
			void CacheSizeControl::UpdateState()
			{
				double size = tiles->get_CacheSize(cacheType); // in MB
				double maxSize = tiles->get_MaxCacheSize(cacheType);

				this->progressBar1->Maximum = static_cast<int>(maxSize);
				if (size < maxSize)
				{
					this->progressBar1->Value = static_cast<int>(size);
				}
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
				this->lblSize->Text = StringHelper::formatSimple(L"{0} / {1} MB", size.ToString(L"0.0"), maxSize.ToString(L"0.0"));

				this->comboBox1->Text = std::to_wstring(maxSize);
				this->btnClear->Enabled = tiles->get_CacheSize(this->cacheType) > 0;
			}
#endif

			void CacheSizeControl::btnClear_Click(std::any sender, EventArgs *e)
			{
				#if defined(OCX_VERSION49)
				CacheUsageForm *form = new CacheUsageForm(this->tiles, this->cacheType);
				form->ShowDialog(this);
				delete form;
				this->UpdateState();
				#endif
			}

			void CacheSizeControl::comboBox1_SelectedIndexChanged(std::any sender, EventArgs *e)
			{
				#if defined(OCX_VERSION49)
				this->tiles->set_MaxCacheSize(this->cacheType, std::stoi(comboBox1->Text));
				this->UpdateState();
				#endif
			}

			void CacheSizeControl::chkUse_CheckedChanged(std::any sender, EventArgs *e)
			{
				#if defined(OCX_VERSION49)
				tiles->set_UseCache(cacheType, chkUse->Checked);
				#endif
			}

			void CacheSizeControl::chkAdd_CheckedChanged(std::any sender, EventArgs *e)
			{
				#if defined(OCX_VERSION49)
				tiles->set_DoCaching(cacheType, chkAdd->Checked);
				#endif
			}

			void CacheSizeControl::Dispose(bool disposing)
			{
				if (disposing && (components != nullptr))
				{
					delete components;
				}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//				base.Dispose(disposing);
			}

			void CacheSizeControl::InitializeComponent()
			{
				this->groupBox2 = new System::Windows::Forms::GroupBox();
				this->lblSize = new System::Windows::Forms::Label();
				this->progressBar1 = new System::Windows::Forms::ProgressBar();
				this->btnClear = new System::Windows::Forms::Button();
				this->comboBox1 = new System::Windows::Forms::ComboBox();
				this->label1 = new System::Windows::Forms::Label();
				this->panel1 = new System::Windows::Forms::Panel();
				this->lblName = new System::Windows::Forms::Label();
				this->chkUse = new System::Windows::Forms::CheckBox();
				this->chkAdd = new System::Windows::Forms::CheckBox();
				this->panel1->SuspendLayout();
				this->SuspendLayout();
				// 
				// groupBox2
				// 
				this->groupBox2->Location = System::Drawing::Point(323, 29);
				this->groupBox2->Name = L"groupBox2";
				this->groupBox2->Size = System::Drawing::Size(111, 17);
				this->groupBox2->TabIndex = 18;
				this->groupBox2->TabStop = false;
				this->groupBox2->Text = L"RAM Cache";
				// 
				// lblSize
				// 
				this->lblSize->AutoSize = true;
				this->lblSize->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 10.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(204)));
				this->lblSize->ForeColor = System::Drawing::Color::Maroon;
				this->lblSize->Location = System::Drawing::Point(8, 55);
				this->lblSize->Name = L"lblSize";
				this->lblSize->Size = System::Drawing::Size(92, 17);
				this->lblSize->TabIndex = 15;
				this->lblSize->Text = L"10.2/50.0 MB";
				// 
				// progressBar1
				// 
				this->progressBar1->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
				this->progressBar1->Location = System::Drawing::Point(6, 32);
				this->progressBar1->Name = L"progressBar1";
				this->progressBar1->Size = System::Drawing::Size(267, 20);
				this->progressBar1->TabIndex = 0;
				this->progressBar1->Value = 50;
				// 
				// btnClear
				// 
				this->btnClear->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right)));
				this->btnClear->FlatAppearance->BorderColor = System::Drawing::SystemColors::ControlDark;
				this->btnClear->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb((static_cast<int>((static_cast<unsigned char>(255)))), (static_cast<int>((static_cast<unsigned char>(224)))), (static_cast<int>((static_cast<unsigned char>(192)))));
				this->btnClear->Image = MapWindow::Controls::Properties::Resources::getzoom();
				this->btnClear->Location = System::Drawing::Point(187, 85);
				this->btnClear->Name = L"btnClear";
				this->btnClear->Size = System::Drawing::Size(86, 26);
				this->btnClear->TabIndex = 14;
				this->btnClear->Text = L"Explore...";
				this->btnClear->TextImageRelation = System::Windows::Forms::TextImageRelation::ImageBeforeText;
				this->btnClear->UseVisualStyleBackColor = true;
				this->btnClear->Click += new System::EventHandler(this->btnClear_Click);
				// 
				// comboBox1
				// 
				this->comboBox1->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right)));
				this->comboBox1->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
				this->comboBox1->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 8.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(204)));
				this->comboBox1->FormattingEnabled = true;
				this->comboBox1->Location = System::Drawing::Point(219, 58);
				this->comboBox1->Name = L"comboBox1";
				this->comboBox1->Size = System::Drawing::Size(54, 21);
				this->comboBox1->TabIndex = 6;
				this->comboBox1->SelectedIndexChanged += new System::EventHandler(this->comboBox1_SelectedIndexChanged);
				// 
				// label1
				// 
				this->label1->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right)));
				this->label1->AutoSize = true;
				this->label1->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 8.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(204)));
				this->label1->Location = System::Drawing::Point(164, 64);
				this->label1->Name = L"label1";
				this->label1->Size = System::Drawing::Size(49, 13);
				this->label1->TabIndex = 16;
				this->label1->Text = L"Size, MB";
				// 
				// panel1
				// 
				this->panel1->Controls->Add(this->chkAdd);
				this->panel1->Controls->Add(this->chkUse);
				this->panel1->Controls->Add(this->lblName);
				this->panel1->Controls->Add(this->btnClear);
				this->panel1->Controls->Add(this->lblSize);
				this->panel1->Controls->Add(this->comboBox1);
				this->panel1->Controls->Add(this->progressBar1);
				this->panel1->Controls->Add(this->label1);
				this->panel1->Dock = System::Windows::Forms::DockStyle::Fill;
				this->panel1->Location = System::Drawing::Point(0, 0);
				this->panel1->Name = L"panel1";
				this->panel1->Size = System::Drawing::Size(279, 119);
				this->panel1->TabIndex = 19;
				// 
				// lblName
				// 
				this->lblName->AutoSize = true;
				this->lblName->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 10.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(204)));
				this->lblName->Location = System::Drawing::Point(3, 11);
				this->lblName->Name = L"lblName";
				this->lblName->Size = System::Drawing::Size(82, 17);
				this->lblName->TabIndex = 17;
				this->lblName->Text = L"RAM Cache";
				// 
				// chkUse
				// 
				this->chkUse->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right)));
				this->chkUse->AutoSize = true;
				this->chkUse->Location = System::Drawing::Point(167, 12);
				this->chkUse->Name = L"chkUse";
				this->chkUse->Size = System::Drawing::Size(45, 17);
				this->chkUse->TabIndex = 19;
				this->chkUse->Text = L"Use";
				this->chkUse->UseVisualStyleBackColor = true;
				this->chkUse->CheckedChanged += new System::EventHandler(this->chkUse_CheckedChanged);
				// 
				// chkAdd
				// 
				this->chkAdd->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right)));
				this->chkAdd->AutoSize = true;
				this->chkAdd->Location = System::Drawing::Point(219, 12);
				this->chkAdd->Name = L"chkAdd";
				this->chkAdd->Size = System::Drawing::Size(45, 17);
				this->chkAdd->TabIndex = 20;
				this->chkAdd->Text = L"Add";
				this->chkAdd->UseVisualStyleBackColor = true;
				this->chkAdd->CheckedChanged += new System::EventHandler(this->chkAdd_CheckedChanged);
				// 
				// CacheSizeControl
				// 
				this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
				this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
				this->Controls->Add(this->panel1);
				this->Controls->Add(this->groupBox2);
				this->Name = L"CacheSizeControl";
				this->Size = System::Drawing::Size(279, 119);
				this->panel1->ResumeLayout(false);
				this->panel1->PerformLayout();
				this->ResumeLayout(false);

			}
		}
	}
}
