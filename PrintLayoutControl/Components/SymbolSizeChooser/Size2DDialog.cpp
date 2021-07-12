#include "Size2DDialog.h"
#include "../DoubleBox.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::Text;
using namespace System::Windows::Forms;
using namespace System::Linq;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Components;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		void Size2DDialog::InitializeComponent()
		{
			this->panel1 = gcnew System::Windows::Forms::Panel();
			this->btnApply = gcnew System::Windows::Forms::Button();
			this->btnCancel = gcnew System::Windows::Forms::Button();
			this->cmdOk = gcnew System::Windows::Forms::Button();
			this->dbxWidth = gcnew TopoGraphicxGIS::Components::DoubleBox();
			this->dbxHeight = gcnew TopoGraphicxGIS::Components::DoubleBox();
			this->panel1->SuspendLayout();
			this->SuspendLayout();
			// 
			// panel1
			// 
			this->panel1->Controls->Add(this->btnApply);
			this->panel1->Controls->Add(this->btnCancel);
			this->panel1->Controls->Add(this->cmdOk);
			this->panel1->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->panel1->Location = gcnew System::Drawing::Point(0, 80);
			this->panel1->Name = "panel1";
			this->panel1->Size = gcnew System::Drawing::Size(243, 29);
			this->panel1->TabIndex = 2;
			// 
			// btnApply
			// 
			this->btnApply->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles^>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnApply->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnApply->Location = gcnew System::Drawing::Point(165, 3);
			this->btnApply->Name = "btnApply";
			this->btnApply->Size = gcnew System::Drawing::Size(75, 23);
			this->btnApply->TabIndex = 2;
			this->btnApply->Text = "Apply";
			this->btnApply->UseVisualStyleBackColor = true;
			this->btnApply->Click += gcnew System::EventHandler(this, &Size2DDialog::btnApply_Click);
			// 
			// btnCancel
			// 
			this->btnCancel->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles^>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnCancel->Location = gcnew System::Drawing::Point(84, 3);
			this->btnCancel->Name = "btnCancel";
			this->btnCancel->Size = gcnew System::Drawing::Size(75, 23);
			this->btnCancel->TabIndex = 1;
			this->btnCancel->Text = "Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += gcnew System::EventHandler(this, &Size2DDialog::btnCancel_Click);
			// 
			// cmdOk
			// 
			this->cmdOk->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles^>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->cmdOk->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->cmdOk->Location = gcnew System::Drawing::Point(3, 3);
			this->cmdOk->Name = "cmdOk";
			this->cmdOk->Size = gcnew System::Drawing::Size(75, 23);
			this->cmdOk->TabIndex = 0;
			this->cmdOk->Text = "OK";
			this->cmdOk->UseVisualStyleBackColor = true;
			this->cmdOk->Click += gcnew System::EventHandler(this, &Size2DDialog::cmdOk_Click);
			// 
			// dbxWidth
			// 
			this->dbxWidth->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles^>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->dbxWidth->BackColorInvalid = System::Drawing::Color::Salmon;
			this->dbxWidth->BackColorRegular = System::Drawing::Color::Empty;
			this->dbxWidth->Caption = "Width:";
			this->dbxWidth->InvalidHelp = "The value entered could not be correctly parsed into a valid double precision flo" +
				"ating point value.";
			this->dbxWidth->IsValid = true;
			this->dbxWidth->Location = gcnew System::Drawing::Point(12, 12);
			this->dbxWidth->Name = "dbxWidth";
			this->dbxWidth->RegularHelp = "Enter a double precision floating point value.";
			this->dbxWidth->Size = gcnew System::Drawing::Size(219, 26);
			this->dbxWidth->TabIndex = 0;
			this->dbxWidth->Value = 0;
			this->dbxWidth->TextChanged += gcnew System::EventHandler(this, &Size2DDialog::dbxWidth_TextChanged);
			// 
			// dbxHeight
			// 
			this->dbxHeight->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles^>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->dbxHeight->BackColorInvalid = System::Drawing::Color::Salmon;
			this->dbxHeight->BackColorRegular = System::Drawing::Color::Empty;
			this->dbxHeight->Caption = "Height:";
			this->dbxHeight->InvalidHelp = "The value entered could not be correctly parsed into a valid double precision flo" +
				"ating point value.";
			this->dbxHeight->IsValid = true;
			this->dbxHeight->Location = gcnew System::Drawing::Point(12, 44);
			this->dbxHeight->Name = "dbxHeight";
			this->dbxHeight->RegularHelp = "Enter a double precision floating point value.";
			this->dbxHeight->Size = gcnew System::Drawing::Size(219, 27);
			this->dbxHeight->TabIndex = 1;
			this->dbxHeight->Value = 0;
			this->dbxHeight->TextChanged += gcnew System::EventHandler(this, &Size2DDialog::dbxHeight_TextChanged);
			// 
			// Size2DDialog
			// 
			this->AcceptButton = this->cmdOk;
			this->AutoScaleDimensions = gcnew System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->CancelButton = this->btnCancel;
			this->ClientSize = gcnew System::Drawing::Size(243, 109);
			this->Controls->Add(this->dbxHeight);
			this->Controls->Add(this->dbxWidth);
			this->Controls->Add(this->panel1);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->HelpButton = true;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = "Size2DDialog";
			this->ShowIcon = false;
			this->ShowInTaskbar = false;
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = "Symbol Size";
			this->panel1->ResumeLayout(false);
			this->ResumeLayout(false);

		}

		Size2DDialog::Size2DDialog()
		{
			InitializeComponent();
		}

		Size2DDialog::Size2DDialog(ISymbol ^symbol)
		{
			_original = symbol;
			_editValue = _original->Size.Copy();
			dbxHeight->Value = _editValue->Height;
			dbxWidth->Value = _editValue->Width;
		}

		ISymbol ^Size2DDialog::Symbol::get()
		{
			return _original;
		}

		void Size2DDialog::Symbol::set(ISymbol ^value)
		{
			_original = value;
			_editValue = _original->Size.Copy();
			dbxHeight->Value = _editValue->Height;
			dbxWidth->Value = _editValue->Width;
		}

		void Size2DDialog::dbxWidth_TextChanged(Object ^sender, EventArgs ^e)
		{
			_editValue->Width = dbxWidth->Value;
		}

		void Size2DDialog::dbxHeight_TextChanged(Object ^sender, EventArgs ^e)
		{
			_editValue->Height = dbxHeight->Value;
		}

		void Size2DDialog::btnApply_Click(Object ^sender, EventArgs ^e)
		{
			_original->Size = _editValue->Copy();
			OnApplyChanges();
		}

		void Size2DDialog::btnCancel_Click(Object ^sender, EventArgs ^e)
		{
			Close();
		}

		void Size2DDialog::cmdOk_Click(Object ^sender, EventArgs ^e)
		{
			OnApplyChanges();
			Close();
		}

		void Size2DDialog::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void Size2DDialog::OnApplyChanges()
		{
			ChangesApplied(this, gcnew EventArgs());
		}
	}
}
