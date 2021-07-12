#include "SelectField.h"

namespace MapWindow
{
	namespace Forms
	{
		namespace Attributes
		{

			std::wstring SelectField::getFieldName() const
			{
				return _fieldName;
			}

			void SelectField::Dispose(bool disposing)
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

			SelectField::SelectField(std::vector<std::wstring> &field) : _field(field)
			{
				InitializeComponent();
				for (auto st : _field)
				{
					cmbField->Items->Add(st);
				}
			}

			void SelectField::InitializeComponent()
			{
				this->lblField = new System::Windows::Forms::Label();
				this->cmbField = new System::Windows::Forms::ComboBox();
				this->lblName = new System::Windows::Forms::Label();
				this->txtName = new System::Windows::Forms::TextBox();
				this->btnCancel = new System::Windows::Forms::Button();
				this->btnOK = new System::Windows::Forms::Button();
				this->SuspendLayout();
				// 
				// lblField
				// 
				this->lblField->AutoSize = true;
				this->lblField->Location = new System::Drawing::Point(17, 12);
				this->lblField->Name = L"lblField";
				this->lblField->Size = new System::Drawing::Size(68, 13);
				this->lblField->TabIndex = 0;
				this->lblField->Text = L"Select Field :";
				// 
				// cmbField
				// 
				this->cmbField->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
				this->cmbField->FormattingEnabled = true;
				this->cmbField->Location = new System::Drawing::Point(18, 35);
				this->cmbField->Name = L"cmbField";
				this->cmbField->Size = new System::Drawing::Size(272, 21);
				this->cmbField->TabIndex = 1;
				// 
				// lblName
				// 
				this->lblName->AutoSize = true;
				this->lblName->Location = new System::Drawing::Point(17, 74);
				this->lblName->Name = L"lblName";
				this->lblName->Size = new System::Drawing::Size(63, 13);
				this->lblName->TabIndex = 2;
				this->lblName->Text = L"New Name:";
				// 
				// txtName
				// 
				this->txtName->Location = new System::Drawing::Point(18, 100);
				this->txtName->Name = L"txtName";
				this->txtName->Size = new System::Drawing::Size(269, 20);
				this->txtName->TabIndex = 3;
				// 
				// btnCancel
				// 
				this->btnCancel->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
				this->btnCancel->Location = new System::Drawing::Point(64, 130);
				this->btnCancel->Name = L"btnCancel";
				this->btnCancel->Size = new System::Drawing::Size(64, 25);
				this->btnCancel->TabIndex = 4;
				this->btnCancel->Text = L"Cancel";
				this->btnCancel->UseVisualStyleBackColor = true;
				this->btnCancel->Click += new System::EventHandler(this->btnCancel_Click);
				// 
				// btnOK
				// 
				this->btnOK->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
				this->btnOK->Location = new System::Drawing::Point(162, 130);
				this->btnOK->Name = L"btnOK";
				this->btnOK->Size = new System::Drawing::Size(64, 25);
				this->btnOK->TabIndex = 5;
				this->btnOK->Text = L"OK";
				this->btnOK->UseVisualStyleBackColor = true;
				this->btnOK->Click += new System::EventHandler(this->btnOK_Click);
				// 
				// SelectField
				// 
				this->AutoScaleDimensions = new System::Drawing::SizeF(6.0F, 13.0F);
				this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
				this->ClientSize = new System::Drawing::Size(307, 167);
				this->Controls->Add(this->btnOK);
				this->Controls->Add(this->btnCancel);
				this->Controls->Add(this->txtName);
				this->Controls->Add(this->lblName);
				this->Controls->Add(this->cmbField);
				this->Controls->Add(this->lblField);
				this->Name = L"SelectField";
				this->ShowIcon = false;
				this->Text = L"Select Field";
				this->ResumeLayout(false);
				this->PerformLayout();

			}

			void SelectField::btnOK_Click(std::any sender, EventArgs *e)
			{
				if (txtName->Text == L"")
				{
					_fieldName = dynamic_cast<std::wstring>(cmbField->SelectedItem);
				}
				else
				{
					_fieldName = txtName->Text;
				}

				DialogResult = System::Windows::Forms::DialogResult::OK;
			}

			void SelectField::btnCancel_Click(std::any sender, EventArgs *e)
			{
				this->Close();
			}
		}
	}
}
