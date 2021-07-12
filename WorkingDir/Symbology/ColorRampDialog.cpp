//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "ColorRampDialog.h"

using namespace MapWindow::Main;
using namespace MapWindow::Drawing;
using namespace MapWindow::Components;
namespace MapWindow
{
	namespace Forms
	{

		RampColorDialog::RampColorDialog()
		{
			InitializeComponent();

			_colorRampBuilder = new RasterSymbolizer(); // Even if

			lblBaseColor->BackColor = Color::Gray;
			lblLowColor->BackColor = Color::DarkGreen;
			lblHighColor->BackColor = Color::Wheat;

			lblLowColor->Click += lblLowColor_Click;
			lblHighColor->Click += lblHighColor_Click;
			dialogButtons1->OkClicked += btnOk_Click;
			dialogButtons1->CancelClicked += btnCancel_Click;
			dialogButtons1->ApplyClicked += btnApply_Click;
			lblPreview->Paint += lblPreview_Paint;
			cddLowColor->SelectedIndexChanged += cddLowColor_SelectedIndexChanged;
			cddHighColor->SelectedIndexChanged += cddHighColor_SelectedIndexChanged;
			cddBaseColor->SelectedIndexChanged += CddBaseColorSelectedIndexChanged;

			lblBaseColor->Click += lblBaseColor_Click;

		}

		RampColorDialog::RampColorDialog(IColorRampBuilder *colorRampBuilder) : RampColorDialog()
		{
			_colorRampBuilder = colorRampBuilder;
			if (_colorRampBuilder->ColorBreaks == nullptr)
			{
				_colorRampBuilder->ColorBreaks = new ColorBreakList();
			}



			if (_colorRampBuilder->ColorBreaks->Count > 0)
			{
				lblBaseColor->BackColor = _colorRampBuilder->ColorBreaks[0].LowColor;
				lblLowColor->BackColor = _colorRampBuilder->ColorBreaks[0].LowColor;
				if (_colorRampBuilder->ColorBreaks->Count > 1)
				{
					lblHighColor->BackColor = _colorRampBuilder->ColorBreaks[_colorRampBuilder->ColorBreaks->Count - 1].HighColor;
				}
				else
				{
					lblHighColor->BackColor = lblLowColor->BackColor;
				}
			}
			else
			{
				lblBaseColor->BackColor = Color::Gray;
				lblLowColor->BackColor = Color::DarkGreen;
				lblHighColor->BackColor = Color::Wheat;
			}

		}

		void RampColorDialog::InitializeComponent()
		{
			this->components = new System::ComponentModel::Container();
			System::ComponentModel::ComponentResourceManager *resources = new System::ComponentModel::ComponentResourceManager(RampColorDialog::typeid);
			this->grpLowColor = new System::Windows::Forms::GroupBox();
			this->cddLowColor = new MapWindow::Components->ColorDropDown();
			this->lblOrFrom1 = new System::Windows::Forms::Label();
			this->llLowColor = new System::Windows::Forms::LinkLabel();
			this->lblLowColor = new System::Windows::Forms::Label();
			this->grpHighColor = new System::Windows::Forms::GroupBox();
			this->cddHighColor = new MapWindow::Components->ColorDropDown();
			this->label1 = new System::Windows::Forms::Label();
			this->llHighColor = new System::Windows::Forms::LinkLabel();
			this->lblHighColor = new System::Windows::Forms::Label();
			this->grpPreview = new System::Windows::Forms::GroupBox();
			this->lblMaximum = new System::Windows::Forms::Label();
			this->lblMinimum = new System::Windows::Forms::Label();
			this->lblPreview = new System::Windows::Forms::Label();
			this->lblNumBreaks = new System::Windows::Forms::Label();
			this->txtNumBreaks = new System::Windows::Forms::TextBox();
			this->chkContinuous = new System::Windows::Forms::CheckBox();
			this->tipColorRamp = new System::Windows::Forms::ToolTip(this->components);
			this->radHue = new System::Windows::Forms::RadioButton();
			this->radSaturation = new System::Windows::Forms::RadioButton();
			this->radAscending = new System::Windows::Forms::RadioButton();
			this->radDescending = new System::Windows::Forms::RadioButton();
			this->tabRampStyle = new System::Windows::Forms::TabControl();
			this->tabTwoColorPage = new System::Windows::Forms::TabPage();
			this->tabHSB = new System::Windows::Forms::TabPage();
			this->grbOrder = new System::Windows::Forms::GroupBox();
			this->radBrightness = new System::Windows::Forms::RadioButton();
			this->grpBaseColor = new System::Windows::Forms::GroupBox();
			this->cddBaseColor = new MapWindow::Components->ColorDropDown();
			this->label2 = new System::Windows::Forms::Label();
			this->llBaseColor = new System::Windows::Forms::LinkLabel();
			this->lblBaseColor = new System::Windows::Forms::Label();
			this->dialogButtons1 = new MapWindow::Components->DialogButtons();
			this->tableLayoutPanel1 = new System::Windows::Forms::TableLayoutPanel();
			this->panel1 = new System::Windows::Forms::Panel();
			this->grpLowColor->SuspendLayout();
			this->grpHighColor->SuspendLayout();
			this->grpPreview->SuspendLayout();
			this->tabRampStyle->SuspendLayout();
			this->tabTwoColorPage->SuspendLayout();
			this->tabHSB->SuspendLayout();
			this->grbOrder->SuspendLayout();
			this->grpBaseColor->SuspendLayout();
			this->tableLayoutPanel1->SuspendLayout();
			this->panel1->SuspendLayout();
			this->SuspendLayout();
			// 
			// grpLowColor
			// 
			this->grpLowColor->Controls->Add(this->cddLowColor);
			this->grpLowColor->Controls->Add(this->lblOrFrom1);
			this->grpLowColor->Controls->Add(this->llLowColor);
			this->grpLowColor->Controls->Add(this->lblLowColor);
			this->grpLowColor->Font = new System::Drawing::Font(L"Tahoma", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(0)));
			this->grpLowColor->Location = new System::Drawing::Point(6, 6);
			this->grpLowColor->Name = L"grpLowColor";
			this->grpLowColor->Size = new System::Drawing::Size(295, 87);
			this->grpLowColor->TabIndex = 0;
			this->grpLowColor->TabStop = false;
			this->grpLowColor->Text = L"Low Value Color";
			// 
			// cddLowColor
			// 

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
