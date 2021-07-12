//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "MapWindow.Forms.AddNewColum.h"

namespace MapWindow
{
	namespace Forms
	{

		void AddNewColum::setName(const std::wstring &value)
		{
			_name = value;
		}

		std::wstring AddNewColum::getName() const
		{
			return _name;
		}

		void AddNewColum::setType(const std::type_info &value)
		{
			_type = value;
		}

		std::type_info AddNewColum::getType() const
		{
			return _type;
		}

		void AddNewColum::setSize(int value)
		{
			_size = value;
		}

		int AddNewColum::getSize() const
		{
			return _size;
		}

		AddNewColum::AddNewColum()
		{
			InitializeComponent();
			dialogButtons1->OkClicked += btnOk_Click;
			dialogButtons1->CancelClicked += btnCancel_Click;
		}

		void AddNewColum::btnOk_Click(std::any sender, EventArgs *e)
		{
			_name = txtName->Text;
			std::wstring type = static_cast<std::wstring>(cmbType->SelectedItem);
//C# TO C++ CONVERTER NOTE: The following 'switch' operated on a string variable and was converted to C++ 'if-else' logic:
//			switch (type)
//ORIGINAL LINE: case ("Double"):
			if (type == (L"Double"))
			{
					_type = double::typeid;
			}
//ORIGINAL LINE: case ("String"):
			else if (type == (L"String"))
			{
					_type = std::wstring::typeid;
			}
//ORIGINAL LINE: case ("int"):
			else if (type == (L"int"))
			{
					_type = int::typeid;
			}
			else
			{
					_type = double::typeid;
			}
			_size = static_cast<int>(nudSize->Value);
			DialogResult = System::Windows::Forms::DialogResult::OK;
		}

		void AddNewColum::btnCancel_Click(std::any sender, EventArgs *e)
		{
			Hide();
		}

		void AddNewColum::Dispose(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void AddNewColum::InitializeComponent()
		{
			System::ComponentModel::ComponentResourceManager *resources = new System::ComponentModel::ComponentResourceManager(AddNewColum::typeid);
			this->lblName = new System::Windows::Forms::Label();
			this->lblType = new System::Windows::Forms::Label();
			this->lblSize = new System::Windows::Forms::Label();
			this->txtName = new System::Windows::Forms::TextBox();
			this->cmbType = new System::Windows::Forms::ComboBox();
			this->nudSize = new System::Windows::Forms::NumericUpDown();
			this->dialogButtons1 = new MapWindow::Components->DialogButtons();
			(static_cast<System::ComponentModel::ISupportInitialize*>(this->nudSize))->BeginInit();
			this->SuspendLayout();
			// 
			// lblName
			// 
			this->lblName->AutoSize = true;
			this->lblName->Location = new System::Drawing::Point(13, 24);
			this->lblName->Name = L"lblName";
			this->lblName->Size = new System::Drawing::Size(60, 13);
			this->lblName->TabIndex = 0;
			this->lblName->Text = L"Field Name";
			// 
			// lblType
			// 
			this->lblType->AutoSize = true;
			this->lblType->Location = new System::Drawing::Point(13, 67);
			this->lblType->Name = L"lblType";
			this->lblType->Size = new System::Drawing::Size(57, 13);
			this->lblType->TabIndex = 1;
			this->lblType->Text = L"Data Type";
			// 
			// lblSize
			// 
			this->lblSize->AutoSize = true;
			this->lblSize->Location = new System::Drawing::Point(13, 115);
			this->lblSize->Name = L"lblSize";
			this->lblSize->Size = new System::Drawing::Size(27, 13);
			this->lblSize->TabIndex = 2;
			this->lblSize->Text = L"Size";
			// 
			// txtName
			// 
			this->txtName->Location = new System::Drawing::Point(79, 17);
			this->txtName->Name = L"txtName";
			this->txtName->Size = new System::Drawing::Size(185, 20);
			this->txtName->TabIndex = 3;
			// 
			// cmbType
			// 
			this->cmbType->FormattingEnabled = true;
			this->cmbType->Items->AddRange({L"Double", L"String", L"Integer"});
			this->cmbType->Location = new System::Drawing::Point(76, 64);
			this->cmbType->Name = L"cmbType";
			this->cmbType->Size = new System::Drawing::Size(185, 21);
			this->cmbType->TabIndex = 4;
			this->cmbType->Text = L"Select One";
			// 
			// nudSize
			// 
			this->nudSize->Location = new System::Drawing::Point(76, 115);
			this->nudSize->Name = L"nudSize";
			this->nudSize->Size = new System::Drawing::Size(185, 20);
			this->nudSize->TabIndex = 5;
			this->nudSize->Value = Decimal({10, 0, 0, 0});
			// 
			// dialogButtons1
			// 
			this->dialogButtons1->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->dialogButtons1->Location = new System::Drawing::Point(0, 188);
			this->dialogButtons1->Name = L"dialogButtons1";
			this->dialogButtons1->Size = new System::Drawing::Size(274, 25);
			this->dialogButtons1->TabIndex = 6;
			// 
			// AddNewColum
			// 
			this->AutoScaleDimensions = new System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = new System::Drawing::Size(274, 213);
			this->Controls->Add(this->dialogButtons1);
			this->Controls->Add(this->nudSize);
			this->Controls->Add(this->cmbType);
			this->Controls->Add(this->txtName);
			this->Controls->Add(this->lblSize);
			this->Controls->Add(this->lblType);
			this->Controls->Add(this->lblName);
			this->Icon = (static_cast<System::Drawing::Icon*>(resources->GetObject(L"$this.Icon")));
			this->setName(L"AddNewColum");

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
