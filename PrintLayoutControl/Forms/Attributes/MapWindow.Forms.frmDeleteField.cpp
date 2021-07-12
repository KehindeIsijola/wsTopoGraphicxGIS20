#include "TopoGraphicxGIS.Forms.frmDeleteField.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Windows::Forms;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		frmDeleteField::frmDeleteField()
		{
			InitializeComponent();
		}

		frmDeleteField::frmDeleteField(List<String^> ^fields)
		{
			InitializeComponent();
			_fields = fields;
			for each (String ^st in _fields)
			{
				clb->Items->Add(st, false);
			}
		}

		List<String^> ^frmDeleteField::SelectedFieldIdList::get()
		{
			return _fieldSelected;
		}

		void frmDeleteField::SelectedFieldIdList::set(List<String^> ^value)
		{
			_fieldSelected = value;
		}

		void frmDeleteField::btnCancel_Click(Object ^sender, EventArgs ^e)
		{
			Hide();
		}

		void frmDeleteField::btnOK_Click(Object ^sender, EventArgs ^e)
		{
			_fieldSelected->Clear();
			CheckedListBox::CheckedItemCollection ^sItems = clb->CheckedItems;
			for each (String ^st in sItems)
			{
				_fieldSelected->Add(st);
			}
			DialogResult = System::Windows::Forms::DialogResult::OK;
		}

		void frmDeleteField::frmDeleteField_Load(Object ^sender, EventArgs ^e)
		{

		}

		void frmDeleteField::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void frmDeleteField::InitializeComponent()
		{
			this->lblHeading = gcnew System::Windows::Forms::Label();
			this->clb = gcnew System::Windows::Forms::CheckedListBox();
			this->btnCancel = gcnew System::Windows::Forms::Button();
			this->btnOK = gcnew System::Windows::Forms::Button();
			this->SuspendLayout();
			// 
			// lblHeading
			// 
			this->lblHeading->AutoSize = true;
			this->lblHeading->Location = System::Drawing::Point(20, 10);
			this->lblHeading->Name = "lblHeading";
			this->lblHeading->Size = System::Drawing::Size(89, 13);
			this->lblHeading->TabIndex = 0;
			this->lblHeading->Text = "Fields to Remove";
			// 
			// clb
			// 
			this->clb->CheckOnClick = true;
			this->clb->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 9.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->clb->FormattingEnabled = true;
			this->clb->Location = System::Drawing::Point(23, 26);
			this->clb->Name = "clb";
			this->clb->Size = System::Drawing::Size(256, 132);
			this->clb->TabIndex = 1;
			this->clb->SelectedIndexChanged += gcnew System::EventHandler(this, &frmDeleteField::clb_SelectedIndexChanged);
			// 
			// btnCancel
			// 
			this->btnCancel->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnCancel->Location = System::Drawing::Point(54, 195);
			this->btnCancel->Name = "btnCancel";
			this->btnCancel->Size = System::Drawing::Size(67, 22);
			this->btnCancel->TabIndex = 2;
			this->btnCancel->Text = "Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += gcnew System::EventHandler(this, &frmDeleteField::btnCancel_Click);
			// 
			// btnOK
			// 
			this->btnOK->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnOK->Enabled = false;
			this->btnOK->Location = System::Drawing::Point(178, 195);
			this->btnOK->Name = "btnOK";
			this->btnOK->Size = System::Drawing::Size(67, 22);
			this->btnOK->TabIndex = 3;
			this->btnOK->Text = "OK";
			this->btnOK->UseVisualStyleBackColor = true;
			this->btnOK->Click += gcnew System::EventHandler(this, &frmDeleteField::btnOK_Click);
			// 
			// frmDeleteField
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(318, 236);
			this->Controls->Add(this->btnOK);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->clb);
			this->Controls->Add(this->lblHeading);
			this->Name = "frmDeleteField";
			this->ShowIcon = false;
			this->Text = "DeleteFields";
			this->Load += gcnew System::EventHandler(this, &frmDeleteField::frmDeleteField_Load);
			this->ResumeLayout(false);
			this->PerformLayout();

		}

		void frmDeleteField::clb_SelectedIndexChanged(Object ^sender, System::EventArgs ^e)
		{
			if (this->clb->SelectedItems->Count > 0)
			{
				if (this->btnOK->Enabled == false)
				{
					this->btnOK->Enabled = true;
				}
			}
			else
			{
				this->btnOK->Enabled = false;
			}
		}
	}
}
