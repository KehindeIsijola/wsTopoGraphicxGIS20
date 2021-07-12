#include "AddToMapDialog.h"

using namespace MapWindow::Data;
using namespace MapWindow::Drawing;
using namespace MapWindow::Components;
namespace MapWindow
{
	namespace Forms
	{

		void AddToMapDialog::InitializeComponent()
		{
			this->radYes = new System::Windows::Forms::RadioButton();
			this->lblExport = new System::Windows::Forms::Label();
			this->radNo = new System::Windows::Forms::RadioButton();
			this->btnOK = new System::Windows::Forms::Button();
			this->Cancel = new System::Windows::Forms::Button();
			this->SuspendLayout();
			// 
			// radYes
			// 
			this->radYes->AutoSize = true;
			this->radYes->Checked = true;
			this->radYes->Location = new System::Drawing::Point(53, 37);
			this->radYes->Name = L"radYes";
			this->radYes->Size = new System::Drawing::Size(43, 17);
			this->radYes->TabIndex = 1;
			this->radYes->TabStop = true;
			this->radYes->Text = L"&Yes";
			this->radYes->UseVisualStyleBackColor = true;
			// 
			// lblExport
			// 
			this->lblExport->AutoSize = true;
			this->lblExport->Location = new System::Drawing::Point(12, 9);
			this->lblExport->Name = L"lblExport";
			this->lblExport->Size = new System::Drawing::Size(183, 13);
			this->lblExport->TabIndex = 0;
			this->lblExport->Text = L"Add newly exported data to the map?";
			// 
			// radNo
			// 
			this->radNo->AutoSize = true;
			this->radNo->Location = new System::Drawing::Point(127, 37);
			this->radNo->Name = L"radNo";
			this->radNo->Size = new System::Drawing::Size(39, 17);
			this->radNo->TabIndex = 2;
			this->radNo->TabStop = true;
			this->radNo->Text = L"&No";
			this->radNo->UseVisualStyleBackColor = true;
			// 
			// btnOK
			// 
			this->btnOK->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnOK->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->btnOK->Location = new System::Drawing::Point(35, 79);
			this->btnOK->Name = L"btnOK";
			this->btnOK->Size = new System::Drawing::Size(75, 23);
			this->btnOK->TabIndex = 3;
			this->btnOK->Text = L"OK";
			this->btnOK->UseVisualStyleBackColor = true;
			this->btnOK->Click += new System::EventHandler(this->btnOK_Click);
			// 
			// Cancel
			// 
			this->Cancel->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->Cancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->Cancel->Location = new System::Drawing::Point(116, 79);
			this->Cancel->Name = L"Cancel";
			this->Cancel->Size = new System::Drawing::Size(75, 23);
			this->Cancel->TabIndex = 4;
			this->Cancel->Text = L"Cancel";
			this->Cancel->UseVisualStyleBackColor = true;
			this->Cancel->Click += new System::EventHandler(this->Cancel_Click);
			// 
			// AddToMapDialog
			// 
			this->AcceptButton = this->btnOK;
			this->AutoScaleDimensions = new System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->CancelButton = this->Cancel;
			this->ClientSize = new System::Drawing::Size(221, 114);
			this->Controls->Add(this->Cancel);
			this->Controls->Add(this->btnOK);
			this->Controls->Add(this->radNo);
			this->Controls->Add(this->lblExport);
			this->Controls->Add(this->radYes);
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->MinimumSize = new System::Drawing::Size(229, 148);
			this->Name = L"AddToMapDialog";
			this->ShowIcon = false;
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Add Layer?";
			this->ResumeLayout(false);
			this->PerformLayout();

		}

		AddToMapDialog::AddToMapDialog()
		{
			InitializeComponent();
		}

		bool AddToMapDialog::getAddLayer() const
		{
			return radYes->Checked;
		}

		void AddToMapDialog::Dispose(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void AddToMapDialog::btnOK_Click(std::any sender, EventArgs *e)
		{
			this->Close();
		}

		void AddToMapDialog::Cancel_Click(std::any sender, EventArgs *e)
		{
			this->Close();
		}
	}
}
