#include "ListBoxDialog.h"

using namespace System;
using namespace System::Collections;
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

		void ListBoxDialog::InitializeComponent()
		{
			this->btnCancel = gcnew System::Windows::Forms::Button();
			this->btnOk = gcnew System::Windows::Forms::Button();
			this->lstItems = gcnew System::Windows::Forms::ListBox();
			this->SuspendLayout();
			// 
			// btnCancel
			// 
			this->btnCancel->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnCancel->Location = System::Drawing::Point(91, 328);
			this->btnCancel->Name = "btnCancel";
			this->btnCancel->Size = System::Drawing::Size(75, 23);
			this->btnCancel->TabIndex = 2;
			this->btnCancel->Text = "Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			// 
			// btnOk
			// 
			this->btnOk->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnOk->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->btnOk->Location = System::Drawing::Point(10, 328);
			this->btnOk->Name = "btnOk";
			this->btnOk->Size = System::Drawing::Size(75, 23);
			this->btnOk->TabIndex = 1;
			this->btnOk->Text = "OK";
			this->btnOk->UseVisualStyleBackColor = true;
			// 
			// lstItems
			// 
			this->lstItems->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom) | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->lstItems->FormattingEnabled = true;
			this->lstItems->Items->AddRange(gcnew array<System::Object^>(1) {"(None)"});
			this->lstItems->Location = System::Drawing::Point(2, 3);
			this->lstItems->Name = "lstItems";
			this->lstItems->Size = System::Drawing::Size(175, 316);
			this->lstItems->TabIndex = 0;
			// 
			// ListBoxDialog
			// 
			this->AcceptButton = this->btnOk;
			this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->CancelButton = this->btnCancel;
			this->ClientSize = System::Drawing::Size(178, 363);
			this->Controls->Add(this->lstItems);
			this->Controls->Add(this->btnOk);
			this->Controls->Add(this->btnCancel);
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = "ListBoxDialog";
			this->ShowIcon = false;
			this->ShowInTaskbar = false;
			this->Text = "Field";
			this->ResumeLayout(false);

		}

		ListBoxDialog::ListBoxDialog()
		{
			InitializeComponent();
		}

		void ListBoxDialog::Clear()
		{
			lstItems->Items->Clear();
			lstItems->Items->Add("(None)");
		}

		void ListBoxDialog::Add(array<Object^> ^items)
		{
			lstItems->Items->AddRange(items);
		}

		Object ^ListBoxDialog::SelectedItem::get()
		{
			return lstItems->SelectedItem;
		}

		void ListBoxDialog::DisposeObject(bool disposing)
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
