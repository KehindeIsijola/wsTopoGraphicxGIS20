#include "SQLExpressionDialog.h"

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
	namespace Forms
	{

		void SQLExpressionDialog::InitializeComponent()
		{
			this->panel1 = gcnew System::Windows::Forms::Panel();
			this->btnCancel = gcnew System::Windows::Forms::Button();
			this->cmdOk = gcnew System::Windows::Forms::Button();
			this->sqlQueryControl1 = gcnew TopoGraphicxGIS::Components->SQLQueryControl();
			this->btnApply = gcnew System::Windows::Forms::Button();
			this->panel1->SuspendLayout();
			this->SuspendLayout();
			// 
			// panel1
			// 
			this->panel1->Controls->Add(this->btnApply);
			this->panel1->Controls->Add(this->btnCancel);
			this->panel1->Controls->Add(this->cmdOk);
			this->panel1->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->panel1->Location = System::Drawing::Point(0, 360);
			this->panel1->Name = "panel1";
			this->panel1->Size = System::Drawing::Size(335, 51);
			this->panel1->TabIndex = 1;
			// 
			// btnCancel
			// 
			this->btnCancel->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnCancel->Location = System::Drawing::Point(172, 16);
			this->btnCancel->Name = "btnCancel";
			this->btnCancel->Size = System::Drawing::Size(75, 23);
			this->btnCancel->TabIndex = 1;
			this->btnCancel->Text = "Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += gcnew System::EventHandler(this, &SQLExpressionDialog::btnCancel_Click);
			// 
			// cmdOk
			// 
			this->cmdOk->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->cmdOk->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->cmdOk->Location = System::Drawing::Point(91, 16);
			this->cmdOk->Name = "cmdOk";
			this->cmdOk->Size = System::Drawing::Size(75, 23);
			this->cmdOk->TabIndex = 0;
			this->cmdOk->Text = "OK";
			this->cmdOk->UseVisualStyleBackColor = true;
			this->cmdOk->Click += gcnew System::EventHandler(this, &SQLExpressionDialog::cmdOk_Click);
			// 
			// sqlQueryControl1
			// 
			this->sqlQueryControl1->ExpressionText = "";
			this->sqlQueryControl1->Location = System::Drawing::Point(3, 12);
			this->sqlQueryControl1->Name = "sqlQueryControl1";
			this->sqlQueryControl1->Size = System::Drawing::Size(325, 338);
			this->sqlQueryControl1->TabIndex = 0;
			this->sqlQueryControl1->Table = nullptr;
			// 
			// btnApply
			// 
			this->btnApply->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnApply->Location = System::Drawing::Point(253, 16);
			this->btnApply->Name = "btnApply";
			this->btnApply->Size = System::Drawing::Size(75, 23);
			this->btnApply->TabIndex = 2;
			this->btnApply->Text = "&Apply";
			this->btnApply->UseVisualStyleBackColor = true;
			this->btnApply->Click += gcnew System::EventHandler(this, &SQLExpressionDialog::btnApply_Click);
			// 
			// SQLExpressionDialog
			// 
			this->AcceptButton = this->cmdOk;
			this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->CancelButton = this->btnCancel;
			this->ClientSize = System::Drawing::Size(335, 411);
			this->Controls->Add(this->sqlQueryControl1);
			this->Controls->Add(this->panel1);
			this->HelpButton = true;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = "SQLExpressionDialog";
			this->ShowIcon = false;
			this->ShowInTaskbar = false;
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = "Expression Editor";
			this->panel1->ResumeLayout(false);
			this->ResumeLayout(false);

		}

		SQLExpressionDialog::SQLExpressionDialog()
		{
			InitializeComponent();
		}

		String ^SQLExpressionDialog::Expression::get()
		{
			return sqlQueryControl1->ExpressionText;
		}

		void SQLExpressionDialog::Expression::set(String ^value)
		{
			sqlQueryControl1->ExpressionText = value;
		}

		DataTable ^SQLExpressionDialog::Table::get()
		{
			return sqlQueryControl1->Table;
		}

		void SQLExpressionDialog::Table::set(DataTable ^value)
		{
			sqlQueryControl1->Table = value;
		}

		void SQLExpressionDialog::btnApply_Click(Object ^sender, EventArgs ^e)
		{
			OnApplyChanges();
		}

		void SQLExpressionDialog::btnCancel_Click(Object ^sender, EventArgs ^e)
		{
			Close();
		}

		void SQLExpressionDialog::cmdOk_Click(Object ^sender, EventArgs ^e)
		{
			OnApplyChanges();
			Close();
		}

		void SQLExpressionDialog::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void SQLExpressionDialog::OnApplyChanges()
		{
			ChangesApplied(this, gcnew EventArgs());
		}
	}
}
