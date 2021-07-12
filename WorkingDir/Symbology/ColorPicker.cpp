//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "ColorPicker.h"

using namespace MapWindow::Drawing;
using namespace MapWindow::Main;
namespace MapWindow
{
	namespace Forms
	{

		ColorPicker::ColorPicker() : _rasterCategory(nullptr) / * this will be reset afterwards, but clear it in case we aren't calling with info. */
		{
			InitializeComponent();
			dialogButtons1->OkClicked += BtnOkClick;
			dialogButtons1->CancelClicked += BtnCancelClick;
			lblPreview->Paint += LblPreviewPaint;
			grdSlider->GradientChanged += GrdSliderGradientChanged;

		}

		void ColorPicker::GrdSliderGradientChanged(std::any sender, EventArgs *e)
		{
			lblPreview->Invalidate();
		}

		ColorPicker::ColorPicker(IColorCategory *rasterCategory) : ColorPicker()
		{
			grdSlider->MinimumColor = rasterCategory->LowColor;
			grdSlider->MaximumColor = rasterCategory->HighColor;
			lblPreview->Invalidate();
		}

		ColorPicker::ColorPicker(Color *startColor, Color *endColor) : ColorPicker()
		{
			grdSlider->MinimumColor = startColor;
			grdSlider->MaximumColor = endColor;
			lblPreview->Invalidate();
		}

		void ColorPicker::InitializeComponent()
		{
			System::ComponentModel::ComponentResourceManager *resources = new System::ComponentModel::ComponentResourceManager(ColorPicker::typeid);
			this->grpPreview = new System::Windows::Forms::GroupBox();
			this->lblPreview = new System::Windows::Forms::Label();
			this->dialogButtons1 = new MapWindow::Components->DialogButtons();
			this->grdSlider = new MapWindow::Components->GradientControl();
			this->mwStatusStrip1 = new MapWindow::Components->mwStatusStrip();
			this->statusText = new System::Windows::Forms::ToolStripStatusLabel();
			this->statusProgress = new System::Windows::Forms::ToolStripProgressBar();
			this->tableLayoutPanel1 = new System::Windows::Forms::TableLayoutPanel();
			this->helpProvider1 = new System::Windows::Forms::HelpProvider();
			this->grpPreview->SuspendLayout();
			this->mwStatusStrip1->SuspendLayout();
			this->tableLayoutPanel1->SuspendLayout();
			this->SuspendLayout();
			// 
			// grpPreview
			// 
			this->grpPreview->Anchor = System::Windows::Forms::AnchorStyles::None;
			this->grpPreview->Controls->Add(this->lblPreview);
			this->grpPreview->Font = new System::Drawing::Font(L"Tahoma", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(0)));
			this->helpProvider1->SetHelpString(this->grpPreview, L"This displays a preview of the selected colors");
			this->grpPreview->Location = new System::Drawing::Point(37, 3);
			this->grpPreview->Name = L"grpPreview";
			this->helpProvider1->SetShowHelp(this->grpPreview, true);
			this->grpPreview->Size = new System::Drawing::Size(185, 78);
			this->grpPreview->TabIndex = 3;
			this->grpPreview->TabStop = false;
			this->grpPreview->Text = L"Preview";
			// 
			// lblPreview
			// 
			this->lblPreview->BackColor = System::Drawing::Color::White;
			this->lblPreview->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;
			this->lblPreview->Location = new System::Drawing::Point(15, 26);
			this->lblPreview->Name = L"lblPreview";
			this->lblPreview->Size = new System::Drawing::Size(154, 38);
			this->lblPreview->TabIndex = 0;
			// 
			// dialogButtons1
			// 
			this->dialogButtons1->Anchor = System::Windows::Forms::AnchorStyles::None;
			this->dialogButtons1->AutoSize = true;
			this->dialogButtons1->Location = new System::Drawing::Point(8, 197);
			this->dialogButtons1->Name = L"dialogButtons1";
			this->dialogButtons1->Size = new System::Drawing::Size(244, 30);
			this->dialogButtons1->TabIndex = 9;
			// 
			// grdSlider
			// 
			this->grdSlider->Anchor = System::Windows::Forms::AnchorStyles::None;
			this->grdSlider->AutoSize = true;
			this->grdSlider->EndValue = 0.8F;
			this->helpProvider1->SetHelpString(this->grdSlider, std::wstring(L"Specify the starting and ending colors of the gradient by sliding the two bars le") + L"ft and right");
			this->grdSlider->Location = new System::Drawing::Point(28, 87);
			this->grdSlider->MaximumColor = System::Drawing::Color::Blue;
			this->grdSlider->MinimumColor = System::Drawing::Color::Lime;
			this->grdSlider->Name = L"grdSlider";
			this->helpProvider1->SetShowHelp(this->grdSlider, true);
			this->grdSlider->Size = new System::Drawing::Size(203, 103);
			this->grdSlider->SlidersEnabled = true;
			this->grdSlider->StartValue = 0.2F;
			this->grdSlider->TabIndex = 8;
			// 
			// mwStatusStrip1
			// 
			this->mwStatusStrip1->Items->AddRange({this->statusText, this->statusProgress});
			this->mwStatusStrip1->Location = new System::Drawing::Point(0, 232);
			this->mwStatusStrip1->Name = L"mwStatusStrip1";
			this->mwStatusStrip1->Size = new System::Drawing::Size(260, 22);
			this->mwStatusStrip1->TabIndex = 7;
			this->mwStatusStrip1->Text = L"mwStatusStrip1";
			// 
			// statusText
			// 
			this->statusText->Name = L"statusText";
			this->statusText->Size = new System::Drawing::Size(143, 17);
			this->statusText->Spring = true;
			this->statusText->Text = L"Ready.";
			// 
			// statusProgress
			// 
			this->statusProgress->Name = L"statusProgress";
			this->statusProgress->Size = new System::Drawing::Size(100, 16);
			// 
			// tableLayoutPanel1
			// 
			this->tableLayoutPanel1->ColumnCount = 1;
			System::Windows::Forms::ColumnStyle tempVar(System::Windows::Forms::SizeType::Percent, 100.0F);
			this->tableLayoutPanel1->ColumnStyles->Add(&tempVar);
			this->tableLayoutPanel1->Controls->Add(this->dialogButtons1, 0, 2);
			this->tableLayoutPanel1->Controls->Add(this->grdSlider, 0, 1);
			this->tableLayoutPanel1->Controls->Add(this->grpPreview, 0, 0);
			this->tableLayoutPanel1->Dock = System::Windows::Forms::DockStyle::Fill;
			this->tableLayoutPanel1->Location = new System::Drawing::Point(0, 0);
			this->tableLayoutPanel1->Name = L"tableLayoutPanel1";
			this->tableLayoutPanel1->RowCount = 3;
			System::Windows::Forms::RowStyle tempVar2();
			this->tableLayoutPanel1->RowStyles->Add(&tempVar2);
			System::Windows::Forms::RowStyle tempVar3();

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
