//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "AddCustomSymbolDialog.h"

using namespace MapWindow::Drawing;
namespace MapWindow
{
	namespace Forms
	{

		void AddCustomSymbolDialog::InitializeComponent()
		{
			this->_btnCancel = new System::Windows::Forms::Button();
			this->_btnOk = new System::Windows::Forms::Button();
			this->_lblName = new System::Windows::Forms::Label();
			this->_lblCategory = new System::Windows::Forms::Label();
			this->_cmbSymbolCategory = new System::Windows::Forms::ComboBox();
			this->_txtSymbolName = new System::Windows::Forms::TextBox();
			this->SuspendLayout();
			// 
			// _btnCancel
			// 
			this->_btnCancel->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->_btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->_btnCancel->Location = new System::Drawing::Point(91, 121);
			this->_btnCancel->Name = L"_btnCancel";
			this->_btnCancel->Size = new System::Drawing::Size(52, 24);
			this->_btnCancel->TabIndex = 5;
			this->_btnCancel->Text = L"Cancel";
			this->_btnCancel->UseVisualStyleBackColor = true;
			this->_btnCancel->Click += new System::EventHandler(this->btnCancel_Click);
			// 
			// btnOK
			// 
			this->_btnOk->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->_btnOk->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->_btnOk->Location = new System::Drawing::Point(149, 121);
			this->_btnOk->Name = L"_btnOk";
			this->_btnOk->Size = new System::Drawing::Size(52, 24);
			this->_btnOk->TabIndex = 6;
			this->_btnOk->Text = L"&Ok";
			this->_btnOk->UseVisualStyleBackColor = true;
			this->_btnOk->Click += new System::EventHandler(this->btnOK_Click);
			// 
			// lblName
			// 
			this->_lblName->AutoSize = true;
			this->_lblName->Location = new System::Drawing::Point(12, 12);
			this->_lblName->Name = L"_lblName";
			this->_lblName->Size = new System::Drawing::Size(72, 13);
			this->_lblName->TabIndex = 7;
			this->_lblName->Text = L"Symbol Name";
			// 
			// lblCategory
			// 
			this->_lblCategory->AutoSize = true;
			this->_lblCategory->Location = new System::Drawing::Point(12, 65);
			this->_lblCategory->Name = L"_lblCategory";
			this->_lblCategory->Size = new System::Drawing::Size(110, 13);
			this->_lblCategory->TabIndex = 8;
			this->_lblCategory->Text = L"Map Symbol Category";
			// 
			// cmbSymbolCategory
			// 
			this->_cmbSymbolCategory->FormattingEnabled = true;
			this->_cmbSymbolCategory->Location = new System::Drawing::Point(15, 81);
			this->_cmbSymbolCategory->Name = L"_cmbSymbolCategory";
			this->_cmbSymbolCategory->Size = new System::Drawing::Size(186, 21);
			this->_cmbSymbolCategory->TabIndex = 9;
			// 
			// txtSymbolName
			// 
			this->_txtSymbolName->Location = new System::Drawing::Point(15, 28);
			this->_txtSymbolName->Name = L"_txtSymbolName";
			this->_txtSymbolName->Size = new System::Drawing::Size(186, 20);
			this->_txtSymbolName->TabIndex = 10;
			// 
			// AddCustomSymbolDialog
			// 
			this->AutoScaleDimensions = new System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = new System::Drawing::Size(214, 156);
			this->Controls->Add(this->_txtSymbolName);
			this->Controls->Add(this->_cmbSymbolCategory);
			this->Controls->Add(this->_lblCategory);
			this->Controls->Add(this->_lblName);
			this->Controls->Add(this->_btnOk);
			this->Controls->Add(this->_btnCancel);
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->MinimumSize = new System::Drawing::Size(193, 171);
			this->Name = L"AddCustomSymbolDialog";
			this->ShowIcon = false;
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Add to Custom Symbols";
			this->ResumeLayout(false);
			this->PerformLayout();

		}

		AddCustomSymbolDialog::AddCustomSymbolDialog(std::vector<std::wstring> &symbolCategories, IFeatureSymbolizer *symbolizer) : _categories(symbolCategories), _symbolizer(symbolizer)
		{
			InitializeComponent();

			UpdateCategories();

		}

		CustomSymbolizer *AddCustomSymbolDialog::getCustomSymbolizer() const
		{
			return _customSymbolizer;
		}

		void AddCustomSymbolDialog::UpdateCategories()
		{
			//the default new category will be called 'My Symbols'.
			if (!std::find(_categories.begin(), _categories.end(), L"My Symbols") != _categories.end())
			{
				_categories.Insert(0, L"My Symbols");
			}

			_cmbSymbolCategory->SuspendLayout();
			_cmbSymbolCategory->Items->Clear();
			for (auto cat : _categories)
			{
				_cmbSymbolCategory->Items->Add(cat);
			}
			_cmbSymbolCategory->SelectedIndex = 0;
			_cmbSymbolCategory->ResumeLayout();
		}

		CustomSymbolizer *AddCustomSymbolDialog::CreateCustomSymbolizer()
		{
			CustomSymbolizer *custSym = nullptr;
			if (dynamic_cast<PointSymbolizer*>(_symbolizer) != nullptr)
			{
				custSym = new CustomPointSymbolizer();
			}
			else if (dynamic_cast<LineSymbolizer*>(_symbolizer) != nullptr)
			{
				custSym = new CustomLineSymbolizer();
			}
			else if (dynamic_cast<PolygonSymbolizer*>(_symbolizer) != nullptr)
			{
				custSym = new CustomPolygonSymbolizer();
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

		void AddCustomSymbolDialog::Dispose(bool disposing)
		{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
