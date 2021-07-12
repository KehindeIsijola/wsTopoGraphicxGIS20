//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "LineSymbolDialog.h"
#include "../AddCustomSymbolDialog.h"
#include "DetailedLineSymbolDialog.h"

using namespace MapWindow::Drawing;
namespace MapWindow
{
	namespace Forms
	{

		LineSymbolDialog::LineSymbolDialog()
		{
			InitializeComponent();

			_original = new LineSymbolizer();
			_symbolizer = new LineSymbolizer();
			_symbolizer2 = new LineSymbolizer();
			Configure();
		}

		LineSymbolDialog::LineSymbolDialog(ILineSymbolizer *symbolizer)
		{
			InitializeComponent();

			_original = symbolizer;
			_symbolizer = symbolizer->Copy();
			Configure();
		}

		void LineSymbolDialog::Configure()
		{
			dialogButtons1->OkClicked += btnOK_Click;
			dialogButtons1->CancelClicked += btnCancel_Click;
			dialogButtons1->ApplyClicked += btnApply_Click;


			LoadDefaultSymbols();
			UpdatePreview();

			predefinedLineSymbolControl1->IsSelected = false;
			predefinedLineSymbolControl1->SymbolSelected += new EventHandler(predefinedSymbolControl_SymbolSelected);
			predefinedLineSymbolControl1->DoubleClick += new EventHandler(predefinedLineSymbolControl1_DoubleClick);
			symbolPreview1->DoubleClick += new EventHandler(SymbolPreview_DoubleClick);
		}

		void LineSymbolDialog::InitializeComponent()
		{
			this->lblSymbologyType = new System::Windows::Forms::Label();
			this->lblPredefinedSymbol = new System::Windows::Forms::Label();
			this->lblSymbolPreview = new System::Windows::Forms::Label();
			this->btnSymbolDetails = new System::Windows::Forms::Button();
			this->cmbCategories = new System::Windows::Forms::ComboBox();
			this->predefinedLineSymbolControl1 = new MapWindow::Components->PredefinedLineSymbolControl();
			this->symbolPreview1 = new MapWindow::Components->SymbolPreview();
			this->dialogButtons1 = new MapWindow::Components->DialogButtons();
			this->SuspendLayout();
			// 
			// lblSymbologyType
			// 
			this->lblSymbologyType->AutoSize = true;
			this->lblSymbologyType->Location = new System::Drawing::Point(12, 21);
			this->lblSymbologyType->Name = L"lblSymbologyType";
			this->lblSymbologyType->Size = new System::Drawing::Size(113, 13);
			this->lblSymbologyType->TabIndex = 1;
			this->lblSymbologyType->Text = L"&Map Symbol Category:";
			// 
			// lblPredefinedSymbol
			// 
			this->lblPredefinedSymbol->AutoSize = true;
			this->lblPredefinedSymbol->Location = new System::Drawing::Point(12, 54);
			this->lblPredefinedSymbol->Name = L"lblPredefinedSymbol";
			this->lblPredefinedSymbol->Size = new System::Drawing::Size(134, 13);
			this->lblPredefinedSymbol->TabIndex = 3;
			this->lblPredefinedSymbol->Text = L"&Choose predefined symbol:";
			// 
			// lblSymbolPreview
			// 
			this->lblSymbolPreview->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right)));
			this->lblSymbolPreview->AutoSize = true;
			this->lblSymbolPreview->Location = new System::Drawing::Point(302, 18);
			this->lblSymbolPreview->Name = L"lblSymbolPreview";
			this->lblSymbolPreview->Size = new System::Drawing::Size(48, 13);
			this->lblSymbolPreview->TabIndex = 0;
			this->lblSymbolPreview->Text = L"Preview:";
			// 
			// btnSymbolDetails
			// 
			this->btnSymbolDetails->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnSymbolDetails->Location = new System::Drawing::Point(305, 283);
			this->btnSymbolDetails->Name = L"btnSymbolDetails";
			this->btnSymbolDetails->Size = new System::Drawing::Size(154, 40);
			this->btnSymbolDetails->TabIndex = 6;
			this->btnSymbolDetails->Text = L"&Symbol Details..";
			this->btnSymbolDetails->UseVisualStyleBackColor = true;
			this->btnSymbolDetails->Click += new System::EventHandler(this->btnSymbolDetails_Click);
			// 
			// cmbCategories
			// 
			this->cmbCategories->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->cmbCategories->FormattingEnabled = true;
			this->cmbCategories->Location = new System::Drawing::Point(140, 18);
			this->cmbCategories->Name = L"cmbCategories";
			this->cmbCategories->Size = new System::Drawing::Size(147, 21);
			this->cmbCategories->TabIndex = 2;
			this->cmbCategories->SelectedIndexChanged += new System::EventHandler(this->cmbCategories_SelectedIndexChanged);
			// 
			// predefinedLineSymbolControl1
			// 
			this->predefinedLineSymbolControl1->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom) | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->predefinedLineSymbolControl1->BackColor = System::Drawing::Color::White;
			this->predefinedLineSymbolControl1->CategoryFilter = L"";
			this->predefinedLineSymbolControl1->CellMargin = 8;
			this->predefinedLineSymbolControl1->CellSize = new System::Drawing::Size(62, 62);
			this->predefinedLineSymbolControl1->ControlRectangle = new System::Drawing::Rectangle(0, 0, 272, 253);
			this->predefinedLineSymbolControl1->DefaultCategoryFilter = L"All";
			this->predefinedLineSymbolControl1->DynamicColumns = true;
			this->predefinedLineSymbolControl1->IsInitialized = false;
			this->predefinedLineSymbolControl1->IsSelected = true;
			this->predefinedLineSymbolControl1->Location = new System::Drawing::Point(15, 73);
			this->predefinedLineSymbolControl1->Name = L"predefinedLineSymbolControl1";
			this->predefinedLineSymbolControl1->SelectedIndex = -1;
			this->predefinedLineSymbolControl1->SelectionBackColor = System::Drawing::Color::LightGray;
			this->predefinedLineSymbolControl1->SelectionForeColor = System::Drawing::Color::White;
			this->predefinedLineSymbolControl1->ShowSymbolNames = true;
			this->predefinedLineSymbolControl1->Size = new System::Drawing::Size(272, 253);
			this->predefinedLineSymbolControl1->TabIndex = 5;
			this->predefinedLineSymbolControl1->Text = L"predefinedLineSymbolControl1";
			this->predefinedLineSymbolControl1->TextFont = new System::Drawing::Font(L"Arial", 8.0F);
			this->predefinedLineSymbolControl1->VerticalScrollEnabled = true;
			// 
			// symbolPreview1
			// 
			this->symbolPreview1->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right)));
			this->symbolPreview1->BackColor = System::Drawing::Color::White;
			this->symbolPreview1->Location = new System::Drawing::Point(305, 34);
			this->symbolPreview1->Name = L"symbolPreview1";
			this->symbolPreview1->Size = new System::Drawing::Size(154, 80);
			this->symbolPreview1->TabIndex = 4;
			// 
			// dialogButtons1
			// 
			this->dialogButtons1->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->dialogButtons1->Location = new System::Drawing::Point(0, 332);

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
