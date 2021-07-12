#include "DoubleBox.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Windows::Forms;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		DoubleBox::DoubleBox()
		{
			InitializeComponent();
			_isValid = true;
			_invalidHelp = MessageStrings::DoubleError;
			_regularHelp = MessageStrings::DoubleHelp;
			ttHelp->SetToolTip(lblCaption, _regularHelp);
			ttHelp->SetToolTip(txtValue, _regularHelp);
			_backColorInvalid = Color::Salmon;
		}

		void DoubleBox::InitializeComponent()
		{
			this->components = gcnew System::ComponentModel::Container();
			this->lblCaption = gcnew System::Windows::Forms::Label();
			this->txtValue = gcnew System::Windows::Forms::TextBox();
			this->ttHelp = gcnew System::Windows::Forms::ToolTip(this->components);
			this->SuspendLayout();
			// 
			// lblCaption
			// 
			this->lblCaption->AutoSize = true;
			this->lblCaption->Location = gcnew System::Drawing::Point(3, 6);
			this->lblCaption->Name = "lblCaption";
			this->lblCaption->Size = gcnew System::Drawing::Size(17, 13);
			this->lblCaption->TabIndex = 0;
			this->lblCaption->Text = "X:";
			// 
			// txtValue
			// 
			this->txtValue->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles^>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->txtValue->Location = gcnew System::Drawing::Point(26, 3);
			this->txtValue->Name = "txtValue";
			this->txtValue->Size = gcnew System::Drawing::Size(238, 20);
			this->txtValue->TabIndex = 1;
			this->txtValue->TextChanged += gcnew System::EventHandler(this, &DoubleBox::txtValue_TextChanged);
			// 
			// DoubleBox
			// 
			this->AutoScaleDimensions = gcnew System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->Controls->Add(this->txtValue);
			this->Controls->Add(this->lblCaption);
			this->Name = "DoubleBox";
			this->Size = gcnew System::Drawing::Size(264, 27);
			this->ResumeLayout(false);
			this->PerformLayout();

		}

		Color ^DoubleBox::BackColorRegular::get()
		{
			return _backColorRegular;
		}

		void DoubleBox::BackColorRegular::set(Color ^value)
		{
			_backColorRegular = value;
		}

		Color ^DoubleBox::BackColorInvalid::get()
		{
			return _backColorInvalid;
		}

		void DoubleBox::BackColorInvalid::set(Color ^value)
		{
			_backColorInvalid = value;
		}

		String ^DoubleBox::Caption::get()
		{
			return lblCaption->Text;
		}

		void DoubleBox::Caption::set(String ^value)
		{
			lblCaption->Text = value;
			txtValue->Left = lblCaption->Right + 10;
			txtValue->Width = Width - txtValue->Left;
		}

		String ^DoubleBox::NumberFormat::get()
		{
			return _format;
		}

		void DoubleBox::NumberFormat::set(String ^value)
		{
			_format = value;
		}

		String ^DoubleBox::InvalidHelp::get()
		{
			return _invalidHelp;
		}

		void DoubleBox::InvalidHelp::set(String ^value)
		{
			_invalidHelp = value;
			if (_isValid == false)
			{
				ttHelp->SetToolTip(lblCaption, _invalidHelp);
				ttHelp->SetToolTip(txtValue, _invalidHelp);
			}
		}

		bool DoubleBox::IsValid::get()
		{
			return _isValid;
		}

		void DoubleBox::IsValid::set(bool value)
		{
			_isValid = value;
		}

		String ^DoubleBox::RegularHelp::get()
		{
			return _regularHelp;
		}

		void DoubleBox::RegularHelp::set(String ^value)
		{
			_regularHelp = value;
			if (IsValid)
			{
				ttHelp->SetToolTip(lblCaption, _regularHelp);
				ttHelp->SetToolTip(txtValue, _regularHelp);
			}
		}

		String ^DoubleBox::Text::get()
		{
			return txtValue->Text;
		}

		void DoubleBox::Text::set(String ^value)
		{
			txtValue->Text = value;
		}

		double DoubleBox::Value::get()
		{
			double val = 0;
			double::TryParse(txtValue->Text, val);
			return val;

		}

		void DoubleBox::Value::set(double value)
		{
			txtValue->Text = value.ToString(_format);
		}

		void DoubleBox::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void DoubleBox::OnTextChanged()
		{
			TextChanged(this, gcnew EventArgs());
		}

		void DoubleBox::OnValidChanged()
		{
			ValidChanged(this, gcnew EventArgs());
		}

		void DoubleBox::txtValue_TextChanged(Object ^sender, EventArgs ^e)
		{
			double test;
			if (double::TryParse(txtValue->Text, test) == false)
			{
				if (_isValid)
				{
					MakeInvalid();
				}
			}
			else
			{
				if (_isValid == false)
				{
					MakeValid();
				}
			}
			OnTextChanged();
		}

		void DoubleBox::MakeInvalid()
		{
			_isValid = false;
			ttHelp->SetToolTip(lblCaption, _invalidHelp);
			ttHelp->SetToolTip(txtValue, _invalidHelp);
			txtValue->BackColor = _backColorInvalid;
			OnValidChanged();
		}

		void DoubleBox::MakeValid()
		{
			_isValid = true;
			ttHelp->SetToolTip(lblCaption, _invalidHelp);
			ttHelp->SetToolTip(txtValue, _invalidHelp);
			txtValue->BackColor = _backColorRegular;
			OnValidChanged();
		}
	}
}
