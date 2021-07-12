#include "PageSetupForm.h"

using namespace System;
using namespace System::Drawing::Printing;
using namespace System::Windows::Forms;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		PageSetupForm::PageSetupForm(PrinterSettings ^settings)
		{
			//This call is required by the Windows Form Designer.
			InitializeComponent();

			//Store the printer settings
			_printerSettings = settings;

			//Gets the list of available paper sizes
			ComboPaperSizes->SuspendLayout();
			PrinterSettings::PaperSizeCollection ^paperSizes = _printerSettings->PaperSizes;
			for each (PaperSize ^ps in paperSizes)
			{
				ComboPaperSizes->Items->Add(ps->PaperName);
			}
			ComboPaperSizes->SelectedItem = settings->DefaultPageSettings->PaperSize->PaperName;
			if (ComboPaperSizes->SelectedIndex == -1)
			{
				ComboPaperSizes->SelectedIndex = 1;
			}
			ComboPaperSizes->ResumeLayout();

			//Gets the paper orientation
			if (_printerSettings->DefaultPageSettings->Landscape)
			{
				_rdbLandscape->Checked = true;
			}
			else
			{
				_rdbPortrait->Checked = true;
			}

			//Gets the margins
			_left = settings->DefaultPageSettings->Margins->Left / 100.0;
			txtBoxLeft->Text = String::Format("{0:0.00}", _left);
			_top = settings->DefaultPageSettings->Margins->Top / 100.0;
			txtBoxTop->Text = String::Format("{0:0.00}", _top);
			_bottom = settings->DefaultPageSettings->Margins->Bottom / 100.0;
			txtBoxBottom->Text = String::Format("{0:0.00}", _bottom);
			_right = settings->DefaultPageSettings->Margins->Right / 100.0;
			txtBoxRight->Text = String::Format("{0:0.00}", _right);
		}

		void PageSetupForm::UpdatePaperSize()
		{
			if (ComboPaperSizes->SelectedIndex == -1)
			{
				ComboPaperSizes->SelectedIndex = 0;
			}
			lblPaperDimension->Text = (_printerSettings->PaperSizes[ComboPaperSizes->SelectedIndex]->Width / 100) + "\" x " + (_printerSettings->PaperSizes[ComboPaperSizes->SelectedIndex]->Height / 100) + "\"";
		}

		void PageSetupForm::ComboPaperSizes_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
			UpdatePaperSize();
		}

		void PageSetupForm::rdbLandscape_CheckedChanged(Object ^sender, EventArgs ^e)
		{
			UpdatePaperSize();
		}

		void PageSetupForm::rdbPortrait_CheckedChanged(Object ^sender, EventArgs ^e)
		{
			UpdatePaperSize();
		}

		void PageSetupForm::txtBoxRight_Leave(Object ^sender, EventArgs ^e)
		{
			if (IsValidMargin(txtBoxRight->Text))
			{
				_right = Convert::ToDouble(txtBoxRight->Text);
			}
			txtBoxRight->Text = String::Format("{0:0.00}", _right);
		}

		void PageSetupForm::txtBoxLeft_Leave(Object ^sender, EventArgs ^e)
		{
			if (IsValidMargin(txtBoxLeft->Text))
			{
				_left = Convert::ToDouble(txtBoxLeft->Text);
			}
			txtBoxLeft->Text = String::Format("{0:0.00}", _left);
		}

		void PageSetupForm::txtBoxTop_Leave(Object ^sender, EventArgs ^e)
		{
			if (IsValidMargin(txtBoxTop->Text))
			{
				_top = Convert::ToDouble(txtBoxTop->Text);
			}
			txtBoxTop->Text = String::Format("{0:0.00}", _top);
		}

		void PageSetupForm::txtBoxBottom_Leave(Object ^sender, EventArgs ^e)
		{
			if (IsValidMargin(txtBoxBottom->Text))
			{
				_bottom = Convert::ToDouble(txtBoxBottom->Text);
			}
			txtBoxBottom->Text = String::Format("{0:0.00}", _bottom);
		}

		bool PageSetupForm::IsValidMargin(String ^input)
		{
			try
			{
				Convert::ToDouble(input);
			}
			catch (...)
			{
				return false;
			}
			if (Convert::ToDouble(input) < 0)
			{
				return false;
			}
			return true;
		}

		void PageSetupForm::OK_Button_Click(Object ^sender, EventArgs ^e)
		{
			_printerSettings->DefaultPageSettings->PaperSize = _printerSettings->PaperSizes[ComboPaperSizes->SelectedIndex];
			_printerSettings->DefaultPageSettings->Margins->Left = Convert::ToInt32(_left * 100);
			_printerSettings->DefaultPageSettings->Margins->Top = Convert::ToInt32(_top * 100);
			_printerSettings->DefaultPageSettings->Margins->Bottom = Convert::ToInt32(_bottom * 100);
			_printerSettings->DefaultPageSettings->Margins->Right = Convert::ToInt32(_right * 100);
			_printerSettings->DefaultPageSettings->Landscape = _rdbLandscape->Checked;
			DialogResult = System::Windows::Forms::DialogResult::OK;
			Close();
		}

		void PageSetupForm::Cancel_Button_Click(Object ^sender, EventArgs ^e)
		{
			DialogResult = System::Windows::Forms::DialogResult::Cancel;
			Close();
		}

		void PageSetupForm::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void PageSetupForm::InitializeComponent()
		{
			System::ComponentModel::ComponentResourceManager ^resources = gcnew System::ComponentModel::ComponentResourceManager(PageSetupForm::typeid);
			this->Cancel_Button = gcnew System::Windows::Forms::Button();
			this->OK_Button = gcnew System::Windows::Forms::Button();
			this->GroupBox1 = gcnew System::Windows::Forms::GroupBox();
			this->txtBoxBottom = gcnew System::Windows::Forms::TextBox();
			this->txtBoxTop = gcnew System::Windows::Forms::TextBox();
			this->txtBoxLeft = gcnew System::Windows::Forms::TextBox();
			this->Label5 = gcnew System::Windows::Forms::Label();
			this->txtBoxRight = gcnew System::Windows::Forms::TextBox();
			this->Label3 = gcnew System::Windows::Forms::Label();
			this->Label6 = gcnew System::Windows::Forms::Label();
			this->Label4 = gcnew System::Windows::Forms::Label();
			this->lblPaperDimension = gcnew System::Windows::Forms::Label();
			this->Label2 = gcnew System::Windows::Forms::Label();
			this->Label1 = gcnew System::Windows::Forms::Label();
			this->ComboPaperSizes = gcnew System::Windows::Forms::ComboBox();
			this->_groupBox2 = gcnew System::Windows::Forms::GroupBox();
			this->_rdbLandscape = gcnew System::Windows::Forms::RadioButton();
			this->_rdbPortrait = gcnew System::Windows::Forms::RadioButton();
			this->GroupBox1->SuspendLayout();
			this->_groupBox2->SuspendLayout();
			this->SuspendLayout();
			// 
			// Cancel_Button
			// 
			this->Cancel_Button->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->Cancel_Button->Location = System::Drawing::Point(183, 313);
			this->Cancel_Button->Name = "Cancel_Button";
			this->Cancel_Button->Size = System::Drawing::Size(67, 23);
			this->Cancel_Button->TabIndex = 8;
			this->Cancel_Button->Text = "Cancel";
			this->Cancel_Button->Click += gcnew System::EventHandler(this, &PageSetupForm::Cancel_Button_Click);
			// 
			// OK_Button
			// 
			this->OK_Button->Location = System::Drawing::Point(110, 313);
			this->OK_Button->Name = "OK_Button";
			this->OK_Button->Size = System::Drawing::Size(67, 23);
			this->OK_Button->TabIndex = 7;
			this->OK_Button->Text = "OK";
			this->OK_Button->Click += gcnew System::EventHandler(this, &PageSetupForm::OK_Button_Click);
			// 
			// GroupBox1
			// 
			this->GroupBox1->Controls->Add(this->txtBoxBottom);
			this->GroupBox1->Controls->Add(this->txtBoxTop);
			this->GroupBox1->Controls->Add(this->txtBoxLeft);
			this->GroupBox1->Controls->Add(this->Label5);
			this->GroupBox1->Controls->Add(this->txtBoxRight);
			this->GroupBox1->Controls->Add(this->Label3);
			this->GroupBox1->Controls->Add(this->Label6);
			this->GroupBox1->Controls->Add(this->Label4);
			this->GroupBox1->Location = System::Drawing::Point(14, 145);
			this->GroupBox1->Name = "GroupBox1";
			this->GroupBox1->Size = System::Drawing::Size(237, 162);
			this->GroupBox1->TabIndex = 19;
			this->GroupBox1->TabStop = false;
			this->GroupBox1->Text = "Margins";
			// 
			// txtBoxBottom
			// 
			this->txtBoxBottom->Location = System::Drawing::Point(99, 130);
			this->txtBoxBottom->Name = "txtBoxBottom";
			this->txtBoxBottom->Size = System::Drawing::Size(36, 20);
			this->txtBoxBottom->TabIndex = 5;
			this->txtBoxBottom->Leave += gcnew System::EventHandler(this, &PageSetupForm::txtBoxBottom_Leave);
			// 
			// txtBoxTop
			// 
			this->txtBoxTop->Location = System::Drawing::Point(99, 31);
			this->txtBoxTop->Name = "txtBoxTop";
			this->txtBoxTop->Size = System::Drawing::Size(36, 20);
			this->txtBoxTop->TabIndex = 3;
			this->txtBoxTop->Leave += gcnew System::EventHandler(this, &PageSetupForm::txtBoxTop_Leave);
			// 
			// txtBoxLeft
			// 
			this->txtBoxLeft->Location = System::Drawing::Point(14, 79);
			this->txtBoxLeft->Name = "txtBoxLeft";
			this->txtBoxLeft->Size = System::Drawing::Size(36, 20);
			this->txtBoxLeft->TabIndex = 6;
			this->txtBoxLeft->Leave += gcnew System::EventHandler(this, &PageSetupForm::txtBoxLeft_Leave);
			// 
			// Label5
			// 
			this->Label5->AutoSize = true;
			this->Label5->Location = System::Drawing::Point(183, 63);
			this->Label5->Name = "Label5";
			this->Label5->Size = System::Drawing::Size(32, 13);
			this->Label5->TabIndex = 7;
			this->Label5->Text = "&Right";
			// 
			// txtBoxRight
			// 
			this->txtBoxRight->Location = System::Drawing::Point(186, 79);
			this->txtBoxRight->Name = "txtBoxRight";
			this->txtBoxRight->Size = System::Drawing::Size(36, 20);
			this->txtBoxRight->TabIndex = 4;
			this->txtBoxRight->Leave += gcnew System::EventHandler(this, &PageSetupForm::txtBoxRight_Leave);
			// 
			// Label3
			// 
			this->Label3->AutoSize = true;
			this->Label3->Location = System::Drawing::Point(11, 63);
			this->Label3->Name = "Label3";
			this->Label3->Size = System::Drawing::Size(25, 13);
			this->Label3->TabIndex = 5;
			this->Label3->Text = "&Left";
			// 
			// Label6
			// 
			this->Label6->AutoSize = true;
			this->Label6->Location = System::Drawing::Point(96, 114);
			this->Label6->Name = "Label6";
			this->Label6->Size = System::Drawing::Size(40, 13);
			this->Label6->TabIndex = 8;
			this->Label6->Text = "&Bottom";
			// 
			// Label4
			// 
			this->Label4->AutoSize = true;
			this->Label4->Location = System::Drawing::Point(96, 15);
			this->Label4->Name = "Label4";
			this->Label4->Size = System::Drawing::Size(26, 13);
			this->Label4->TabIndex = 6;
			this->Label4->Text = "&Top";
			// 
			// lblPaperDimension
			// 
			this->lblPaperDimension->AutoSize = true;
			this->lblPaperDimension->Location = System::Drawing::Point(108, 40);
			this->lblPaperDimension->Name = "lblPaperDimension";
			this->lblPaperDimension->Size = System::Drawing::Size(39, 13);
			this->lblPaperDimension->TabIndex = 16;
			this->lblPaperDimension->Text = "Label3";
			// 
			// Label2
			// 
			this->Label2->AutoSize = true;
			this->Label2->Location = System::Drawing::Point(11, 40);
			this->Label2->Name = "Label2";
			this->Label2->Size = System::Drawing::Size(95, 13);
			this->Label2->TabIndex = 15;
			this->Label2->Text = "Paper Dimensions:";
			// 
			// Label1
			// 
			this->Label1->AutoSize = true;
			this->Label1->Location = System::Drawing::Point(11, 16);
			this->Label1->Name = "Label1";
			this->Label1->Size = System::Drawing::Size(61, 13);
			this->Label1->TabIndex = 14;
			this->Label1->Text = "Paper &Size:";
			// 
			// ComboPaperSizes
			// 
			this->ComboPaperSizes->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->ComboPaperSizes->FormattingEnabled = true;
			this->ComboPaperSizes->Location = System::Drawing::Point(76, 13);
			this->ComboPaperSizes->Name = "ComboPaperSizes";
			this->ComboPaperSizes->Size = System::Drawing::Size(173, 21);
			this->ComboPaperSizes->TabIndex = 0;
			this->ComboPaperSizes->SelectedIndexChanged += gcnew System::EventHandler(this, &PageSetupForm::ComboPaperSizes_SelectedIndexChanged);
			// 
			// _groupBox2
			// 
			this->_groupBox2->Controls->Add(this->_rdbLandscape);
			this->_groupBox2->Controls->Add(this->_rdbPortrait);
			this->_groupBox2->Location = System::Drawing::Point(14, 65);
			this->_groupBox2->Name = "_groupBox2";
			this->_groupBox2->Size = System::Drawing::Size(237, 74);
			this->_groupBox2->TabIndex = 20;
			this->_groupBox2->TabStop = false;
			this->_groupBox2->Text = "Paper Orientation";
			// 
			// _rdbLandscape
			// 
			this->_rdbLandscape->AutoSize = true;
			this->_rdbLandscape->Location = System::Drawing::Point(15, 46);
			this->_rdbLandscape->Name = "_rdbLandscape";
			this->_rdbLandscape->Size = System::Drawing::Size(78, 17);
			this->_rdbLandscape->TabIndex = 2;
			this->_rdbLandscape->TabStop = true;
			this->_rdbLandscape->Text = "&Landscape";
			this->_rdbLandscape->UseVisualStyleBackColor = true;
			this->_rdbLandscape->CheckedChanged += gcnew System::EventHandler(this, &PageSetupForm::rdbLandscape_CheckedChanged);
			// 
			// _rdbPortrait
			// 
			this->_rdbPortrait->AutoSize = true;
			this->_rdbPortrait->Location = System::Drawing::Point(15, 23);
			this->_rdbPortrait->Name = "_rdbPortrait";
			this->_rdbPortrait->Size = System::Drawing::Size(58, 17);
			this->_rdbPortrait->TabIndex = 1;
			this->_rdbPortrait->TabStop = true;
			this->_rdbPortrait->Text = "&Portrait";
			this->_rdbPortrait->UseVisualStyleBackColor = true;
			this->_rdbPortrait->CheckedChanged += gcnew System::EventHandler(this, &PageSetupForm::rdbPortrait_CheckedChanged);
			// 
			// PageSetupForm
			// 
			this->AcceptButton = this->OK_Button;
			this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->CancelButton = this->Cancel_Button;
			this->ClientSize = System::Drawing::Size(265, 348);
			this->Controls->Add(this->_groupBox2);
			this->Controls->Add(this->Cancel_Button);
			this->Controls->Add(this->OK_Button);
			this->Controls->Add(this->GroupBox1);
			this->Controls->Add(this->lblPaperDimension);
			this->Controls->Add(this->Label2);
			this->Controls->Add(this->Label1);
			this->Controls->Add(this->ComboPaperSizes);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->Icon = (safe_cast<System::Drawing::Icon^>(resources->GetObject("$this.Icon")));
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = "PageSetupForm";
			this->ShowInTaskbar = false;
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = "Page Setup";
			this->GroupBox1->ResumeLayout(false);
			this->GroupBox1->PerformLayout();
			this->_groupBox2->ResumeLayout(false);
			this->_groupBox2->PerformLayout();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
	}
}
