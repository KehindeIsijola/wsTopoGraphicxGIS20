//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "SQLExpressionDialog.h"

using namespace MapWindow::Data;
using namespace MapWindow::Drawing;
using namespace MapWindow::Components;
namespace MapWindow
{
	namespace Forms
	{

		void SQLExpressionDialog::InitializeComponent()
		{
			this->panel1 = new System::Windows::Forms::Panel();
			this->btnCancel = new System::Windows::Forms::Button();
			this->cmdOk = new System::Windows::Forms::Button();
			this->sqlQueryControl1 = new MapWindow::Components->SQLQueryControl();
			this->btnApply = new System::Windows::Forms::Button();
			this->panel1->SuspendLayout();
			this->SuspendLayout();
			// 
			// panel1
			// 
			this->panel1->Controls->Add(this->btnApply);
			this->panel1->Controls->Add(this->btnCancel);
			this->panel1->Controls->Add(this->cmdOk);
			this->panel1->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->panel1->Location = new System::Drawing::Point(0, 360);
			this->panel1->Name = L"panel1";
			this->panel1->Size = new System::Drawing::Size(335, 51);
			this->panel1->TabIndex = 1;
			// 
			// btnCancel
			// 
			this->btnCancel->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnCancel->Location = new System::Drawing::Point(172, 16);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = new System::Drawing::Size(75, 23);
			this->btnCancel->TabIndex = 1;
			this->btnCancel->Text = L"Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += new System::EventHandler(this->btnCancel_Click);
			// 
			// cmdOk
			// 
			this->cmdOk->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->cmdOk->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->cmdOk->Location = new System::Drawing::Point(91, 16);
			this->cmdOk->Name = L"cmdOk";
			this->cmdOk->Size = new System::Drawing::Size(75, 23);
			this->cmdOk->TabIndex = 0;
			this->cmdOk->Text = L"OK";
			this->cmdOk->UseVisualStyleBackColor = true;
			this->cmdOk->Click += new System::EventHandler(this->cmdOk_Click);
			// 
			// sqlQueryControl1
			// 
			this->sqlQueryControl1->ExpressionText = L"";
			this->sqlQueryControl1->Location = new System::Drawing::Point(3, 12);
			this->sqlQueryControl1->Name = L"sqlQueryControl1";
			this->sqlQueryControl1->Size = new System::Drawing::Size(325, 338);
			this->sqlQueryControl1->TabIndex = 0;
			this->sqlQueryControl1->Table = nullptr;
			// 
			// btnApply
			// 
			this->btnApply->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnApply->Location = new System::Drawing::Point(253, 16);
			this->btnApply->Name = L"btnApply";
			this->btnApply->Size = new System::Drawing::Size(75, 23);
			this->btnApply->TabIndex = 2;
			this->btnApply->Text = L"&Apply";
			this->btnApply->UseVisualStyleBackColor = true;
			this->btnApply->Click += new System::EventHandler(this->btnApply_Click);
			// 
			// SQLExpressionDialog
			// 
			this->AcceptButton = this->cmdOk;
			this->AutoScaleDimensions = new System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->CancelButton = this->btnCancel;
			this->ClientSize = new System::Drawing::Size(335, 411);
			this->Controls->Add(this->sqlQueryControl1);
			this->Controls->Add(this->panel1);
			this->HelpButton = true;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"SQLExpressionDialog";
			this->ShowIcon = false;
			this->ShowInTaskbar = false;
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Expression Editor";
			this->panel1->ResumeLayout(false);
			this->ResumeLayout(false);

		}

		SQLExpressionDialog::SQLExpressionDialog()
		{
			InitializeComponent();
		}

		std::wstring SQLExpressionDialog::getExpression() const
		{
			return sqlQueryControl1->ExpressionText;
		}

		void SQLExpressionDialog::setExpression(const std::wstring &value)
		{
			sqlQueryControl1->ExpressionText = value;
		}

		DataTable *SQLExpressionDialog::getTable() const
		{
			return sqlQueryControl1->Table;
		}

		void SQLExpressionDialog::setTable(DataTable *value)
		{
			sqlQueryControl1->Table = value;
		}

		void SQLExpressionDialog::btnApply_Click(std::any sender, EventArgs *e)
		{
			OnApplyChanges();
		}

		void SQLExpressionDialog::btnCancel_Click(std::any sender, EventArgs *e)
		{
			Close();
		}

		void SQLExpressionDialog::cmdOk_Click(std::any sender, EventArgs *e)
		{
			OnApplyChanges();
			Close();
		}

		void SQLExpressionDialog::Dispose(bool disposing)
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
			if (ChangesApplied != nullptr)
			{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
