#include "QueryDialog.h"

using namespace MapWindow::Components;
namespace MapWindow
{
	namespace Forms
	{

		void QueryDialog::InitializeComponent()
		{
			this->panel1 = new System::Windows::Forms::Panel();
			this->btnExecute = new System::Windows::Forms::Button();
			this->btnCancel = new System::Windows::Forms::Button();
			this->sqlQueryControl1 = new MapWindow::Components->SQLQueryControl();
			this->panel1->SuspendLayout();
			this->SuspendLayout();
			// 
			// panel1
			// 
			this->panel1->Controls->Add(this->btnExecute);
			this->panel1->Controls->Add(this->btnCancel);
			this->panel1->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->panel1->Location = new System::Drawing::Point(0, 365);
			this->panel1->Name = L"panel1";
			this->panel1->Size = new System::Drawing::Size(335, 46);
			this->panel1->TabIndex = 1;
			// 
			// btnExecute
			// 
			this->btnExecute->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnExecute->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnExecute->Location = new System::Drawing::Point(167, 11);
			this->btnExecute->Name = L"btnExecute";
			this->btnExecute->Size = new System::Drawing::Size(75, 23);
			this->btnExecute->TabIndex = 0;
			this->btnExecute->Text = L"&Execute";
			this->btnExecute->UseVisualStyleBackColor = true;
			this->btnExecute->Click += new System::EventHandler(this->btnExecute_Click);
			// 
			// btnCancel
			// 
			this->btnCancel->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnCancel->Location = new System::Drawing::Point(248, 11);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = new System::Drawing::Size(75, 23);
			this->btnCancel->TabIndex = 1;
			this->btnCancel->Text = L"Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += new System::EventHandler(this->btnCancel_Click);
			// 
			// sqlQueryControl1
			// 
			this->sqlQueryControl1->ExpressionText = L"";
			this->sqlQueryControl1->Location = new System::Drawing::Point(2, 12);
			this->sqlQueryControl1->Name = L"sqlQueryControl1";
			this->sqlQueryControl1->Size = new System::Drawing::Size(332, 347);
			this->sqlQueryControl1->TabIndex = 0;
			this->sqlQueryControl1->Table = nullptr;
			// 
			// QueryDialog
			// 
			this->AcceptButton = this->btnExecute;
			this->AutoScaleDimensions = new System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->CancelButton = this->btnCancel;
			this->ClientSize = new System::Drawing::Size(335, 411);
			this->Controls->Add(this->sqlQueryControl1);
			this->Controls->Add(this->panel1);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->HelpButton = true;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"QueryDialog";
			this->ShowIcon = false;
			this->ShowInTaskbar = false;
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Expression Editor";
			this->panel1->ResumeLayout(false);
			this->ResumeLayout(false);

		}

		QueryDialog::QueryDialog()
		{
			InitializeComponent();
		}

		std::wstring QueryDialog::getExpression() const
		{
			return sqlQueryControl1->ExpressionText;
		}

		void QueryDialog::setExpression(const std::wstring &value)
		{
			sqlQueryControl1->ExpressionText = value;
		}

		DataTable *QueryDialog::getTable() const
		{
			return sqlQueryControl1->Table;
		}

		void QueryDialog::setTable(DataTable *value)
		{
			sqlQueryControl1->Table = value;
		}

		void QueryDialog::btnCancel_Click(std::any sender, EventArgs *e)
		{
			Close();
		}

		void QueryDialog::btnExecute_Click(std::any sender, EventArgs *e)
		{

			OnApplyChanges();
			DialogResult = System::Windows::Forms::DialogResult::OK;
			Close();
		}

		void QueryDialog::Dispose(bool disposing)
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
			if (ChangesApplied != nullptr)
			{
				for (auto listener : ChangesApplied->listeners())
				{
					listener(this, new EventArgs());
				}
			}
		}
	}
}
