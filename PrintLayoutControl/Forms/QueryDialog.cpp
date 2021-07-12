#include "QueryDialog.h"

using namespace System;
using namespace System::Data;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Components;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		void QueryDialog::InitializeComponent()
		{
			this->panel1 = gcnew System::Windows::Forms::Panel();
			this->btnExecute = gcnew System::Windows::Forms::Button();
			this->btnCancel = gcnew System::Windows::Forms::Button();
			this->sqlQueryControl1 = gcnew TopoGraphicxGIS::Components->SQLQueryControl();
			this->panel1->SuspendLayout();
			this->SuspendLayout();
			// 
			// panel1
			// 
			this->panel1->Controls->Add(this->btnExecute);
			this->panel1->Controls->Add(this->btnCancel);
			this->panel1->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->panel1->Location = System::Drawing::Point(0, 365);
			this->panel1->Name = "panel1";
			this->panel1->Size = System::Drawing::Size(335, 46);
			this->panel1->TabIndex = 1;
			// 
			// btnExecute
			// 
			this->btnExecute->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnExecute->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnExecute->Location = System::Drawing::Point(167, 11);
			this->btnExecute->Name = "btnExecute";
			this->btnExecute->Size = System::Drawing::Size(75, 23);
			this->btnExecute->TabIndex = 0;
			this->btnExecute->Text = "&Execute";
			this->btnExecute->UseVisualStyleBackColor = true;
			this->btnExecute->Click += gcnew System::EventHandler(this, &QueryDialog::btnExecute_Click);
			// 
			// btnCancel
			// 
			this->btnCancel->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnCancel->Location = System::Drawing::Point(248, 11);
			this->btnCancel->Name = "btnCancel";
			this->btnCancel->Size = System::Drawing::Size(75, 23);
			this->btnCancel->TabIndex = 1;
			this->btnCancel->Text = "Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += gcnew System::EventHandler(this, &QueryDialog::btnCancel_Click);
			// 
			// sqlQueryControl1
			// 
			this->sqlQueryControl1->ExpressionText = "";
			this->sqlQueryControl1->Location = System::Drawing::Point(2, 12);
			this->sqlQueryControl1->Name = "sqlQueryControl1";
			this->sqlQueryControl1->Size = System::Drawing::Size(332, 347);
			this->sqlQueryControl1->TabIndex = 0;
			this->sqlQueryControl1->Table = nullptr;
			// 
			// QueryDialog
			// 
			this->AcceptButton = this->btnExecute;
			this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->CancelButton = this->btnCancel;
			this->ClientSize = System::Drawing::Size(335, 411);
			this->Controls->Add(this->sqlQueryControl1);
			this->Controls->Add(this->panel1);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->HelpButton = true;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = "QueryDialog";
			this->ShowIcon = false;
			this->ShowInTaskbar = false;
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = "Expression Editor";
			this->panel1->ResumeLayout(false);
			this->ResumeLayout(false);

		}

		QueryDialog::QueryDialog()
		{
			InitializeComponent();
		}

		String ^QueryDialog::Expression::get()
		{
			return sqlQueryControl1->ExpressionText;
		}

		void QueryDialog::Expression::set(String ^value)
		{
			sqlQueryControl1->ExpressionText = value;
		}

		DataTable ^QueryDialog::Table::get()
		{
			return sqlQueryControl1->Table;
		}

		void QueryDialog::Table::set(DataTable ^value)
		{
			sqlQueryControl1->Table = value;
		}

		void QueryDialog::btnCancel_Click(Object ^sender, EventArgs ^e)
		{
			Close();
		}

		void QueryDialog::btnExecute_Click(Object ^sender, EventArgs ^e)
		{

			OnApplyChanges();
			DialogResult = System::Windows::Forms::DialogResult::OK;
			Close();
		}

		void QueryDialog::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void QueryDialog::OnApplyChanges()
		{
			ChangesApplied(this, gcnew EventArgs());
		}
	}
}
