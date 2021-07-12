#include "ListBoxDialog.h"

using namespace MapWindow::Data;
using namespace MapWindow::Drawing;
using namespace MapWindow::Components;
namespace MapWindow
{
	namespace Forms
	{

		void ListBoxDialog::InitializeComponent()
		{
			this->btnCancel = new System::Windows::Forms::Button();
			this->btnOk = new System::Windows::Forms::Button();
			this->lstItems = new System::Windows::Forms::ListBox();
			this->SuspendLayout();
			// 
			// btnCancel
			// 
			this->btnCancel->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnCancel->Location = new System::Drawing::Point(91, 328);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = new System::Drawing::Size(75, 23);
			this->btnCancel->TabIndex = 2;
			this->btnCancel->Text = L"Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			// 
			// btnOk
			// 
			this->btnOk->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnOk->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->btnOk->Location = new System::Drawing::Point(10, 328);
			this->btnOk->Name = L"btnOk";
			this->btnOk->Size = new System::Drawing::Size(75, 23);
			this->btnOk->TabIndex = 1;
			this->btnOk->Text = L"OK";
			this->btnOk->UseVisualStyleBackColor = true;
			// 
			// lstItems
			// 
			this->lstItems->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom) | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->lstItems->FormattingEnabled = true;
			this->lstItems->Items->AddRange({L"(None)"});
			this->lstItems->Location = new System::Drawing::Point(2, 3);
			this->lstItems->Name = L"lstItems";
			this->lstItems->Size = new System::Drawing::Size(175, 316);
			this->lstItems->TabIndex = 0;
			// 
			// ListBoxDialog
			// 
			this->AcceptButton = this->btnOk;
			this->AutoScaleDimensions = new System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->CancelButton = this->btnCancel;
			this->ClientSize = new System::Drawing::Size(178, 363);
			this->Controls->Add(this->lstItems);
			this->Controls->Add(this->btnOk);
			this->Controls->Add(this->btnCancel);
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"ListBoxDialog";
			this->ShowIcon = false;
			this->ShowInTaskbar = false;
			this->Text = L"Field";
			this->ResumeLayout(false);

		}

		ListBoxDialog::ListBoxDialog()
		{
			InitializeComponent();
		}

		void ListBoxDialog::Clear()
		{
			lstItems->Items->Clear();
			lstItems->Items->Add(L"(None)");
		}

		void ListBoxDialog::Add(std::vector<std::any> &items)
		{
			lstItems->Items->AddRange(items);
		}

		std::any ListBoxDialog::getSelectedItem() const
		{
			return lstItems->SelectedItem;
		}

		void ListBoxDialog::Dispose(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}
	}
}
