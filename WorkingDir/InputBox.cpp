//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "InputBox.h"

using namespace MapWindow::Data;
using namespace MapWindow::Drawing;
using namespace MapWindow::Components;
using namespace MapWindow::Main;
namespace MapWindow
{
	namespace Forms
	{

		void InputBox::InitializeComponent()
		{
			this->lblMessageText = new System::Windows::Forms::Label();
			this->txtInput = new System::Windows::Forms::TextBox();
			this->cmdOk = new System::Windows::Forms::Button();
			this->cmdCancel = new System::Windows::Forms::Button();
			this->SuspendLayout();
			// 
			// lblMessageText
			// 
			this->lblMessageText->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->lblMessageText->AutoSize = true;
			this->lblMessageText->Font = new System::Drawing::Font(L"Tahoma", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(0)));
			this->lblMessageText->Location = new System::Drawing::Point(12, 13);
			this->lblMessageText->Name = L"lblMessageText";
			this->lblMessageText->Size = new System::Drawing::Size(75, 13);
			this->lblMessageText->TabIndex = 0;
			this->lblMessageText->Text = L"Enter a value:";
			// 
			// txtInput
			// 
			this->txtInput->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>(((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->txtInput->Location = new System::Drawing::Point(12, 39);
			this->txtInput->Name = L"txtInput";
			this->txtInput->Size = new System::Drawing::Size(340, 20);
			this->txtInput->TabIndex = 1;
			// 
			// cmdOk
			// 
			this->cmdOk->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->cmdOk->BackColor = System::Drawing::Color::Transparent;
			this->cmdOk->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->cmdOk->Font = new System::Drawing::Font(L"Tahoma", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(0)));
			this->cmdOk->Location = new System::Drawing::Point(196, 79);
			this->cmdOk->Name = L"cmdOk";
			this->cmdOk->Size = new System::Drawing::Size(75, 23);
			this->cmdOk->TabIndex = 2;
			this->cmdOk->Text = L"OK";
			this->cmdOk->UseVisualStyleBackColor = false;
			this->cmdOk->Click += new System::EventHandler(this->cmdOk_Click);
			// 
			// cmdCancel
			// 
			this->cmdCancel->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->cmdCancel->BackColor = System::Drawing::Color::Transparent;
			this->cmdCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->cmdCancel->Font = new System::Drawing::Font(L"Tahoma", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(0)));
			this->cmdCancel->Location = new System::Drawing::Point(277, 79);
			this->cmdCancel->Name = L"cmdCancel";
			this->cmdCancel->Size = new System::Drawing::Size(75, 23);
			this->cmdCancel->TabIndex = 3;
			this->cmdCancel->Text = L"&Cancel";
			this->cmdCancel->UseVisualStyleBackColor = false;
			this->cmdCancel->Click += new System::EventHandler(this->cmdCancel_Click);
			// 
			// InputBox
			// 
			this->AcceptButton = this->cmdOk;
			this->AutoScaleDimensions = new System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->CancelButton = this->cmdCancel;
			this->ClientSize = new System::Drawing::Size(364, 114);
			this->Controls->Add(this->cmdCancel);
			this->Controls->Add(this->cmdOk);
			this->Controls->Add(this->txtInput);
			this->Controls->Add(this->lblMessageText);
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"InputBox";
			this->ShowIcon = false;
			this->Text = L"Enter a Value";
			this->ResumeLayout(false);
			this->PerformLayout();

		}

		InputBox::InputBox()
		{
			InitializeComponent();
		}

		InputBox::InputBox(const std::wstring &text) : InputBox()
		{
			lblMessageText->Text = text;
			_validation = ValidationTypes::None;
		}

		InputBox::InputBox(const std::wstring &text, const std::wstring &caption) : InputBox()
		{
			lblMessageText->Text = text;
			_validation = ValidationTypes::None;
			Text = caption;
		}

		InputBox::InputBox(const std::wstring &text, const std::wstring &caption, ValidationTypes *validation) : InputBox()
		{
			lblMessageText->Text = text;
			_validation = validation;
			Text = caption;
		}

		InputBox::InputBox(const std::wstring &text, const std::wstring &caption, ValidationTypes *validation, Icon *icon) : InputBox()
		{
			lblMessageText->Text = text;
			_validation = validation;
			Text = caption;
			ShowIcon = true;
			Icon = icon;
		}

		InputBox::InputBox(Form *owner, const std::wstring &text) : InputBox()
		{
			this->Owner = owner;

			lblMessageText->Text = text;
		}

		InputBox::InputBox(Form *owner, const std::wstring &text, const std::wstring &caption) : InputBox()
		{
			this->Owner = owner;

			lblMessageText->Text = text;
			Text = caption;
		}

		InputBox::InputBox(Form *owner, const std::wstring &text, const std::wstring &caption, ValidationTypes *validation) : InputBox()
		{
			this->Owner = owner;

			lblMessageText->Text = text;
			Text = caption;

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
