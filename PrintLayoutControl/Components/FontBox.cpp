#include "FontBox.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace System::Windows::Forms;
using namespace System::ComponentModel;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		FontBox::FontBox()
		{
			InitializeComponent();
			_fontDialog = gcnew FontDialog();
			txtFont->Text = Value->ToString();
		}

		void FontBox::InitializeComponent()
		{
			this->lblFont = gcnew System::Windows::Forms::Label();
			this->txtFont = gcnew System::Windows::Forms::TextBox();
			this->cmdShowDialog = gcnew System::Windows::Forms::Button();
			this->SuspendLayout();
			// 
			// lblFont
			// 
			this->lblFont->AutoSize = true;
			this->lblFont->Location = gcnew System::Drawing::Point(0, 3);
			this->lblFont->Name = "lblFont";
			this->lblFont->Size = gcnew System::Drawing::Size(31, 13);
			this->lblFont->TabIndex = 0;
			this->lblFont->Text = "Font:";
			// 
			// txtFont
			// 
			this->txtFont->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles^>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->txtFont->Location = gcnew System::Drawing::Point(40, 0);
			this->txtFont->Name = "txtFont";
			this->txtFont->Size = gcnew System::Drawing::Size(211, 20);
			this->txtFont->TabIndex = 1;
			// 
			// cmdShowDialog
			// 
			this->cmdShowDialog->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles^>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right)));
			this->cmdShowDialog->Location = gcnew System::Drawing::Point(257, 0);
			this->cmdShowDialog->Name = "cmdShowDialog";
			this->cmdShowDialog->Size = gcnew System::Drawing::Size(30, 20);
			this->cmdShowDialog->TabIndex = 2;
			this->cmdShowDialog->Text = "...";
			this->cmdShowDialog->UseVisualStyleBackColor = true;
			this->cmdShowDialog->Click += gcnew System::EventHandler(this, &FontBox::cmdShowDialog_Click);
			// 
			// FontBox
			// 
			this->AutoScaleDimensions = gcnew System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->Controls->Add(this->cmdShowDialog);
			this->Controls->Add(this->txtFont);
			this->Controls->Add(this->lblFont);
			this->Name = "FontBox";
			this->Size = gcnew System::Drawing::Size(287, 21);
			this->ResumeLayout(false);
			this->PerformLayout();

		}

		Font ^FontBox::Value::get()
		{
			if (_value == nullptr)
			{
				_value = gcnew Font("Microsoft Sans Serif", 9);
			}
			return _value;
		}

		void FontBox::Value::set(Font ^value)
		{
			_value = value;
			if (_value != nullptr)
			{
				txtFont->Text = _value->ToString();
			}
		}

		String ^FontBox::LabelText::get()
		{
			return lblFont->Text;
		}

		void FontBox::LabelText::set(String ^value)
		{
			lblFont->Text = value;
			Reset();
		}

		void FontBox::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void FontBox::cmdShowDialog_Click(Object ^sender, EventArgs ^e)
		{
			if (_fontDialog->ShowDialog(ParentForm) != DialogResult::OK)
			{
				return;
			}
			Value = _fontDialog->Font;

		}

		void FontBox::Reset()
		{
			txtFont->Left = lblFont->Width + 5;
			txtFont->Width = cmdShowDialog->Left - txtFont->Left - 10;
		}
	}
}
