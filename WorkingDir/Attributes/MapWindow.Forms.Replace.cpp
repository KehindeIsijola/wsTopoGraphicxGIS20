#include "MapWindow.Forms.Replace.h"

namespace MapWindow
{
	namespace Forms
	{

		std::wstring Replace::getFindString() const
		{
			return _find;
		}

		std::wstring Replace::getReplaceString() const
		{
			return _replace;
		}

		Replace::Replace()
		{
			InitializeComponent();
		}

		void Replace::btnCancel_Click(std::any sender, EventArgs *e)
		{
			Hide();
		}

		void Replace::btnOK_Click(std::any sender, EventArgs *e)
		{
			_find = txtFind->Text;
			_replace = txtReplace->Text;
			DialogResult = System::Windows::Forms::DialogResult::OK;
		}

		void Replace::Dispose(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void Replace::InitializeComponent()
		{
			System::ComponentModel::ComponentResourceManager *resources = new System::ComponentModel::ComponentResourceManager(Replace::typeid);
			this->label1 = new System::Windows::Forms::Label();
			this->label2 = new System::Windows::Forms::Label();
			this->txtReplace = new System::Windows::Forms::TextBox();
			this->btnCancel = new System::Windows::Forms::Button();
			this->btnOK = new System::Windows::Forms::Button();
			this->txtFind = new System::Windows::Forms::TextBox();
			this->SuspendLayout();
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Location = new System::Drawing::Point(12, 21);
			this->label1->Name = L"label1";
			this->label1->Size = new System::Drawing::Size(33, 13);
			this->label1->TabIndex = 0;
			this->label1->Text = L"Find: ";
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Location = new System::Drawing::Point(12, 69);
			this->label2->Name = L"label2";
			this->label2->Size = new System::Drawing::Size(50, 13);
			this->label2->TabIndex = 1;
			this->label2->Text = L"Replace:";
			// 
			// txtReplace
			// 
			this->txtReplace->Location = new System::Drawing::Point(99, 62);
			this->txtReplace->Name = L"txtReplace";
			this->txtReplace->Size = new System::Drawing::Size(179, 20);
			this->txtReplace->TabIndex = 3;
			// 
			// btnCancel
			// 
			this->btnCancel->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnCancel->Location = new System::Drawing::Point(99, 105);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = new System::Drawing::Size(72, 24);
			this->btnCancel->TabIndex = 4;
			this->btnCancel->Text = L"Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += new System::EventHandler(this->btnCancel_Click);
			// 
			// btnOK
			// 
			this->btnOK->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnOK->Location = new System::Drawing::Point(206, 105);
			this->btnOK->Name = L"btnOK";
			this->btnOK->Size = new System::Drawing::Size(72, 24);
			this->btnOK->TabIndex = 5;
			this->btnOK->Text = L"OK";
			this->btnOK->UseVisualStyleBackColor = true;
			this->btnOK->Click += new System::EventHandler(this->btnOK_Click);
			// 
			// txtFind
			// 
			this->txtFind->Location = new System::Drawing::Point(99, 21);
			this->txtFind->Name = L"txtFind";
			this->txtFind->Size = new System::Drawing::Size(179, 20);
			this->txtFind->TabIndex = 6;
			// 
			// Replace
			// 
			this->AutoScaleDimensions = new System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = new System::Drawing::Size(308, 141);
			this->Controls->Add(this->txtFind);
			this->Controls->Add(this->btnOK);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->txtReplace);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->label1);
			this->Icon = (static_cast<System::Drawing::Icon*>(resources->GetObject(L"$this.Icon")));
			this->Name = L"Replace";
			this->Text = L"Replace";
			this->ResumeLayout(false);
			this->PerformLayout();

		}
	}
}
