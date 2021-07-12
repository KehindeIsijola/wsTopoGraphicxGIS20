//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "FeatureLayerDialog.h"

using namespace MapWindow::Components;
using namespace MapWindow::Drawing;
namespace MapWindow
{
	namespace Forms
	{

		FeatureLayerDialog::FeatureLayerDialog()
		{
			InitializeComponent();
			Configure();
		}

		FeatureLayerDialog::FeatureLayerDialog(IFeatureLayer *selectedLayer)
		{
			InitializeComponent();

			_layer = selectedLayer;
			propertyGrid1->SelectedObject = _layer;
			Configure();
		}

		void FeatureLayerDialog::Configure()
		{
			_featureCategoryControl = new FeatureCategoryControl();
			_featureCategoryControl->Parent = pnlContent;
			_featureCategoryControl->Visible = true;
			_featureCategoryControl->Initialize(_layer);
		}

		void FeatureLayerDialog::InitializeComponent()
		{
			this->tabControl1 = new System::Windows::Forms::TabControl();
			this->tabSymbology = new System::Windows::Forms::TabPage();
			this->pnlContent = new System::Windows::Forms::Panel();
			this->tabDetails = new System::Windows::Forms::TabPage();
			this->propertyGrid1 = new System::Windows::Forms::PropertyGrid();
			this->panel1 = new System::Windows::Forms::Panel();
			this->dialogButtons1 = new MapWindow::Components->DialogButtons();
			this->tabControl1->SuspendLayout();
			this->tabSymbology->SuspendLayout();
			this->tabDetails->SuspendLayout();
			this->panel1->SuspendLayout();
			this->SuspendLayout();
			// 
			// tabControl1
			// 
			this->tabControl1->Controls->Add(this->tabSymbology);
			this->tabControl1->Controls->Add(this->tabDetails);
			this->tabControl1->Dock = System::Windows::Forms::DockStyle::Fill;
			this->tabControl1->Location = new System::Drawing::Point(0, 0);
			this->tabControl1->Name = L"tabControl1";
			this->tabControl1->SelectedIndex = 0;
			this->tabControl1->Size = new System::Drawing::Size(800, 548);
			this->tabControl1->TabIndex = 0;
			// 
			// tabSymbology
			// 
			this->tabSymbology->Controls->Add(this->pnlContent);
			this->tabSymbology->Location = new System::Drawing::Point(4, 22);
			this->tabSymbology->Name = L"tabSymbology";
			this->tabSymbology->Padding = new System::Windows::Forms::Padding(3);
			this->tabSymbology->Size = new System::Drawing::Size(792, 522);
			this->tabSymbology->TabIndex = 0;
			this->tabSymbology->Text = L"Symbology";
			this->tabSymbology->UseVisualStyleBackColor = true;
			// 
			// pnlContent
			// 
			this->pnlContent->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom) | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->pnlContent->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;
			this->pnlContent->Location = new System::Drawing::Point(8, 6);
			this->pnlContent->Name = L"pnlContent";
			this->pnlContent->Size = new System::Drawing::Size(778, 510);
			this->pnlContent->TabIndex = 2;
			// 
			// tabDetails
			// 
			this->tabDetails->Controls->Add(this->propertyGrid1);
			this->tabDetails->Location = new System::Drawing::Point(4, 22);
			this->tabDetails->Name = L"tabDetails";
			this->tabDetails->Padding = new System::Windows::Forms::Padding(3);
			this->tabDetails->Size = new System::Drawing::Size(742, 490);
			this->tabDetails->TabIndex = 1;
			this->tabDetails->Text = L"Detailed Properties";
			this->tabDetails->UseVisualStyleBackColor = true;
			// 
			// propertyGrid1
			// 
			this->propertyGrid1->Dock = System::Windows::Forms::DockStyle::Fill;
			this->propertyGrid1->Location = new System::Drawing::Point(3, 3);
			this->propertyGrid1->Name = L"propertyGrid1";
			this->propertyGrid1->Size = new System::Drawing::Size(736, 484);
			this->propertyGrid1->TabIndex = 0;
			// 
			// panel1
			// 
			this->panel1->Controls->Add(this->dialogButtons1);
			this->panel1->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->panel1->Location = new System::Drawing::Point(0, 548);
			this->panel1->Name = L"panel1";
			this->panel1->Size = new System::Drawing::Size(800, 34);
			this->panel1->TabIndex = 3;
			// 
			// dialogButtons1
			// 
			this->dialogButtons1->Dock = System::Windows::Forms::DockStyle::Right;
			this->dialogButtons1->Location = new System::Drawing::Point(556, 0);
			this->dialogButtons1->Name = L"dialogButtons1";
			this->dialogButtons1->Size = new System::Drawing::Size(244, 34);
			this->dialogButtons1->TabIndex = 0;
			this->dialogButtons1->OkClicked += new System::EventHandler(this->dialogButtons1_OkClicked);
			this->dialogButtons1->ApplyClicked += new System::EventHandler(this->dialogButtons1_ApplyClicked);
			this->dialogButtons1->CancelClicked += new System::EventHandler(this->dialogButtons1_CancelClicked);
			// 
			// LayerDialog
			// 
			this->ClientSize = new System::Drawing::Size(800, 582);
			this->Controls->Add(this->tabControl1);
			this->Controls->Add(this->panel1);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->HelpButton = true;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"LayerDialog";
			this->ShowInTaskbar = false;
			this->Text = L"Layer Properties";
			this->tabControl1->ResumeLayout(false);
			this->tabSymbology->ResumeLayout(false);
			this->tabDetails->ResumeLayout(false);
			this->panel1->ResumeLayout(false);
			this->ResumeLayout(false);

		}

		void FeatureLayerDialog::dialogButtons1_ApplyClicked(std::any sender, EventArgs *e)
		{
			OnApplyChanges();
		}

		void FeatureLayerDialog::dialogButtons1_CancelClicked(std::any sender, EventArgs *e)
		{
			DialogResult = System::Windows::Forms::DialogResult::Cancel;

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
