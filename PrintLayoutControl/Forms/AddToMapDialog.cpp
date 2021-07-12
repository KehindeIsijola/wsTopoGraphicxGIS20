#include "AddToMapDialog.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::Text;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Components;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		void AddToMapDialog::InitializeComponent()
		{
			this->radYes = gcnew System::Windows::Forms::RadioButton();
			this->lblExport = gcnew System::Windows::Forms::Label();
			this->radNo = gcnew System::Windows::Forms::RadioButton();
			this->btnOK = gcnew System::Windows::Forms::Button();
			this->Cancel = gcnew System::Windows::Forms::Button();
			this->SuspendLayout();
			// 
			// radYes
			// 
			this->radYes->AutoSize = true;
			this->radYes->Checked = true;
			this->radYes->Location = System::Drawing::Point(53, 37);
			this->radYes->Name = "radYes";
			this->radYes->Size = System::Drawing::Size(43, 17);
			this->radYes->TabIndex = 1;
			this->radYes->TabStop = true;
			this->radYes->Text = "&Yes";
			this->radYes->UseVisualStyleBackColor = true;
			// 
			// lblExport
			// 
			this->lblExport->AutoSize = true;
			this->lblExport->Location = System::Drawing::Point(12, 9);
			this->lblExport->Name = "lblExport";
			this->lblExport->Size = System::Drawing::Size(183, 13);
			this->lblExport->TabIndex = 0;
			this->lblExport->Text = "Add newly exported data to the map?";
			// 
			// radNo
			// 
			this->radNo->AutoSize = true;
			this->radNo->Location = System::Drawing::Point(127, 37);
			this->radNo->Name = "radNo";
			this->radNo->Size = System::Drawing::Size(39, 17);
			this->radNo->TabIndex = 2;
			this->radNo->TabStop = true;
			this->radNo->Text = "&No";
			this->radNo->UseVisualStyleBackColor = true;
			// 
			// btnOK
			// 
			this->btnOK->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnOK->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->btnOK->Location = System::Drawing::Point(35, 79);
			this->btnOK->Name = "btnOK";
			this->btnOK->Size = System::Drawing::Size(75, 23);
			this->btnOK->TabIndex = 3;
			this->btnOK->Text = "OK";
			this->btnOK->UseVisualStyleBackColor = true;
			this->btnOK->Click += gcnew System::EventHandler(this, &AddToMapDialog::btnOK_Click);
			// 
			// Cancel
			// 
			this->Cancel->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->Cancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->Cancel->Location = System::Drawing::Point(116, 79);
			this->Cancel->Name = "Cancel";
			this->Cancel->Size = System::Drawing::Size(75, 23);
			this->Cancel->TabIndex = 4;
			this->Cancel->Text = "Cancel";
			this->Cancel->UseVisualStyleBackColor = true;
			this->Cancel->Click += gcnew System::EventHandler(this, &AddToMapDialog::Cancel_Click);
			// 
			// AddToMapDialog
			// 
			this->AcceptButton = this->btnOK;
			this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->CancelButton = this->Cancel;
			this->ClientSize = System::Drawing::Size(221, 114);
			this->Controls->Add(this->Cancel);
			this->Controls->Add(this->btnOK);
			this->Controls->Add(this->radNo);
			this->Controls->Add(this->lblExport);
			this->Controls->Add(this->radYes);
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->MinimumSize = System::Drawing::Size(229, 148);
			this->Name = "AddToMapDialog";
			this->ShowIcon = false;
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = "Add Layer?";
			this->ResumeLayout(false);
			this->PerformLayout();

		}

		AddToMapDialog::AddToMapDialog()
		{
			InitializeComponent();
		}

		bool AddToMapDialog::AddLayer::get()
		{
			return radYes->Checked;
		}

		void AddToMapDialog::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void AddToMapDialog::btnOK_Click(Object ^sender, EventArgs ^e)
		{
			this->Close();
		}

		void AddToMapDialog::Cancel_Click(Object ^sender, EventArgs ^e)
		{
			this->Close();
		}
	}
}
