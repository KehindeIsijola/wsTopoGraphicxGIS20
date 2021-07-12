#include "FeatureLayerDialog.h"

using namespace System;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Components;
using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		FeatureLayerDialog::FeatureLayerDialog()
		{
			InitializeComponent();
			Configure();
		}

		FeatureLayerDialog::FeatureLayerDialog(IFeatureLayer ^selectedLayer)
		{
			InitializeComponent();

			_layer = selectedLayer;
			propertyGrid1->SelectedObject = _layer;
			Configure();
		}

		void FeatureLayerDialog::Configure()
		{
			_featureCategoryControl = gcnew FeatureCategoryControl();
			_featureCategoryControl->Parent = pnlContent;
			_featureCategoryControl->Visible = true;
			_featureCategoryControl->Initialize(_layer);
		}

		void FeatureLayerDialog::InitializeComponent()
		{
			this->tabControl1 = gcnew System::Windows::Forms::TabControl();
			this->tabSymbology = gcnew System::Windows::Forms::TabPage();
			this->pnlContent = gcnew System::Windows::Forms::Panel();
			this->tabDetails = gcnew System::Windows::Forms::TabPage();
			this->propertyGrid1 = gcnew System::Windows::Forms::PropertyGrid();
			this->panel1 = gcnew System::Windows::Forms::Panel();
			this->dialogButtons1 = gcnew TopoGraphicxGIS::Components->DialogButtons();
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
			this->tabControl1->Location = System::Drawing::Point(0, 0);
			this->tabControl1->Name = "tabControl1";
			this->tabControl1->SelectedIndex = 0;
			this->tabControl1->Size = System::Drawing::Size(800, 548);
			this->tabControl1->TabIndex = 0;
			// 
			// tabSymbology
			// 
			this->tabSymbology->Controls->Add(this->pnlContent);
			this->tabSymbology->Location = System::Drawing::Point(4, 22);
			this->tabSymbology->Name = "tabSymbology";
			this->tabSymbology->Padding = System::Windows::Forms::Padding(3);
			this->tabSymbology->Size = System::Drawing::Size(792, 522);
			this->tabSymbology->TabIndex = 0;
			this->tabSymbology->Text = "Symbology";
			this->tabSymbology->UseVisualStyleBackColor = true;
			// 
			// pnlContent
			// 
			this->pnlContent->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom) | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->pnlContent->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;
			this->pnlContent->Location = System::Drawing::Point(8, 6);
			this->pnlContent->Name = "pnlContent";
			this->pnlContent->Size = System::Drawing::Size(778, 510);
			this->pnlContent->TabIndex = 2;
			// 
			// tabDetails
			// 
			this->tabDetails->Controls->Add(this->propertyGrid1);
			this->tabDetails->Location = System::Drawing::Point(4, 22);
			this->tabDetails->Name = "tabDetails";
			this->tabDetails->Padding = System::Windows::Forms::Padding(3);
			this->tabDetails->Size = System::Drawing::Size(742, 490);
			this->tabDetails->TabIndex = 1;
			this->tabDetails->Text = "Detailed Properties";
			this->tabDetails->UseVisualStyleBackColor = true;
			// 
			// propertyGrid1
			// 
			this->propertyGrid1->Dock = System::Windows::Forms::DockStyle::Fill;
			this->propertyGrid1->Location = System::Drawing::Point(3, 3);
			this->propertyGrid1->Name = "propertyGrid1";
			this->propertyGrid1->Size = System::Drawing::Size(736, 484);
			this->propertyGrid1->TabIndex = 0;
			// 
			// panel1
			// 
			this->panel1->Controls->Add(this->dialogButtons1);
			this->panel1->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->panel1->Location = System::Drawing::Point(0, 548);
			this->panel1->Name = "panel1";
			this->panel1->Size = System::Drawing::Size(800, 34);
			this->panel1->TabIndex = 3;
			// 
			// dialogButtons1
			// 
			this->dialogButtons1->Dock = System::Windows::Forms::DockStyle::Right;
			this->dialogButtons1->Location = System::Drawing::Point(556, 0);
			this->dialogButtons1->Name = "dialogButtons1";
			this->dialogButtons1->Size = System::Drawing::Size(244, 34);
			this->dialogButtons1->TabIndex = 0;
			this->dialogButtons1->OkClicked += gcnew System::EventHandler(this, &FeatureLayerDialog::dialogButtons1_OkClicked);
			this->dialogButtons1->ApplyClicked += gcnew System::EventHandler(this, &FeatureLayerDialog::dialogButtons1_ApplyClicked);
			this->dialogButtons1->CancelClicked += gcnew System::EventHandler(this, &FeatureLayerDialog::dialogButtons1_CancelClicked);
			// 
			// LayerDialog
			// 
			this->ClientSize = System::Drawing::Size(800, 582);
			this->Controls->Add(this->tabControl1);
			this->Controls->Add(this->panel1);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->HelpButton = true;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = "LayerDialog";
			this->ShowInTaskbar = false;
			this->Text = "Layer Properties";
			this->tabControl1->ResumeLayout(false);
			this->tabSymbology->ResumeLayout(false);
			this->tabDetails->ResumeLayout(false);
			this->panel1->ResumeLayout(false);
			this->ResumeLayout(false);

		}

		void FeatureLayerDialog::dialogButtons1_ApplyClicked(Object ^sender, EventArgs ^e)
		{
			OnApplyChanges();
		}

		void FeatureLayerDialog::dialogButtons1_CancelClicked(Object ^sender, EventArgs ^e)
		{
			DialogResult = System::Windows::Forms::DialogResult::Cancel;
			Close();
		}

		void FeatureLayerDialog::ApplyChanges()
		{
			OnApplyChanges();
		}

		void FeatureLayerDialog::OnApplyChanges()
		{
			 _featureCategoryControl->ApplyChanges();
			ChangesApplied(_layer, gcnew EventArgs());
		}

		void FeatureLayerDialog::dialogButtons1_OkClicked(Object ^sender, EventArgs ^e)
		{
			DialogResult = System::Windows::Forms::DialogResult::OK;
			OnApplyChanges();
			Close();
		}
	}
}
