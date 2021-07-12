#include "MapWindow.Controls.Tiles.TilesSettingsControl.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace Tiles
		{

			void TilesSettingsControl::Dispose(bool disposing)
			{
				if (disposing && (components != nullptr))
				{
					delete components;
				}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//				base.Dispose(disposing);
			}

			void TilesSettingsControl::InitializeComponent()
			{
				this->label3 = new System::Windows::Forms::Label();
				this->panel3 = new System::Windows::Forms::Panel();
				this->label2 = new System::Windows::Forms::Label();
				this->panel2 = new System::Windows::Forms::Panel();
				this->chkAddDiskCache = new System::Windows::Forms::CheckBox();
				this->chkAddRamCache = new System::Windows::Forms::CheckBox();
				this->chkUseDiskCache = new System::Windows::Forms::CheckBox();
				this->chkUseRamCache = new System::Windows::Forms::CheckBox();
				this->chkUseServer = new System::Windows::Forms::CheckBox();
				this->chkDisplayTiles = new System::Windows::Forms::CheckBox();
				this->SuspendLayout();
				// 
				// label3
				// 
				this->label3->AutoSize = true;
				this->label3->Location = System::Drawing::Point(10, 184);
				this->label3->Name = L"label3";
				this->label3->Size = System::Drawing::Size(67, 13);
				this->label3->TabIndex = 17;
				this->label3->Text = L"Store tiles in:";
				// 
				// panel3
				// 
				this->panel3->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
				this->panel3->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
				this->panel3->Location = System::Drawing::Point(8, 200);
				this->panel3->Name = L"panel3";
				this->panel3->Size = System::Drawing::Size(167, 1);
				this->panel3->TabIndex = 16;
				// 
				// label2
				// 
				this->label2->AutoSize = true;
				this->label2->Location = System::Drawing::Point(10, 53);
				this->label2->Name = L"label2";
				this->label2->Size = System::Drawing::Size(73, 13);
				this->label2->TabIndex = 13;
				this->label2->Text = L"Use tiles from:";
				// 
				// panel2
				// 
				this->panel2->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
				this->panel2->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
				this->panel2->Location = System::Drawing::Point(8, 69);
				this->panel2->Name = L"panel2";
				this->panel2->Size = System::Drawing::Size(167, 1);
				this->panel2->TabIndex = 12;
				// 
				// chkAddDiskCache
				// 
				this->chkAddDiskCache->AutoSize = true;
				this->chkAddDiskCache->Location = System::Drawing::Point(13, 240);
				this->chkAddDiskCache->Name = L"chkAddDiskCache";
				this->chkAddDiskCache->Size = System::Drawing::Size(80, 17);
				this->chkAddDiskCache->TabIndex = 19;
				this->chkAddDiskCache->Text = L"Disk cache";
				this->chkAddDiskCache->UseVisualStyleBackColor = true;
				// 
				// chkAddRamCache
				// 
				this->chkAddRamCache->AutoSize = true;
				this->chkAddRamCache->Location = System::Drawing::Point(13, 207);
				this->chkAddRamCache->Name = L"chkAddRamCache";
				this->chkAddRamCache->Size = System::Drawing::Size(81, 17);
				this->chkAddRamCache->TabIndex = 18;
				this->chkAddRamCache->Text = L"Ram cache";
				this->chkAddRamCache->UseVisualStyleBackColor = true;
				// 
				// chkUseDiskCache
				// 
				this->chkUseDiskCache->AutoSize = true;
				this->chkUseDiskCache->Location = System::Drawing::Point(13, 143);
				this->chkUseDiskCache->Name = L"chkUseDiskCache";
				this->chkUseDiskCache->Size = System::Drawing::Size(80, 17);
				this->chkUseDiskCache->TabIndex = 15;
				this->chkUseDiskCache->Text = L"Disk cache";
				this->chkUseDiskCache->UseVisualStyleBackColor = true;
				// 
				// chkUseRamCache
				// 
				this->chkUseRamCache->AutoSize = true;
				this->chkUseRamCache->Location = System::Drawing::Point(13, 109);
				this->chkUseRamCache->Name = L"chkUseRamCache";
				this->chkUseRamCache->Size = System::Drawing::Size(81, 17);
				this->chkUseRamCache->TabIndex = 14;
				this->chkUseRamCache->Text = L"Ram cache";
				this->chkUseRamCache->UseVisualStyleBackColor = true;
				// 
				// chkUseServer
				// 
				this->chkUseServer->AutoSize = true;
				this->chkUseServer->Location = System::Drawing::Point(13, 76);
				this->chkUseServer->Name = L"chkUseServer";
				this->chkUseServer->Size = System::Drawing::Size(57, 17);
				this->chkUseServer->TabIndex = 11;
				this->chkUseServer->Text = L"Server";
				this->chkUseServer->UseVisualStyleBackColor = true;
				// 
				// chkDisplayTiles
				// 
				this->chkDisplayTiles->AutoSize = true;
				this->chkDisplayTiles->Location = System::Drawing::Point(13, 13);
				this->chkDisplayTiles->Name = L"chkDisplayTiles";
				this->chkDisplayTiles->Size = System::Drawing::Size(81, 17);
				this->chkDisplayTiles->TabIndex = 10;
				this->chkDisplayTiles->Text = L"Display tiles";
				this->chkDisplayTiles->UseVisualStyleBackColor = true;
				// 
				// TilesSettingsControl
				// 
				this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
				this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
				this->Controls->Add(this->chkAddDiskCache);
				this->Controls->Add(this->chkAddRamCache);
				this->Controls->Add(this->label3);
				this->Controls->Add(this->panel3);
				this->Controls->Add(this->chkUseDiskCache);
				this->Controls->Add(this->chkUseRamCache);
				this->Controls->Add(this->label2);
				this->Controls->Add(this->panel2);
				this->Controls->Add(this->chkUseServer);
				this->Controls->Add(this->chkDisplayTiles);
				this->Name = L"TilesSettingsControl";
				this->Size = System::Drawing::Size(184, 276);
				this->ResumeLayout(false);
				this->PerformLayout();

			}
		}
	}
}
