#include "TopoGraphicxGIS.Forms.AddNewColum.h"

using namespace System;
using namespace System::Windows::Forms;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		void AddNewColum::Name::set(String ^value)
		{
			_name = value;
		}

		String ^AddNewColum::Name::get()
		{
			return _name;
		}

		void AddNewColum::Type::set(System::Type ^value)
		{
			_type = value;
		}

		System::Type ^AddNewColum::Type::get()
		{
			return _type;
		}

		void AddNewColum::Size::set(int value)
		{
			_size = value;
		}

		int AddNewColum::Size::get()
		{
			return _size;
		}

		AddNewColum::AddNewColum()
		{
			InitializeComponent();
			dialogButtons1->OkClicked += btnOk_Click;
			dialogButtons1->CancelClicked += btnCancel_Click;
		}

		void AddNewColum::btnOk_Click(Object ^sender, EventArgs ^e)
		{
			_name = txtName->Text;
			String ^type = Convert::ToString(cmbType->SelectedItem);
//C# TO C++ CONVERTER NOTE: The following 'switch' operated on a string variable and was converted to C++ 'if-else' logic:
//			switch (type)
//ORIGINAL LINE: case ("Double"):
			if (type == ("Double"))
			{
					_type = double::typeid;
			}
//ORIGINAL LINE: case ("String"):
			else if (type == ("String"))
			{
					_type = String::typeid;
			}
//ORIGINAL LINE: case ("int"):
			else if (type == ("int"))
			{
					_type = int::typeid;
			}
			else
			{
					_type = double::typeid;
			}
			_size = Convert::ToInt32(nudSize->Value);
			DialogResult = System::Windows::Forms::DialogResult::OK;
		}

		void AddNewColum::btnCancel_Click(Object ^sender, EventArgs ^e)
		{
			Hide();
		}

		void AddNewColum::DisposeObject(bool disposing)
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
			System::ComponentModel::ComponentResourceManager ^resources = gcnew System::ComponentModel::ComponentResourceManager(AddNewColum::typeid);
			this->lblName = gcnew System::Windows::Forms::Label();
			this->lblType = gcnew System::Windows::Forms::Label();
			this->lblSize = gcnew System::Windows::Forms::Label();
			this->txtName = gcnew System::Windows::Forms::TextBox();
			this->cmbType = gcnew System::Windows::Forms::ComboBox();
			this->nudSize = gcnew System::Windows::Forms::NumericUpDown();
			this->dialogButtons1 = gcnew TopoGraphicxGIS::Components->DialogButtons();
			(safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudSize))->BeginInit();
			this->SuspendLayout();
			// 
			// lblName
			// 
			this->lblName->AutoSize = true;
			this->lblName->Location = System::Drawing::Point(13, 24);
			this->lblName->Name = "lblName";
			this->lblName->Size = System::Drawing::Size(60, 13);
			this->lblName->TabIndex = 0;
			this->lblName->Text = "Field Name";
			// 
			// lblType
			// 
			this->lblType->AutoSize = true;
			this->lblType->Location = System::Drawing::Point(13, 67);
			this->lblType->Name = "lblType";
			this->lblType->Size = System::Drawing::Size(57, 13);
			this->lblType->TabIndex = 1;
			this->lblType->Text = "Data Type";
			// 
			// lblSize
			// 
			this->lblSize->AutoSize = true;
			this->lblSize->Location = System::Drawing::Point(13, 115);
			this->lblSize->Name = "lblSize";
			this->lblSize->Size = System::Drawing::Size(27, 13);
			this->lblSize->TabIndex = 2;
			this->lblSize->Text = "Size";
			// 
			// txtName
			// 
			this->txtName->Location = System::Drawing::Point(79, 17);
			this->txtName->Name = "txtName";
			this->txtName->Size = System::Drawing::Size(185, 20);
			this->txtName->TabIndex = 3;
			// 
			// cmbType
			// 
			this->cmbType->FormattingEnabled = true;
			this->cmbType->Items->AddRange(gcnew array<System::Object^>(3) {"Double", "String", "Integer"});
			this->cmbType->Location = System::Drawing::Point(76, 64);
			this->cmbType->Name = "cmbType";
			this->cmbType->Size = System::Drawing::Size(185, 21);
			this->cmbType->TabIndex = 4;
			this->cmbType->Text = "Select One";
			// 
			// nudSize
			// 
			this->nudSize->Location = System::Drawing::Point(76, 115);
			this->nudSize->Name = "nudSize";
			this->nudSize->Size = System::Drawing::Size(185, 20);
			this->nudSize->TabIndex = 5;
			this->nudSize->Value = System::Decimal(gcnew array<int>(4) {10, 0, 0, 0});
			// 
			// dialogButtons1
			// 
			this->dialogButtons1->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->dialogButtons1->Location = System::Drawing::Point(0, 188);
			this->dialogButtons1->Name = "dialogButtons1";
			this->dialogButtons1->Size = System::Drawing::Size(274, 25);
			this->dialogButtons1->TabIndex = 6;
			// 
			// AddNewColum
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(274, 213);
			this->Controls->Add(this->dialogButtons1);
			this->Controls->Add(this->nudSize);
			this->Controls->Add(this->cmbType);
			this->Controls->Add(this->txtName);
			this->Controls->Add(this->lblSize);
			this->Controls->Add(this->lblType);
			this->Controls->Add(this->lblName);
			this->Icon = (safe_cast<System::Drawing::Icon^>(resources->GetObject("$this.Icon")));
			this->Name = "AddNewColum";
			this->Text = "Create Field";
			(safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudSize))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
	}
}
