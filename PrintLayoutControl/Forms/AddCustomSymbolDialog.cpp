#include "AddCustomSymbolDialog.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		void AddCustomSymbolDialog::InitializeComponent()
		{
			this->_btnCancel = gcnew System::Windows::Forms::Button();
			this->_btnOk = gcnew System::Windows::Forms::Button();
			this->_lblName = gcnew System::Windows::Forms::Label();
			this->_lblCategory = gcnew System::Windows::Forms::Label();
			this->_cmbSymbolCategory = gcnew System::Windows::Forms::ComboBox();
			this->_txtSymbolName = gcnew System::Windows::Forms::TextBox();
			this->SuspendLayout();
			// 
			// _btnCancel
			// 
			this->_btnCancel->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->_btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->_btnCancel->Location = System::Drawing::Point(91, 121);
			this->_btnCancel->Name = "_btnCancel";
			this->_btnCancel->Size = System::Drawing::Size(52, 24);
			this->_btnCancel->TabIndex = 5;
			this->_btnCancel->Text = "Cancel";
			this->_btnCancel->UseVisualStyleBackColor = true;
			this->_btnCancel->Click += gcnew System::EventHandler(this, &AddCustomSymbolDialog::btnCancel_Click);
			// 
			// btnOK
			// 
			this->_btnOk->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->_btnOk->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->_btnOk->Location = System::Drawing::Point(149, 121);
			this->_btnOk->Name = "_btnOk";
			this->_btnOk->Size = System::Drawing::Size(52, 24);
			this->_btnOk->TabIndex = 6;
			this->_btnOk->Text = "&Ok";
			this->_btnOk->UseVisualStyleBackColor = true;
			this->_btnOk->Click += gcnew System::EventHandler(this, &AddCustomSymbolDialog::btnOK_Click);
			// 
			// lblName
			// 
			this->_lblName->AutoSize = true;
			this->_lblName->Location = System::Drawing::Point(12, 12);
			this->_lblName->Name = "_lblName";
			this->_lblName->Size = System::Drawing::Size(72, 13);
			this->_lblName->TabIndex = 7;
			this->_lblName->Text = "Symbol Name";
			// 
			// lblCategory
			// 
			this->_lblCategory->AutoSize = true;
			this->_lblCategory->Location = System::Drawing::Point(12, 65);
			this->_lblCategory->Name = "_lblCategory";
			this->_lblCategory->Size = System::Drawing::Size(110, 13);
			this->_lblCategory->TabIndex = 8;
			this->_lblCategory->Text = "Map Symbol Category";
			// 
			// cmbSymbolCategory
			// 
			this->_cmbSymbolCategory->FormattingEnabled = true;
			this->_cmbSymbolCategory->Location = System::Drawing::Point(15, 81);
			this->_cmbSymbolCategory->Name = "_cmbSymbolCategory";
			this->_cmbSymbolCategory->Size = System::Drawing::Size(186, 21);
			this->_cmbSymbolCategory->TabIndex = 9;
			// 
			// txtSymbolName
			// 
			this->_txtSymbolName->Location = System::Drawing::Point(15, 28);
			this->_txtSymbolName->Name = "_txtSymbolName";
			this->_txtSymbolName->Size = System::Drawing::Size(186, 20);
			this->_txtSymbolName->TabIndex = 10;
			// 
			// AddCustomSymbolDialog
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(214, 156);
			this->Controls->Add(this->_txtSymbolName);
			this->Controls->Add(this->_cmbSymbolCategory);
			this->Controls->Add(this->_lblCategory);
			this->Controls->Add(this->_lblName);
			this->Controls->Add(this->_btnOk);
			this->Controls->Add(this->_btnCancel);
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->MinimumSize = System::Drawing::Size(193, 171);
			this->Name = "AddCustomSymbolDialog";
			this->ShowIcon = false;
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = "Add to Custom Symbols";
			this->ResumeLayout(false);
			this->PerformLayout();

		}

		AddCustomSymbolDialog::AddCustomSymbolDialog(List<String^> ^symbolCategories, IFeatureSymbolizer ^symbolizer)
		{
			InitializeComponent();
			_symbolizer = symbolizer;
			_categories = symbolCategories;

			UpdateCategories();

		}

		CustomSymbolizer ^AddCustomSymbolDialog::CustomSymbolizer::get()
		{
			return _customSymbolizer;
		}

		void AddCustomSymbolDialog::UpdateCategories()
		{
			//the default new category will be called 'My Symbols'.
			if (!_categories->Contains("My Symbols"))
			{
				_categories->Insert(0, "My Symbols");
			}

			_cmbSymbolCategory->SuspendLayout();
			_cmbSymbolCategory->Items->Clear();
			for each (String ^cat in _categories)
			{
				_cmbSymbolCategory->Items->Add(cat);
			}
			_cmbSymbolCategory->SelectedIndex = 0;
			_cmbSymbolCategory->ResumeLayout();
		}

		CustomSymbolizer ^AddCustomSymbolDialog::CreateCustomSymbolizer()
		{
			CustomSymbolizer ^custSym = nullptr;
			if (dynamic_cast<PointSymbolizer^>(_symbolizer) != nullptr)
			{
				custSym = gcnew CustomPointSymbolizer();
			}
			else if (dynamic_cast<LineSymbolizer^>(_symbolizer) != nullptr)
			{
				custSym = gcnew CustomLineSymbolizer();
			}
			else if (dynamic_cast<PolygonSymbolizer^>(_symbolizer) != nullptr)
			{
				custSym = gcnew CustomPolygonSymbolizer();
			}
			if (custSym != nullptr)
			{
				custSym->Symbolizer = _symbolizer;
				custSym->Name = _txtSymbolName->Text;
				custSym->Category = _cmbSymbolCategory->Text;
				return custSym;
			}
			return nullptr;
		}

		void AddCustomSymbolDialog::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void AddCustomSymbolDialog::btnOK_Click(Object ^sender, EventArgs ^e)
		{
			//creates the new custom symbolizer
			CustomSymbolizer ^newCustSym = CreateCustomSymbolizer();
			if (newCustSym != nullptr)
			{
				_customSymbolizer = newCustSym;
			}

			Close();
		}

		void AddCustomSymbolDialog::btnCancel_Click(Object ^sender, EventArgs ^e)
		{
			Close();
		}
	}
}
