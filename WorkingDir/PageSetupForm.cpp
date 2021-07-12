//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "PageSetupForm.h"

namespace MapWindow
{
	namespace Forms
	{

		PageSetupForm::PageSetupForm(PrinterSettings *settings) : _printerSettings(settings)
		{
			//This call is required by the Windows Form Designer.
			InitializeComponent();

			//Store the printer settings

			//Gets the list of available paper sizes
			ComboPaperSizes->SuspendLayout();
			PrinterSettings::PaperSizeCollection *paperSizes = _printerSettings->PaperSizes;
			for (auto ps : paperSizes)
			{
				ComboPaperSizes->Items->Add(ps->PaperName);
			}
			ComboPaperSizes->SelectedItem = settings->DefaultPageSettings.PaperSize.PaperName;
			if (ComboPaperSizes->SelectedIndex == -1)
			{
				ComboPaperSizes->SelectedIndex = 1;
			}
			ComboPaperSizes->ResumeLayout();

			//Gets the paper orientation
			if (_printerSettings->DefaultPageSettings.Landscape)
			{
				_rdbLandscape->Checked = true;
			}
			else
			{
				_rdbPortrait->Checked = true;
			}

			//Gets the margins
			_left = settings->DefaultPageSettings.Margins->Left / 100.0;
			txtBoxLeft->Text = std::wstring::Format(L"{0:0.00}", _left);
			_top = settings->DefaultPageSettings.Margins->Top / 100.0;
			txtBoxTop->Text = std::wstring::Format(L"{0:0.00}", _top);
			_bottom = settings->DefaultPageSettings.Margins.Bottom / 100.0;
			txtBoxBottom->Text = std::wstring::Format(L"{0:0.00}", _bottom);
			_right = settings->DefaultPageSettings.Margins.Right / 100.0;
			txtBoxRight->Text = std::wstring::Format(L"{0:0.00}", _right);
		}

		void PageSetupForm::UpdatePaperSize()
		{
			if (ComboPaperSizes->SelectedIndex == -1)
			{
				ComboPaperSizes->SelectedIndex = 0;
			}
			lblPaperDimension->Text = std::to_wstring(_printerSettings->PaperSizes[ComboPaperSizes->SelectedIndex]->Width / 100) + L"\" x " + std::to_wstring(_printerSettings->PaperSizes[ComboPaperSizes->SelectedIndex]->Height / 100) + L"\"";
		}

		void PageSetupForm::ComboPaperSizes_SelectedIndexChanged(std::any sender, EventArgs *e)
		{
			UpdatePaperSize();
		}

		void PageSetupForm::rdbLandscape_CheckedChanged(std::any sender, EventArgs *e)
		{
			UpdatePaperSize();
		}

		void PageSetupForm::rdbPortrait_CheckedChanged(std::any sender, EventArgs *e)
		{
			UpdatePaperSize();
		}

		void PageSetupForm::txtBoxRight_Leave(std::any sender, EventArgs *e)
		{
			if (IsValidMargin(txtBoxRight->Text))
			{
				_right = std::stod(txtBoxRight->Text);
			}
			txtBoxRight->Text = std::wstring::Format(L"{0:0.00}", _right);
		}

		void PageSetupForm::txtBoxLeft_Leave(std::any sender, EventArgs *e)
		{
			if (IsValidMargin(txtBoxLeft->Text))
			{
				_left = std::stod(txtBoxLeft->Text);
			}
			txtBoxLeft->Text = std::wstring::Format(L"{0:0.00}", _left);
		}

		void PageSetupForm::txtBoxTop_Leave(std::any sender, EventArgs *e)
		{
			if (IsValidMargin(txtBoxTop->Text))
			{
				_top = std::stod(txtBoxTop->Text);
			}
			txtBoxTop->Text = std::wstring::Format(L"{0:0.00}", _top);
		}

		void PageSetupForm::txtBoxBottom_Leave(std::any sender, EventArgs *e)
		{
			if (IsValidMargin(txtBoxBottom->Text))
			{
				_bottom = std::stod(txtBoxBottom->Text);
			}
			txtBoxBottom->Text = std::wstring::Format(L"{0:0.00}", _bottom);
		}

		bool PageSetupForm::IsValidMargin(const std::wstring &input)
		{
			try
			{
				std::stod(input);
			}
			catch (...)
			{
				return false;
			}
			if (std::stod(input) < 0)
			{
				return false;
			}
			return true;
		}

		void PageSetupForm::OK_Button_Click(std::any sender, EventArgs *e)
		{
			_printerSettings->DefaultPageSettings->PaperSize = _printerSettings->PaperSizes[ComboPaperSizes->SelectedIndex];
			_printerSettings->DefaultPageSettings.Margins->Left = FloatingPointToInteger::ToInt32(_left * 100);
			_printerSettings->DefaultPageSettings.Margins->Top = FloatingPointToInteger::ToInt32(_top * 100);
			_printerSettings->DefaultPageSettings.Margins->Bottom = FloatingPointToInteger::ToInt32(_bottom * 100);
			_printerSettings->DefaultPageSettings.Margins->Right = FloatingPointToInteger::ToInt32(_right * 100);
			_printerSettings->DefaultPageSettings->Landscape = _rdbLandscape->Checked;
			DialogResult = System::Windows::Forms::DialogResult::OK;
			Close();
		}

		void PageSetupForm::Cancel_Button_Click(std::any sender, EventArgs *e)
		{
			DialogResult = System::Windows::Forms::DialogResult::Cancel;
			Close();
		}

		void PageSetupForm::Dispose(bool disposing)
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
			System::ComponentModel::ComponentResourceManager *resources = new System::ComponentModel::ComponentResourceManager(PageSetupForm::typeid);
			this->Cancel_Button = new System::Windows::Forms::Button();
			this->OK_Button = new System::Windows::Forms::Button();
			this->GroupBox1 = new System::Windows::Forms::GroupBox();
			this->txtBoxBottom = new System::Windows::Forms::TextBox();
			this->txtBoxTop = new System::Windows::Forms::TextBox();
			this->txtBoxLeft = new System::Windows::Forms::TextBox();
			this->Label5 = new System::Windows::Forms::Label();
			this->txtBoxRight = new System::Windows::Forms::TextBox();
			this->Label3 = new System::Windows::Forms::Label();
			this->Label6 = new System::Windows::Forms::Label();
			this->Label4 = new System::Windows::Forms::Label();
			this->lblPaperDimension = new System::Windows::Forms::Label();
			this->Label2 = new System::Windows::Forms::Label();
			this->Label1 = new System::Windows::Forms::Label();
			this->ComboPaperSizes = new System::Windows::Forms::ComboBox();
			this->_groupBox2 = new System::Windows::Forms::GroupBox();
			this->_rdbLandscape = new System::Windows::Forms::RadioButton();
			this->_rdbPortrait = new System::Windows::Forms::RadioButton();
			this->GroupBox1->SuspendLayout();
			this->_groupBox2->SuspendLayout();
			this->SuspendLayout();
			// 
			// Cancel_Button
			// 
			this->Cancel_Button->DialogResult = System::Windows::Forms::DialogResult::Cancel;

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
