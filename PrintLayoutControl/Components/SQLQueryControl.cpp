#include "SQLQueryControl.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Data;
using namespace System::Linq;
using namespace System::Windows::Forms;
using namespace System::Collections;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		void SQLQueryControl::InitializeComponent()
		{
			this->components = gcnew System::ComponentModel::Container();
			this->lblMax = gcnew System::Windows::Forms::Label();
			this->lblMin = gcnew System::Windows::Forms::Label();
			this->label2 = gcnew System::Windows::Forms::Label();
			this->label1 = gcnew System::Windows::Forms::Label();
			this->lblFields = gcnew System::Windows::Forms::Label();
			this->lblUniqueValues = gcnew System::Windows::Forms::Label();
			this->lblSelectPrecursor = gcnew System::Windows::Forms::Label();
			this->rtbFilterText = gcnew System::Windows::Forms::RichTextBox();
			this->btnGetUniqueValues = gcnew System::Windows::Forms::Button();
			this->btnNot = gcnew System::Windows::Forms::Button();
			this->btnParenthasis = gcnew System::Windows::Forms::Button();
			this->btnAsterix = gcnew System::Windows::Forms::Button();
			this->btnOr = gcnew System::Windows::Forms::Button();
			this->btnLessThanOrEqual = gcnew System::Windows::Forms::Button();
			this->btnLessThan = gcnew System::Windows::Forms::Button();
			this->btnAnd = gcnew System::Windows::Forms::Button();
			this->btnGreaterThanOrEqual = gcnew System::Windows::Forms::Button();
			this->btnGreaterThan = gcnew System::Windows::Forms::Button();
			this->btnLike = gcnew System::Windows::Forms::Button();
			this->btnNotEqual = gcnew System::Windows::Forms::Button();
			this->btnEquals = gcnew System::Windows::Forms::Button();
			this->lbxUniqueValues = gcnew System::Windows::Forms::ListBox();
			this->lbxFields = gcnew System::Windows::Forms::ListBox();
			this->ttHelp = gcnew System::Windows::Forms::ToolTip(this->components);
			this->btnNull = gcnew System::Windows::Forms::Button();
			this->btnNotNull = gcnew System::Windows::Forms::Button();
			this->SuspendLayout();
			// 
			// lblMax
			// 
			this->lblMax->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles^>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->lblMax->BackColor = System::Drawing::Color::White;
			this->lblMax->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;
			this->lblMax->Location = gcnew System::Drawing::Point(268, 217);
			this->lblMax->Name = "lblMax";
			this->lblMax->Size = gcnew System::Drawing::Size(54, 13);
			this->lblMax->TabIndex = 20;
			this->lblMax->Text = "100";
			this->lblMax->TextAlign = System::Drawing::ContentAlignment::MiddleRight;
			// 
			// lblMin
			// 
			this->lblMin->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles^>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->lblMin->BackColor = System::Drawing::Color::White;
			this->lblMin->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;
			this->lblMin->Location = gcnew System::Drawing::Point(268, 197);
			this->lblMin->Name = "lblMin";
			this->lblMin->Size = gcnew System::Drawing::Size(54, 13);
			this->lblMin->TabIndex = 15;
			this->lblMin->Text = "0";
			this->lblMin->TextAlign = System::Drawing::ContentAlignment::MiddleRight;
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Location = gcnew System::Drawing::Point(211, 217);
			this->label2->Name = "label2";
			this->label2->Size = gcnew System::Drawing::Size(54, 13);
			this->label2->TabIndex = 19;
			this->label2->Text = "Ma&ximum:";
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Location = gcnew System::Drawing::Point(211, 197);
			this->label1->Name = "label1";
			this->label1->Size = gcnew System::Drawing::Size(51, 13);
			this->label1->TabIndex = 14;
			this->label1->Text = "Mi&nimum:";
			// 
			// lblFields
			// 
			this->lblFields->AutoSize = true;
			this->lblFields->Location = gcnew System::Drawing::Point(4, 4);
			this->lblFields->Name = "lblFields";
			this->lblFields->Size = gcnew System::Drawing::Size(68, 13);
			this->lblFields->TabIndex = 0;
			this->lblFields->Text = "&Field Names:";
			// 
			// lblUniqueValues
			// 
			this->lblUniqueValues->AutoSize = true;
			this->lblUniqueValues->Location = gcnew System::Drawing::Point(211, 4);
			this->lblUniqueValues->Name = "lblUniqueValues";
			this->lblUniqueValues->Size = gcnew System::Drawing::Size(76, 13);
			this->lblUniqueValues->TabIndex = 1;
			this->lblUniqueValues->Text = "Unique Values";
			// 
			// lblSelectPrecursor
			// 
			this->lblSelectPrecursor->AutoSize = true;
			this->lblSelectPrecursor->Location = gcnew System::Drawing::Point(4, 248);
			this->lblSelectPrecursor->Name = "lblSelectPrecursor";
			this->lblSelectPrecursor->Size = gcnew System::Drawing::Size(186, 13);
			this->lblSelectPrecursor->TabIndex = 21;
			this->lblSelectPrecursor->Text = "SELECT * FROM [Attributes] WHERE";
			// 
			// rtbFilterText
			// 
			this->rtbFilterText->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles^>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom) | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->rtbFilterText->Location = gcnew System::Drawing::Point(6, 264);
			this->rtbFilterText->Name = "rtbFilterText";
			this->rtbFilterText->Size = gcnew System::Drawing::Size(316, 71);
			this->rtbFilterText->TabIndex = 22;
			this->rtbFilterText->Text = "";
			this->rtbFilterText->TextChanged += gcnew System::EventHandler(this, &SQLQueryControl::rtbFilterText_TextChanged);
			// 
			// btnGetUniqueValues
			// 
			this->btnGetUniqueValues->Enabled = false;
			this->btnGetUniqueValues->Location = gcnew System::Drawing::Point(133, 177);
			this->btnGetUniqueValues->Name = "btnGetUniqueValues";
			this->btnGetUniqueValues->Size = gcnew System::Drawing::Size(64, 52);
			this->btnGetUniqueValues->TabIndex = 13;
			this->btnGetUniqueValues->Text = "Get &Unique Values";
			this->btnGetUniqueValues->UseVisualStyleBackColor = true;
			this->btnGetUniqueValues->Click += gcnew System::EventHandler(this, &SQLQueryControl::btnGetUniqueValues_Click);
			// 
			// btnNot
			// 
			this->btnNot->Location = gcnew System::Drawing::Point(85, 206);
			this->btnNot->Name = "btnNot";
			this->btnNot->Size = gcnew System::Drawing::Size(42, 23);
			this->btnNot->TabIndex = 18;
			this->btnNot->Text = "Not";
			this->btnNot->UseVisualStyleBackColor = true;
			this->btnNot->Click += gcnew System::EventHandler(this, &SQLQueryControl::btnNot_Click);
			// 
			// btnParenthasis
			// 
			this->btnParenthasis->Location = gcnew System::Drawing::Point(36, 177);
			this->btnParenthasis->Name = "btnParenthasis";
			this->btnParenthasis->Size = gcnew System::Drawing::Size(27, 23);
			this->btnParenthasis->TabIndex = 11;
			this->btnParenthasis->Text = "( )";
			this->btnParenthasis->UseVisualStyleBackColor = true;
			this->btnParenthasis->Click += gcnew System::EventHandler(this, &SQLQueryControl::btnParenthasis_Click);
			// 
			// btnAsterix
			// 
			this->btnAsterix->Location = gcnew System::Drawing::Point(3, 177);
			this->btnAsterix->Name = "btnAsterix";
			this->btnAsterix->Size = gcnew System::Drawing::Size(27, 23);
			this->btnAsterix->TabIndex = 10;
			this->btnAsterix->Text = "*";
			this->btnAsterix->UseVisualStyleBackColor = true;
			this->btnAsterix->Click += gcnew System::EventHandler(this, &SQLQueryControl::btnAsterix_Click);
			// 
			// btnOr
			// 
			this->btnOr->Location = gcnew System::Drawing::Point(51, 206);
			this->btnOr->Name = "btnOr";
			this->btnOr->Size = gcnew System::Drawing::Size(27, 23);
			this->btnOr->TabIndex = 17;
			this->btnOr->Text = "Or";
			this->btnOr->UseVisualStyleBackColor = true;
			this->btnOr->Click += gcnew System::EventHandler(this, &SQLQueryControl::btnOr_Click);
			// 
			// btnLessThanOrEqual
			// 
			this->btnLessThanOrEqual->Location = gcnew System::Drawing::Point(170, 148);
			this->btnLessThanOrEqual->Name = "btnLessThanOrEqual";
			this->btnLessThanOrEqual->Size = gcnew System::Drawing::Size(27, 23);
			this->btnLessThanOrEqual->TabIndex = 8;
			this->btnLessThanOrEqual->Text = "<=";
			this->btnLessThanOrEqual->UseVisualStyleBackColor = true;
			this->btnLessThanOrEqual->Click += gcnew System::EventHandler(this, &SQLQueryControl::btnLessThanOrEqual_Click);
			// 
			// btnLessThan
			// 
			this->btnLessThan->Location = gcnew System::Drawing::Point(170, 108);
			this->btnLessThan->Name = "btnLessThan";
			this->btnLessThan->Size = gcnew System::Drawing::Size(27, 23);
			this->btnLessThan->TabIndex = 6;
			this->btnLessThan->Text = "<";
			this->btnLessThan->UseVisualStyleBackColor = true;
			this->btnLessThan->Click += gcnew System::EventHandler(this, &SQLQueryControl::btnLessThan_Click);
			// 
			// btnAnd
			// 
			this->btnAnd->Location = gcnew System::Drawing::Point(3, 206);
			this->btnAnd->Name = "btnAnd";
			this->btnAnd->Size = gcnew System::Drawing::Size(42, 23);
			this->btnAnd->TabIndex = 16;
			this->btnAnd->Text = "And";
			this->btnAnd->UseVisualStyleBackColor = true;
			this->btnAnd->Click += gcnew System::EventHandler(this, &SQLQueryControl::btnAnd_Click);
			// 
			// btnGreaterThanOrEqual
			// 
			this->btnGreaterThanOrEqual->Location = gcnew System::Drawing::Point(137, 148);
			this->btnGreaterThanOrEqual->Name = "btnGreaterThanOrEqual";
			this->btnGreaterThanOrEqual->Size = gcnew System::Drawing::Size(27, 23);
			this->btnGreaterThanOrEqual->TabIndex = 7;
			this->btnGreaterThanOrEqual->Text = ">=";
			this->btnGreaterThanOrEqual->UseVisualStyleBackColor = true;
			this->btnGreaterThanOrEqual->Click += gcnew System::EventHandler(this, &SQLQueryControl::btnGreaterThanOrEqual_Click);
			// 
			// btnGreaterThan
			// 
			this->btnGreaterThan->Location = gcnew System::Drawing::Point(170, 79);
			this->btnGreaterThan->Name = "btnGreaterThan";
			this->btnGreaterThan->Size = gcnew System::Drawing::Size(27, 23);
			this->btnGreaterThan->TabIndex = 5;
			this->btnGreaterThan->Text = ">";
			this->btnGreaterThan->UseVisualStyleBackColor = true;
			this->btnGreaterThan->Click += gcnew System::EventHandler(this, &SQLQueryControl::btnGreaterThan_Click);
			// 
			// btnLike
			// 
			this->btnLike->Location = gcnew System::Drawing::Point(71, 177);
			this->btnLike->Name = "btnLike";
			this->btnLike->Size = gcnew System::Drawing::Size(56, 23);
			this->btnLike->TabIndex = 12;
			this->btnLike->Text = "Like";
			this->btnLike->UseVisualStyleBackColor = true;
			this->btnLike->Click += gcnew System::EventHandler(this, &SQLQueryControl::btnLike_Click);
			// 
			// btnNotEqual
			// 
			this->btnNotEqual->Location = gcnew System::Drawing::Point(170, 50);
			this->btnNotEqual->Name = "btnNotEqual";
			this->btnNotEqual->Size = gcnew System::Drawing::Size(27, 23);
			this->btnNotEqual->TabIndex = 4;
			this->btnNotEqual->Text = "<>";
			this->btnNotEqual->UseVisualStyleBackColor = true;
			this->btnNotEqual->Click += gcnew System::EventHandler(this, &SQLQueryControl::btnNotEqual_Click);
			// 
			// btnEquals
			// 
			this->btnEquals->Location = gcnew System::Drawing::Point(170, 21);
			this->btnEquals->Name = "btnEquals";
			this->btnEquals->Size = gcnew System::Drawing::Size(27, 23);
			this->btnEquals->TabIndex = 3;
			this->btnEquals->Text = "=";
			this->btnEquals->UseVisualStyleBackColor = true;
			this->btnEquals->Click += gcnew System::EventHandler(this, &SQLQueryControl::btnEquals_Click);
			// 
			// lbxUniqueValues
			// 
			this->lbxUniqueValues->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles^>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->lbxUniqueValues->BackColor = System::Drawing::SystemColors::Control;
			this->lbxUniqueValues->Enabled = false;
			this->lbxUniqueValues->FormattingEnabled = true;
			this->lbxUniqueValues->Location = gcnew System::Drawing::Point(214, 21);
			this->lbxUniqueValues->Name = "lbxUniqueValues";
			this->lbxUniqueValues->Size = gcnew System::Drawing::Size(108, 160);
			this->lbxUniqueValues->TabIndex = 9;
			this->lbxUniqueValues->DoubleClick += gcnew System::EventHandler(this, &SQLQueryControl::lbxUniqueValues_DoubleClick);
			// 
			// lbxFields
			// 
			this->lbxFields->FormattingEnabled = true;
			this->lbxFields->Location = gcnew System::Drawing::Point(3, 21);
			this->lbxFields->Name = "lbxFields";
			this->lbxFields->Size = gcnew System::Drawing::Size(161, 121);
			this->lbxFields->TabIndex = 2;
			this->lbxFields->SelectedIndexChanged += gcnew System::EventHandler(this, &SQLQueryControl::lbxFields_SelectedIndexChanged);
			this->lbxFields->DoubleClick += gcnew System::EventHandler(this, &SQLQueryControl::lbxFields_DoubleClick);
			// 
			// btnNull
			// 
			this->btnNull->Location = gcnew System::Drawing::Point(3, 148);
			this->btnNull->Name = "btnNull";
			this->btnNull->Size = gcnew System::Drawing::Size(49, 23);
			this->btnNull->TabIndex = 23;
			this->btnNull->Text = "Is Null";
			this->btnNull->UseVisualStyleBackColor = true;
			this->btnNull->Click += gcnew System::EventHandler(this, &SQLQueryControl::btnNull_Click);
			// 
			// btnNotNull
			// 
			this->btnNotNull->Location = gcnew System::Drawing::Point(58, 148);
			this->btnNotNull->Name = "btnNotNull";
			this->btnNotNull->Size = gcnew System::Drawing::Size(69, 23);
			this->btnNotNull->TabIndex = 24;
			this->btnNotNull->Text = "Is Not Null";
			this->btnNotNull->UseVisualStyleBackColor = true;
			this->btnNotNull->Click += gcnew System::EventHandler(this, &SQLQueryControl::btnNotNull_Click);
			// 
			// SQLQueryControl
			// 
			this->AutoScaleDimensions = gcnew System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->Controls->Add(this->btnNotNull);
			this->Controls->Add(this->btnNull);
			this->Controls->Add(this->lblMax);
			this->Controls->Add(this->lblMin);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->label1);
			this->Controls->Add(this->lblFields);
			this->Controls->Add(this->lblUniqueValues);
			this->Controls->Add(this->lblSelectPrecursor);
			this->Controls->Add(this->rtbFilterText);
			this->Controls->Add(this->btnGetUniqueValues);
			this->Controls->Add(this->btnNot);
			this->Controls->Add(this->btnParenthasis);
			this->Controls->Add(this->btnAsterix);
			this->Controls->Add(this->btnOr);
			this->Controls->Add(this->btnLessThanOrEqual);
			this->Controls->Add(this->btnLessThan);
			this->Controls->Add(this->btnAnd);
			this->Controls->Add(this->btnGreaterThanOrEqual);
			this->Controls->Add(this->btnGreaterThan);
			this->Controls->Add(this->btnLike);
			this->Controls->Add(this->btnNotEqual);
			this->Controls->Add(this->btnEquals);
			this->Controls->Add(this->lbxUniqueValues);
			this->Controls->Add(this->lbxFields);
			this->Name = "SQLQueryControl";
			this->Size = gcnew System::Drawing::Size(325, 338);
			this->ResumeLayout(false);
			this->PerformLayout();

		}

		void SQLQueryControl::rtbFilterText_TextChanged(Object ^sender, EventArgs ^e)
		{
			ExpressionTextChanged(this, gcnew EventArgs());
		}

		String ^SQLQueryControl::ExpressionText::get()
		{
			return rtbFilterText->Text;
		}

		void SQLQueryControl::ExpressionText::set(String ^value)
		{
			rtbFilterText->Text = value;
		}

		void SQLQueryControl::lbxUniqueValues_DoubleClick(Object ^sender, EventArgs ^e)
		{
			rtbFilterText->SelectedText = lbxUniqueValues->SelectedItem.ToString() + " ";
		}

		SQLQueryControl::SQLQueryControl()
		{
			InitializeComponent();
		}

		SQLQueryControl::SQLQueryControl(DataTable ^table)
		{
			_table = table;
			UpdateFields();
		}

		DataTable ^SQLQueryControl::Table::get()
		{
			return _table;
		}

		void SQLQueryControl::Table::set(DataTable ^value)
		{
			_table = value;
			if (_table != nullptr)
			{
				UpdateFields();
			}
		}

		void SQLQueryControl::UpdateFields()
		{
			lbxFields->SuspendLayout();
			lbxFields->Items->Clear();
			for each (DataColumn ^dc in _table->Columns)
			{
				lbxFields->Items->Add(dc->ColumnName);
			}
			lbxFields->ResumeLayout();
		}

		String ^SQLQueryControl::Text::get()
		{
			return rtbFilterText->Text;
		}

		void SQLQueryControl::Text::set(String ^value)
		{
			rtbFilterText->Text = value;
		}

		void SQLQueryControl::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void SQLQueryControl::lbxFields_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
			btnGetUniqueValues->Enabled = true;
			String ^field = dynamic_cast<String^>(lbxFields->SelectedItem);
			if (field == nullptr)
			{
				return;
			}
			Type ^tp = _table->Columns[field].DataType;
			ArrayList ^values = gcnew ArrayList();
			for each (DataRow ^dr in _table->Rows)
			{
				if (!(dynamic_cast<DBNull^>(dr[field]) != nullptr))
				{
					values->Add(dr[field]);
				}
			}
			values->Sort();
			lblMin->Text = values[0]->ToString();
			lblMax->Text = values[values->Count - 1]->ToString();

		}

		void SQLQueryControl::btnGetUniqueValues_Click(Object ^sender, EventArgs ^e)
		{
			// Sorting should be done as the original objects, not as strings.
			ArrayList ^lst = gcnew ArrayList();
			String ^fieldName = lbxFields->SelectedItem.ToString();
			for each (DataRow ^dr in _table->Rows)
			{
				if (dynamic_cast<DBNull^>(dr[fieldName]) != nullptr)
				{
					continue;
				}
				if (lst->Contains(dr[fieldName]))
				{
					continue;
				}
				lst->Add(dr[fieldName]);
			}
			lst->Sort();
			List<String^> ^text = gcnew List<String^>();
			bool isString = (_table->Columns[fieldName]->DataType == String::typeid);
			for each (Object ^o in lst)
			{
				if (isString)
				{
					text->Add("'" + (safe_cast<String^>(o))->Replace("'", "''") + "'");
				}
				else
				{
					text->Add(o->ToString());
				}
			}
			lbxUniqueValues->SuspendLayout();
			lbxUniqueValues->Items->Clear();
			lbxUniqueValues->Items->AddRange(text->ToArray());
			lbxUniqueValues->ResumeLayout();
			lbxUniqueValues->Enabled = true;
			lbxUniqueValues->BackColor = Color::White;
			btnGetUniqueValues->Enabled = false;

		}

		void SQLQueryControl::btnEquals_Click(Object ^sender, EventArgs ^e)
		{
			rtbFilterText->SelectedText = "= ";
		}

		void SQLQueryControl::btnNotEqual_Click(Object ^sender, EventArgs ^e)
		{
			rtbFilterText->SelectedText = "<> ";
		}

		void SQLQueryControl::btnLike_Click(Object ^sender, EventArgs ^e)
		{
			rtbFilterText->SelectedText = "LIKE ";
		}

		void SQLQueryControl::btnGreaterThan_Click(Object ^sender, EventArgs ^e)
		{
			rtbFilterText->SelectedText = "> ";
		}

		void SQLQueryControl::btnGreaterThanOrEqual_Click(Object ^sender, EventArgs ^e)
		{
			rtbFilterText->SelectedText = ">= ";
		}

		void SQLQueryControl::btnAnd_Click(Object ^sender, EventArgs ^e)
		{
			rtbFilterText->SelectedText = "AND ";
		}

		void SQLQueryControl::btnLessThan_Click(Object ^sender, EventArgs ^e)
		{
			rtbFilterText->SelectedText = "< ";
		}

		void SQLQueryControl::btnLessThanOrEqual_Click(Object ^sender, EventArgs ^e)
		{
			rtbFilterText->SelectedText = "<= ";
		}

		void SQLQueryControl::btnOr_Click(Object ^sender, EventArgs ^e)
		{
			rtbFilterText->SelectedText = "OR ";
		}

		void SQLQueryControl::btnAsterix_Click(Object ^sender, EventArgs ^e)
		{
			rtbFilterText->SelectedText = "*";
		}

		void SQLQueryControl::btnParenthasis_Click(Object ^sender, EventArgs ^e)
		{
			String ^str = rtbFilterText->SelectedText;
			str = "(" + str + ")";
			rtbFilterText->SelectedText = str;
		}

		void SQLQueryControl::btnNot_Click(Object ^sender, EventArgs ^e)
		{
			rtbFilterText->SelectedText = "NOT ";
		}

		void SQLQueryControl::lbxFields_DoubleClick(Object ^sender, EventArgs ^e)
		{
			rtbFilterText->SelectedText = "[" + lbxFields->SelectedItem + "] ";
		}

		void SQLQueryControl::btnNull_Click(Object ^sender, EventArgs ^e)
		{
			rtbFilterText->SelectedText = " is Null";
		}

		void SQLQueryControl::btnNotNull_Click(Object ^sender, EventArgs ^e)
		{
			String ^str = rtbFilterText->SelectedText;
			if (str->Length == 0)
			{
				str = rtbFilterText->Text;
				str = "NOT ((" + str + ") is Null)";
				rtbFilterText->Text = str;
			}
			else
			{
				str = "NOT ((" + str + ") is Null)";
				rtbFilterText->SelectedText = str;
			}


		}
	}
}
