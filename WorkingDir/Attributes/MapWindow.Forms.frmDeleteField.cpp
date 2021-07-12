#include "MapWindow.Forms.frmDeleteField.h"

namespace MapWindow
{
	namespace Forms
	{

		frmDeleteField::frmDeleteField()
		{
			InitializeComponent();
		}

		frmDeleteField::frmDeleteField(std::vector<std::wstring> &fields)
		{
			InitializeComponent();
			_fields = fields;
			for (auto st : _fields)
			{
				clb->Items->Add(st, false);
			}
		}

		std::vector<std::wstring> frmDeleteField::getSelectedFieldIdList() const
		{
			return _fieldSelected;
		}

		void frmDeleteField::setSelectedFieldIdList(const std::vector<std::wstring> &value)
		{
			_fieldSelected = value;
		}

		void frmDeleteField::btnCancel_Click(std::any sender, EventArgs *e)
		{
			Hide();
		}

		void frmDeleteField::btnOK_Click(std::any sender, EventArgs *e)
		{
			_fieldSelected.clear();
			CheckedListBox::CheckedItemCollection *sItems = clb->CheckedItems;
			for (auto st : sItems)
			{
				_fieldSelected.push_back(st);
			}
			DialogResult = System::Windows::Forms::DialogResult::OK;
		}

		void frmDeleteField::frmDeleteField_Load(std::any sender, EventArgs *e)
		{

		}

		void frmDeleteField::Dispose(bool disposing)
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
			this->lblHeading = new System::Windows::Forms::Label();
			this->clb = new System::Windows::Forms::CheckedListBox();
			this->btnCancel = new System::Windows::Forms::Button();
			this->btnOK = new System::Windows::Forms::Button();
			this->SuspendLayout();
			// 
			// lblHeading
			// 
			this->lblHeading->AutoSize = true;
			this->lblHeading->Location = new System::Drawing::Point(20, 10);
			this->lblHeading->Name = L"lblHeading";
			this->lblHeading->Size = new System::Drawing::Size(89, 13);
			this->lblHeading->TabIndex = 0;
			this->lblHeading->Text = L"Fields to Remove";
			// 
			// clb
			// 
			this->clb->CheckOnClick = true;
			this->clb->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 9.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(0)));
			this->clb->FormattingEnabled = true;
			this->clb->Location = new System::Drawing::Point(23, 26);
			this->clb->Name = L"clb";
			this->clb->Size = new System::Drawing::Size(256, 132);
			this->clb->TabIndex = 1;
			this->clb->SelectedIndexChanged += new System::EventHandler(this->clb_SelectedIndexChanged);
			// 
			// btnCancel
			// 
			this->btnCancel->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnCancel->Location = new System::Drawing::Point(54, 195);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = new System::Drawing::Size(67, 22);
			this->btnCancel->TabIndex = 2;
			this->btnCancel->Text = L"Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += new System::EventHandler(this->btnCancel_Click);
			// 
			// btnOK
			// 
			this->btnOK->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnOK->Enabled = false;
			this->btnOK->Location = new System::Drawing::Point(178, 195);
			this->btnOK->Name = L"btnOK";
			this->btnOK->Size = new System::Drawing::Size(67, 22);
			this->btnOK->TabIndex = 3;
			this->btnOK->Text = L"OK";
			this->btnOK->UseVisualStyleBackColor = true;
			this->btnOK->Click += new System::EventHandler(this->btnOK_Click);
			// 
			// frmDeleteField
			// 
			this->AutoScaleDimensions = new System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = new System::Drawing::Size(318, 236);
			this->Controls->Add(this->btnOK);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->clb);
			this->Controls->Add(this->lblHeading);
			this->Name = L"frmDeleteField";
			this->ShowIcon = false;
			this->Text = L"DeleteFields";
			this->Load += new System::EventHandler(this->frmDeleteField_Load);
			this->ResumeLayout(false);
			this->PerformLayout();

		}

		void frmDeleteField::clb_SelectedIndexChanged(std::any sender, System::EventArgs *e)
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
