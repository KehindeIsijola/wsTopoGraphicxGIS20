#include "SelectField.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Windows::Forms;
namespace TopoGraphicxGIS
{
	namespace Forms
	{
		namespace Attributes
		{

			String ^SelectField::FieldName::get()
			{
				return _fieldName;
			}

			void SelectField::DisposeObject(bool disposing)
			{
				if (disposing && (components != nullptr))
				{
					delete components;
				}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//				base.Dispose(disposing);
			}

			SelectField::SelectField()
			{
				InitializeComponent();
			}

			SelectField::SelectField(List<String^> ^field)
			{
				InitializeComponent();
				_field = field;
				for each (String ^st in _field)
				{
					cmbField->Items->Add(st);
				}
			}

			void SelectField::InitializeComponent()
			{
				this->lblField = gcnew System::Windows::Forms::Label();
				this->cmbField = gcnew System::Windows::Forms::ComboBox();
				this->lblName = gcnew System::Windows::Forms::Label();
				this->txtName = gcnew System::Windows::Forms::TextBox();
				this->btnCancel = gcnew System::Windows::Forms::Button();
				this->btnOK = gcnew System::Windows::Forms::Button();
				this->SuspendLayout();
				// 
				// lblField
				// 
				this->lblField->AutoSize = true;
				this->lblField->Location = System::Drawing::Point(17, 12);
				this->lblField->Name = "lblField";
				this->lblField->Size = System::Drawing::Size(68, 13);
				this->lblField->TabIndex = 0;
				this->lblField->Text = "Select Field :";
				// 
				// cmbField
				// 
				this->cmbField->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
				this->cmbField->FormattingEnabled = true;
				this->cmbField->Location = System::Drawing::Point(18, 35);
				this->cmbField->Name = "cmbField";
				this->cmbField->Size = System::Drawing::Size(272, 21);
				this->cmbField->TabIndex = 1;
				// 
				// lblName
				// 
				this->lblName->AutoSize = true;
				this->lblName->Location = System::Drawing::Point(17, 74);
				this->lblName->Name = "lblName";
				this->lblName->Size = System::Drawing::Size(63, 13);
				this->lblName->TabIndex = 2;
				this->lblName->Text = "New Name:";
				// 
				// txtName
				// 
				this->txtName->Location = System::Drawing::Point(18, 100);
				this->txtName->Name = "txtName";
				this->txtName->Size = System::Drawing::Size(269, 20);
				this->txtName->TabIndex = 3;
				// 
				// btnCancel
				// 
				this->btnCancel->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
				this->btnCancel->Location = System::Drawing::Point(64, 130);
				this->btnCancel->Name = "btnCancel";
				this->btnCancel->Size = System::Drawing::Size(64, 25);
				this->btnCancel->TabIndex = 4;
				this->btnCancel->Text = "Cancel";
				this->btnCancel->UseVisualStyleBackColor = true;
				this->btnCancel->Click += gcnew System::EventHandler(this, &SelectField::btnCancel_Click);
				// 
				// btnOK
				// 
				this->btnOK->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
				this->btnOK->Location = System::Drawing::Point(162, 130);
				this->btnOK->Name = "btnOK";
				this->btnOK->Size = System::Drawing::Size(64, 25);
				this->btnOK->TabIndex = 5;
				this->btnOK->Text = "OK";
				this->btnOK->UseVisualStyleBackColor = true;
				this->btnOK->Click += gcnew System::EventHandler(this, &SelectField::btnOK_Click);
				// 
				// SelectField
				// 
				this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
				this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
				this->ClientSize = System::Drawing::Size(307, 167);
				this->Controls->Add(this->btnOK);
				this->Controls->Add(this->btnCancel);
				this->Controls->Add(this->txtName);
				this->Controls->Add(this->lblName);
				this->Controls->Add(this->cmbField);
				this->Controls->Add(this->lblField);
				this->Name = "SelectField";
				this->ShowIcon = false;
				this->Text = "Select Field";
				this->ResumeLayout(false);
				this->PerformLayout();

			}

			void SelectField::btnOK_Click(Object ^sender, EventArgs ^e)
			{
				if (txtName->Text == "")
				{
					_fieldName = dynamic_cast<String^>(cmbField->SelectedItem);
				}
				else
				{
					_fieldName = txtName->Text;
				}

				DialogResult = System::Windows::Forms::DialogResult::OK;
			}

			void SelectField::btnCancel_Click(Object ^sender, EventArgs ^e)
			{
				this->Close();
			}
		}
	}
}
