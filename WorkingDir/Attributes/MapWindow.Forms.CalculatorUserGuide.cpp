#include "MapWindow.Forms.CalculatorUserGuide.h"

namespace MapWindow
{
	namespace Forms
	{

		CalculatorUserGuide::CalculatorUserGuide()
		{
			InitializeComponent();
		}

		void CalculatorUserGuide::CalculatorUserGuide_Load(std::any sender, EventArgs *e)
		{
			richTextBox1->Text = std::wstring(L"\n1) use always double click on the Fields or Function or opertationtion in order to add that in the Expression.") +
					std::wstring(L"when you clik,It will put space front and back automaticaly( ).\n\n") + L"2) use space to use constant or number ex. _3_  or  (_3_*_4_)_-_2  \n\n" +
					L"3) when you use function ,you do need to close the bracket.\n\n" +
					std::wstring(L"eg. Abs( -222.34 )\n") + L"or  3 * pow( Area , 2 )  this is equal to 3*pow(Area,2)\n";
		}

		void CalculatorUserGuide::btnClose_Click(std::any sender, EventArgs *e)
		{
			Close();
		}

		void CalculatorUserGuide::Dispose(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void CalculatorUserGuide::InitializeComponent()
		{
			this->richTextBox1 = new System::Windows::Forms::RichTextBox();
			this->label1 = new System::Windows::Forms::Label();
			this->btnClose = new System::Windows::Forms::Button();
			this->SuspendLayout();
			// 
			// richTextBox1
			// 
			this->richTextBox1->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 9.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(0)));
			this->richTextBox1->Location = new System::Drawing::Point(12, 27);
			this->richTextBox1->Name = L"richTextBox1";
			this->richTextBox1->Size = new System::Drawing::Size(589, 225);
			this->richTextBox1->TabIndex = 0;
			this->richTextBox1->Text = L"";
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 9.0F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(0)));
			this->label1->Location = new System::Drawing::Point(12, 9);
			this->label1->Name = L"label1";
			this->label1->Size = new System::Drawing::Size(218, 15);
			this->label1->TabIndex = 1;
			this->label1->Text = L"User Instruction to use calculator";
			// 
			// btnClose
			// 
			this->btnClose->Location = new System::Drawing::Point(439, 258);
			this->btnClose->Name = L"btnClose";
			this->btnClose->Size = new System::Drawing::Size(99, 28);
			this->btnClose->TabIndex = 2;
			this->btnClose->Text = L"Close";
			this->btnClose->UseVisualStyleBackColor = true;
			this->btnClose->Click += new System::EventHandler(this->btnClose_Click);
			// 
			// CalculatorUserGuide
			// 
			this->AutoScaleDimensions = new System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = new System::Drawing::Size(613, 291);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->label1);
			this->Controls->Add(this->richTextBox1);
			this->Name = L"CalculatorUserGuide";
			this->ShowIcon = false;
			this->Text = L"CalculatorUserGuide";
			this->Load += new System::EventHandler(this->CalculatorUserGuide_Load);
			this->ResumeLayout(false);
			this->PerformLayout();

		}
	}
}
