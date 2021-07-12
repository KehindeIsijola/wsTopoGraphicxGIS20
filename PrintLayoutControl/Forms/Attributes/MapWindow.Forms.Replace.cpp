#include "TopoGraphicxGIS.Forms.Replace.h"

using namespace System;
using namespace System::Windows::Forms;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		String ^Replace::FindString::get()
		{
			return _find;
		}

		String ^Replace::ReplaceString::get()
		{
			return _replace;
		}

		Replace::Replace()
		{
			InitializeComponent();
		}

		void Replace::btnCancel_Click(Object ^sender, EventArgs ^e)
		{
			Hide();
		}

		void Replace::btnOK_Click(Object ^sender, EventArgs ^e)
		{
			_find = txtFind->Text;
			_replace = txtReplace->Text;
			DialogResult = System::Windows::Forms::DialogResult::OK;
		}

		void Replace::DisposeObject(bool disposing)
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
			System::ComponentModel::ComponentResourceManager ^resources = gcnew System::ComponentModel::ComponentResourceManager(Replace::typeid);
			this->label1 = gcnew System::Windows::Forms::Label();
			this->label2 = gcnew System::Windows::Forms::Label();
			this->txtReplace = gcnew System::Windows::Forms::TextBox();
			this->btnCancel = gcnew System::Windows::Forms::Button();
			this->btnOK = gcnew System::Windows::Forms::Button();
			this->txtFind = gcnew System::Windows::Forms::TextBox();
			this->SuspendLayout();
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Location = System::Drawing::Point(12, 21);
			this->label1->Name = "label1";
			this->label1->Size = System::Drawing::Size(33, 13);
			this->label1->TabIndex = 0;
			this->label1->Text = "Find: ";
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Location = System::Drawing::Point(12, 69);
			this->label2->Name = "label2";
			this->label2->Size = System::Drawing::Size(50, 13);
			this->label2->TabIndex = 1;
			this->label2->Text = "Replace:";
			// 
			// txtReplace
			// 
			this->txtReplace->Location = System::Drawing::Point(99, 62);
			this->txtReplace->Name = "txtReplace";
			this->txtReplace->Size = System::Drawing::Size(179, 20);
			this->txtReplace->TabIndex = 3;
			// 
			// btnCancel
			// 
			this->btnCancel->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnCancel->Location = System::Drawing::Point(99, 105);
			this->btnCancel->Name = "btnCancel";
			this->btnCancel->Size = System::Drawing::Size(72, 24);
			this->btnCancel->TabIndex = 4;
			this->btnCancel->Text = "Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += gcnew System::EventHandler(this, &Replace::btnCancel_Click);
			// 
			// btnOK
			// 
			this->btnOK->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnOK->Location = System::Drawing::Point(206, 105);
			this->btnOK->Name = "btnOK";
			this->btnOK->Size = System::Drawing::Size(72, 24);
			this->btnOK->TabIndex = 5;
			this->btnOK->Text = "OK";
			this->btnOK->UseVisualStyleBackColor = true;
			this->btnOK->Click += gcnew System::EventHandler(this, &Replace::btnOK_Click);
			// 
			// txtFind
			// 
			this->txtFind->Location = System::Drawing::Point(99, 21);
			this->txtFind->Name = "txtFind";
			this->txtFind->Size = System::Drawing::Size(179, 20);
			this->txtFind->TabIndex = 6;
			// 
			// Replace
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(308, 141);
			this->Controls->Add(this->txtFind);
			this->Controls->Add(this->btnOK);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->txtReplace);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->label1);
			this->Icon = (safe_cast<System::Drawing::Icon^>(resources->GetObject("$this.Icon")));
			this->Name = "Replace";
			this->Text = "Replace";
			this->ResumeLayout(false);
			this->PerformLayout();

		}
	}
}
