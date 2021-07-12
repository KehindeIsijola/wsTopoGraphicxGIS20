#include "InputBox.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::Text;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Components;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		void InputBox::InitializeComponent()
		{
			this->lblMessageText = gcnew System::Windows::Forms::Label();
			this->txtInput = gcnew System::Windows::Forms::TextBox();
			this->cmdOk = gcnew System::Windows::Forms::Button();
			this->cmdCancel = gcnew System::Windows::Forms::Button();
			this->SuspendLayout();
			// 
			// lblMessageText
			// 
			this->lblMessageText->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->lblMessageText->AutoSize = true;
			this->lblMessageText->Font = gcnew System::Drawing::Font("Tahoma", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->lblMessageText->Location = System::Drawing::Point(12, 13);
			this->lblMessageText->Name = "lblMessageText";
			this->lblMessageText->Size = System::Drawing::Size(75, 13);
			this->lblMessageText->TabIndex = 0;
			this->lblMessageText->Text = "Enter a value:";
			// 
			// txtInput
			// 
			this->txtInput->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->txtInput->Location = System::Drawing::Point(12, 39);
			this->txtInput->Name = "txtInput";
			this->txtInput->Size = System::Drawing::Size(340, 20);
			this->txtInput->TabIndex = 1;
			// 
			// cmdOk
			// 
			this->cmdOk->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->cmdOk->BackColor = System::Drawing::Color::Transparent;
			this->cmdOk->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->cmdOk->Font = gcnew System::Drawing::Font("Tahoma", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->cmdOk->Location = System::Drawing::Point(196, 79);
			this->cmdOk->Name = "cmdOk";
			this->cmdOk->Size = System::Drawing::Size(75, 23);
			this->cmdOk->TabIndex = 2;
			this->cmdOk->Text = "OK";
			this->cmdOk->UseVisualStyleBackColor = false;
			this->cmdOk->Click += gcnew System::EventHandler(this, &InputBox::cmdOk_Click);
			// 
			// cmdCancel
			// 
			this->cmdCancel->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->cmdCancel->BackColor = System::Drawing::Color::Transparent;
			this->cmdCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->cmdCancel->Font = gcnew System::Drawing::Font("Tahoma", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->cmdCancel->Location = System::Drawing::Point(277, 79);
			this->cmdCancel->Name = "cmdCancel";
			this->cmdCancel->Size = System::Drawing::Size(75, 23);
			this->cmdCancel->TabIndex = 3;
			this->cmdCancel->Text = "&Cancel";
			this->cmdCancel->UseVisualStyleBackColor = false;
			this->cmdCancel->Click += gcnew System::EventHandler(this, &InputBox::cmdCancel_Click);
			// 
			// InputBox
			// 
			this->AcceptButton = this->cmdOk;
			this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->CancelButton = this->cmdCancel;
			this->ClientSize = System::Drawing::Size(364, 114);
			this->Controls->Add(this->cmdCancel);
			this->Controls->Add(this->cmdOk);
			this->Controls->Add(this->txtInput);
			this->Controls->Add(this->lblMessageText);
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = "InputBox";
			this->ShowIcon = false;
			this->Text = "Enter a Value";
			this->ResumeLayout(false);
			this->PerformLayout();

		}

		InputBox::InputBox()
		{
			InitializeComponent();
		}

		InputBox::InputBox(String ^text) : InputBox()
		{
			lblMessageText->Text = text;
			_validation = ValidationTypes::None;
		}

		InputBox::InputBox(String ^text, String ^caption) : InputBox()
		{
			lblMessageText->Text = text;
			_validation = ValidationTypes::None;
			Text = caption;
		}

		InputBox::InputBox(String ^text, String ^caption, ValidationTypes ^validation) : InputBox()
		{
			lblMessageText->Text = text;
			_validation = validation;
			Text = caption;
		}

		InputBox::InputBox(String ^text, String ^caption, ValidationTypes ^validation, Icon ^icon) : InputBox()
		{
			lblMessageText->Text = text;
			_validation = validation;
			Text = caption;
			ShowIcon = true;
			Icon = icon;
		}

		InputBox::InputBox(Form ^owner, String ^text) : InputBox()
		{
			this->Owner = owner;

			lblMessageText->Text = text;
		}

		InputBox::InputBox(Form ^owner, String ^text, String ^caption) : InputBox()
		{
			this->Owner = owner;

			lblMessageText->Text = text;
			Text = caption;
		}

		InputBox::InputBox(Form ^owner, String ^text, String ^caption, ValidationTypes ^validation) : InputBox()
		{
			this->Owner = owner;

			lblMessageText->Text = text;
			Text = caption;
			_validation = validation;
		}

		InputBox::InputBox(Form ^owner, String ^text, String ^caption, ValidationTypes ^validation, Icon ^icon) : InputBox()
		{
			this->Owner = owner;
			_validation = validation;
			lblMessageText->Text = text;
			Text = caption;
			ShowIcon = true;
			Icon = icon;
		}

		String ^InputBox::Result::get()
		{
			return txtInput->Text;
		}

		ValidationTypes ^InputBox::Validation::get()
		{
			return _validation;
		}

		void InputBox::Validation::set(ValidationTypes ^value)
		{
			_validation = value;
		}

		void InputBox::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void InputBox::cmdCancel_Click(Object ^sender, EventArgs ^e)
		{
			this->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->Close();
		}

		void InputBox::cmdOk_Click(Object ^sender, EventArgs ^e)
		{
			// Parse the value entered in the text box.  If the value doesn't match the criteria, don't
			// allow the user to exit the dialog by pressing ok.
			switch (_validation)
			{
				case ValidationTypes::Byte:
					if (Global::IsByte(txtInput->Text) == false)
					{
						LogManager::DefaultLogManager::LogMessageBox(MessageStrings::ParseFailed_S->Replace("%S", "byte"));
						return;
					}
					break;
				case ValidationTypes::Double:
					if (Global::IsDouble(txtInput->Text) == false)
					{
						LogManager::DefaultLogManager::LogMessageBox(MessageStrings::ParseFailed_S->Replace("%S", "double"));
						return;
					}
					break;
				case ValidationTypes::Float:
					if (Global::IsFloat(txtInput->Text) == false)
					{
						LogManager::DefaultLogManager::LogMessageBox(MessageStrings::ParseFailed_S->Replace("%S", "float"));
						return;
					}
					break;
				case ValidationTypes::Integer:
					if (Global::IsInteger(txtInput->Text) == false)
					{
						LogManager::DefaultLogManager::LogMessageBox(MessageStrings::ParseFailed_S->Replace("%S", "integer"));
						return;
					}
					break;
				case ValidationTypes::PositiveDouble:
					if (Global::IsDouble(txtInput->Text) == false)
					{
						LogManager::DefaultLogManager::LogMessageBox(MessageStrings::ParseFailed_S->Replace("%S", "double"));
						return;
					}
					else
					{
						if (Global::GetDouble(txtInput->Text) < 0)
						{
							LogManager::DefaultLogManager::LogMessageBox(MessageStrings::ParseFailed_S->Replace("%S", "positive double"));
							return;
						}
					}
					break;
				case ValidationTypes::PositiveFloat:
					if (Global::IsFloat(txtInput->Text) == false)
					{
						LogManager::DefaultLogManager::LogMessageBox(MessageStrings::ParseFailed_S->Replace("%S", "float"));
						return;
					}
					else
					{
						if (Global::GetFloat(txtInput->Text) < 0)
						{
							LogManager::DefaultLogManager::LogMessageBox(MessageStrings::ParseFailed_S->Replace("%S", "positive float"));
							return;
						}
					}
					break;
				case ValidationTypes::PositiveInteger:
					if (Global::IsInteger(txtInput->Text) == false)
					{
						LogManager::DefaultLogManager::LogMessageBox(MessageStrings::ParseFailed_S->Replace("%S", "integer"));
						return;
					}
					else
					{
						if (Global::GetInteger(txtInput->Text) < 0)
						{
							LogManager::DefaultLogManager::LogMessageBox(MessageStrings::ParseFailed_S->Replace("%S", "positive integer"));
							return;
						}
					}
					break;
				case ValidationTypes::PositiveShort:
					if (Global::IsShort(txtInput->Text) == false)
					{
						LogManager::DefaultLogManager::LogMessageBox(MessageStrings::ParseFailed_S->Replace("%S", "short"));
						return;
					}
					else
					{
						if (Global::GetShort(txtInput->Text) < 0)
						{
							LogManager::DefaultLogManager::LogMessageBox(MessageStrings::ParseFailed_S->Replace("%S", "positive short"));
							return;
						}
					}
					break;
			}
			this->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->Close();
		}
	}
}
