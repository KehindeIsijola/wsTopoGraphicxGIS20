#include "TopoGraphicxGIS.Forms.CalculatorUserGuide.h"

using namespace System;
using namespace System::Windows::Forms;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		CalculatorUserGuide::CalculatorUserGuide()
		{
			InitializeComponent();
		}

		void CalculatorUserGuide::CalculatorUserGuide_Load(Object ^sender, EventArgs ^e)
		{
			richTextBox1->Text = "\n1) use always double click on the Fields or Function or opertationtion in order to add that in the Expression." +
					"when you clik,It will put space front and back automaticaly( ).\n\n" + "2) use space to use constant or number ex. _3_  or  (_3_*_4_)_-_2  \n\n" +
					"3) when you use function ,you do need to close the bracket.\n\n" +
					"eg. Abs( -222.34 )\n" + "or  3 * pow( Area , 2 )  this is equal to 3*pow(Area,2)\n";
		}

		void CalculatorUserGuide::btnClose_Click(Object ^sender, EventArgs ^e)
		{
			Close();
		}

		void CalculatorUserGuide::DisposeObject(bool disposing)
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
			this->richTextBox1 = gcnew System::Windows::Forms::RichTextBox();
			this->label1 = gcnew System::Windows::Forms::Label();
			this->btnClose = gcnew System::Windows::Forms::Button();
			this->SuspendLayout();
			// 
			// richTextBox1
			// 
			this->richTextBox1->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 9.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->richTextBox1->Location = System::Drawing::Point(12, 27);
			this->richTextBox1->Name = "richTextBox1";
			this->richTextBox1->Size = System::Drawing::Size(589, 225);
			this->richTextBox1->TabIndex = 0;
			this->richTextBox1->Text = "";
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 9.0F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->label1->Location = System::Drawing::Point(12, 9);
			this->label1->Name = "label1";
			this->label1->Size = System::Drawing::Size(218, 15);
			this->label1->TabIndex = 1;
			this->label1->Text = "User Instruction to use calculator";
			// 
			// btnClose
			// 
			this->btnClose->Location = System::Drawing::Point(439, 258);
			this->btnClose->Name = "btnClose";
			this->btnClose->Size = System::Drawing::Size(99, 28);
			this->btnClose->TabIndex = 2;
			this->btnClose->Text = "Close";
			this->btnClose->UseVisualStyleBackColor = true;
			this->btnClose->Click += gcnew System::EventHandler(this, &CalculatorUserGuide::btnClose_Click);
			// 
			// CalculatorUserGuide
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(613, 291);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->label1);
			this->Controls->Add(this->richTextBox1);
			this->Name = "CalculatorUserGuide";
			this->ShowIcon = false;
			this->Text = "CalculatorUserGuide";
			this->Load += gcnew System::EventHandler(this, &CalculatorUserGuide::CalculatorUserGuide_Load);
			this->ResumeLayout(false);
			this->PerformLayout();

		}
	}
}
