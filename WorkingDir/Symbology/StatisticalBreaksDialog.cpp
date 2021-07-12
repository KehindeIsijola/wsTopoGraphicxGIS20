//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "StatisticalBreaksDialog.h"

using namespace MapWindow::Components;
using namespace MapWindow::Drawing;
namespace MapWindow
{
	namespace Forms
	{
		namespace Symbology
		{

			void StatisticalBreaksDialog::InitializeComponent()
			{
				this->panel1 = new System::Windows::Forms::Panel();
				this->btnOK = new System::Windows::Forms::Button();
				this->btnCancel = new System::Windows::Forms::Button();
				this->chkShowMean = new System::Windows::Forms::CheckBox();
				this->chkShowStd = new System::Windows::Forms::CheckBox();
				this->nudColumns = new System::Windows::Forms::NumericUpDown();
				this->label1 = new System::Windows::Forms::Label();
				this->chkLog = new System::Windows::Forms::CheckBox();
				this->breakSliderGraph1 = new MapWindow::Components->BreakSliderGraph();
				this->cmbInterval = new System::Windows::Forms::ComboBox();
				this->label2 = new System::Windows::Forms::Label();
				this->panel1->SuspendLayout();
				(static_cast<System::ComponentModel::ISupportInitialize*>(this->nudColumns))->BeginInit();
				this->SuspendLayout();
				// 
				// panel1
				// 
				this->panel1->Controls->Add(this->btnOK);
				this->panel1->Controls->Add(this->btnCancel);
				this->panel1->Dock = System::Windows::Forms::DockStyle::Bottom;
				this->panel1->Location = new System::Drawing::Point(0, 468);
				this->panel1->Name = L"panel1";
				this->panel1->Size = new System::Drawing::Size(650, 41);
				this->panel1->TabIndex = 0;
				// 
				// btnOK
				// 
				this->btnOK->DialogResult = System::Windows::Forms::DialogResult::OK;
				this->btnOK->Location = new System::Drawing::Point(498, 9);
				this->btnOK->Name = L"btnOK";
				this->btnOK->Size = new System::Drawing::Size(75, 23);
				this->btnOK->TabIndex = 1;
				this->btnOK->Text = L"OK";
				this->btnOK->UseVisualStyleBackColor = true;
				// 
				// btnCancel
				// 
				this->btnCancel->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
				this->btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
				this->btnCancel->Location = new System::Drawing::Point(563, 9);
				this->btnCancel->Name = L"btnCancel";
				this->btnCancel->Size = new System::Drawing::Size(75, 23);
				this->btnCancel->TabIndex = 0;
				this->btnCancel->Text = L"Cancel";
				this->btnCancel->UseVisualStyleBackColor = true;
				// 
				// chkShowMean
				// 
				this->chkShowMean->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left)));
				this->chkShowMean->AutoSize = true;
				this->chkShowMean->Location = new System::Drawing::Point(233, 433);
				this->chkShowMean->Name = L"chkShowMean";
				this->chkShowMean->Size = new System::Drawing::Size(83, 17);
				this->chkShowMean->TabIndex = 2;
				this->chkShowMean->Text = L"Show Mean";
				this->chkShowMean->UseVisualStyleBackColor = true;
				this->chkShowMean->CheckedChanged += new System::EventHandler(this->chkShowMean_CheckedChanged);
				// 
				// chkShowStd
				// 
				this->chkShowStd->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left)));
				this->chkShowStd->AutoSize = true;
				this->chkShowStd->Location = new System::Drawing::Point(15, 433);
				this->chkShowStd->Name = L"chkShowStd";
				this->chkShowStd->Size = new System::Drawing::Size(147, 17);
				this->chkShowStd->TabIndex = 3;
				this->chkShowStd->Text = L"Show Standard Deviation";
				this->chkShowStd->UseVisualStyleBackColor = true;
				this->chkShowStd->CheckedChanged += new System::EventHandler(this->chkShowStd_CheckedChanged);
				// 
				// nudColumns
				// 
				this->nudColumns->Increment = Decimal({10, 0, 0, 0});
				this->nudColumns->Location = new System::Drawing::Point(65, 65);
				this->nudColumns->Maximum = Decimal({1000, 0, 0, 0});
				this->nudColumns->Minimum = Decimal({10, 0, 0, 0});
				this->nudColumns->Name = L"nudColumns";
				this->nudColumns->Size = new System::Drawing::Size(67, 20);
				this->nudColumns->TabIndex = 4;
				this->nudColumns->Value = Decimal({100, 0, 0, 0});
				this->nudColumns->ValueChanged += new System::EventHandler(this->nudColumns_ValueChanged);
				// 
				// label1
				// 
				this->label1->AutoSize = true;
				this->label1->Location = new System::Drawing::Point(12, 65);
				this->label1->Name = L"label1";
				this->label1->Size = new System::Drawing::Size(47, 13);
				this->label1->TabIndex = 5;
				this->label1->Text = L"Columns";
				// 
				// chkLog
				// 
				this->chkLog->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left)));
				this->chkLog->AutoSize = true;
				this->chkLog->Location = new System::Drawing::Point(384, 431);
				this->chkLog->Name = L"chkLog";
				this->chkLog->Size = new System::Drawing::Size(74, 17);
				this->chkLog->TabIndex = 6;
				this->chkLog->Text = L"Log Scale";
				this->chkLog->UseVisualStyleBackColor = true;
				this->chkLog->CheckedChanged += new System::EventHandler(this->chkLog_CheckedChanged);
				// 
				// breakSliderGraph1
				// 
				this->breakSliderGraph1->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom) | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
				this->breakSliderGraph1->BackColor = System::Drawing::Color::White;
				this->breakSliderGraph1->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;
				this->breakSliderGraph1->BreakColor = System::Drawing::Color::Blue;
				this->breakSliderGraph1->BreakSelectedColor = System::Drawing::Color::Red;
				this->breakSliderGraph1->FontColor = System::Drawing::Color::Black;
				this->breakSliderGraph1->Location = new System::Drawing::Point(12, 91);
				this->breakSliderGraph1->LogY = false;
				this->breakSliderGraph1->MaximumSampleSize = 10000;
				this->breakSliderGraph1->MinHeight = 20;
				this->breakSliderGraph1->Name = L"breakSliderGraph1";
				this->breakSliderGraph1->NumColumns = 100;
				this->breakSliderGraph1->Scheme = nullptr;

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
