#include "AttributeDialog.h"
#include "TopoGraphicxGIS.Forms.frmDeleteField.h"
#include "TopoGraphicxGIS.Forms.ReNameField.h"
#include "../InputBox.h"
#include "TopoGraphicxGIS.Forms.Replace.h"
#include "TopoGraphicxGIS.Forms.AttributeCalculator.h"
#include "../QueryDialog.h"
#include "TopoGraphicxGIS.Forms.AddNewColum.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Forms::Attributes;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		AttributeDialog::AttributeDialog()
		{
			InitializeComponent();
			Configure();
		}

		AttributeDialog::AttributeDialog(IFeatureLayer ^parentLayer)
		{
			_ifeatureLayer = parentLayer;
			parentLayer->SelectedFeatures.Changed += SelectedFeaturesChanged;
			InitializeComponent();
			Configure();
		}

		void AttributeDialog::Configure()
		{
			dataGridView1->Font = gcnew Font("Arial Unicode MS", 10, FontStyle::Regular);
		}

		void AttributeDialog::SelectedFeaturesChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreSelectionChanged)
			{
				return;
			}
			IFilterCollection ^fc = dynamic_cast<IFilterCollection^>(sender);

			List<int> ^rows = gcnew List<int>();
			if (fc != nullptr)
			{
				for each (IFeature ^f in fc)
				{
					rows->Add(f->FID);
				}
			}
			_ignoreSelectionChanged = true;
			dataGridView1->ClearSelection();

			for each (int row in rows)
			{
				dataGridView1->Rows[row]->Selected = true;
				dataGridView1->FirstDisplayedScrollingRowIndex = row;
			}
			DisplaySelectedRowNumberLable(rows->Count);
			dataGridView1->Refresh();
			_ignoreSelectionChanged = false;
		}

		void AttributeDialog::InitializeComponent()
		{
			System::ComponentModel::ComponentResourceManager ^resources = gcnew System::ComponentModel::ComponentResourceManager(AttributeDialog::typeid);
			this->panel1 = gcnew System::Windows::Forms::Panel();
			this->btnClose = gcnew System::Windows::Forms::Button();
			this->btnApply = gcnew System::Windows::Forms::Button();
			this->progressBar = gcnew System::Windows::Forms::ProgressBar();
			this->lblUpdateTable = gcnew System::Windows::Forms::Label();
			this->menuStrip1 = gcnew System::Windows::Forms::MenuStrip();
			this->mnuEdit = gcnew System::Windows::Forms::ToolStripMenuItem();
			this->addFieldToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
			this->removeFieldToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
			this->renameFieldToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
			this->mnuView = gcnew System::Windows::Forms::ToolStripMenuItem();
			this->showOnlySelectedShapesToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
			this->zoomToSelectedShapesToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
			this->zoomToShapeBeingEditedToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
			this->flashSelectedShapesToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
			this->mnuSelection = gcnew System::Windows::Forms::ToolStripMenuItem();
			this->queryToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
			this->selectAllToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
			this->selectNoneToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
			this->invertSelectionToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
			this->exportSelectedFeaturesToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
			this->mnuTools = gcnew System::Windows::Forms::ToolStripMenuItem();
			this->findToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
			this->replaceToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
			this->importFieldDefinitionsFromDBFToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
			this->fieldCalculatorToolToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
			this->generateOrUpdateMWShapeIDFieldsToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
			this->copyShapeIDsToSpecifiedFieldToolStripMenuItem = gcnew System::Windows::Forms::ToolStripMenuItem();
			this->panel2 = gcnew System::Windows::Forms::Panel();
			this->lblFilePath = gcnew System::Windows::Forms::Label();
			this->lblSelectedNumber = gcnew System::Windows::Forms::Label();
			this->toolStrip = gcnew System::Windows::Forms::ToolStrip();
			this->tsbtnZoomToSelected = gcnew System::Windows::Forms::ToolStripButton();
			this->tsbtnShowSelected = gcnew System::Windows::Forms::ToolStripButton();
			this->tsbtnImportFieldsFromDBF = gcnew System::Windows::Forms::ToolStripButton();
			this->tsbtnFieldCalculator = gcnew System::Windows::Forms::ToolStripButton();
			this->tsbtnRefreshMap = gcnew System::Windows::Forms::ToolStripButton();
			this->tsbtnRefresh = gcnew System::Windows::Forms::ToolStripButton();
			this->tsbtnQuery = gcnew System::Windows::Forms::ToolStripButton();
			this->dataGridView1 = gcnew System::Windows::Forms::DataGridView();
			this->panel1->SuspendLayout();
			this->menuStrip1->SuspendLayout();
			this->panel2->SuspendLayout();
			this->toolStrip->SuspendLayout();
			(safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->BeginInit();
			this->SuspendLayout();
			// 
			// panel1
			// 
			this->panel1->Controls->Add(this->btnClose);
			this->panel1->Controls->Add(this->btnApply);
			this->panel1->Controls->Add(this->progressBar);
			this->panel1->Controls->Add(this->lblUpdateTable);
			this->panel1->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->panel1->Location = System::Drawing::Point(0, 439);
			this->panel1->Name = "panel1";
			this->panel1->Size = System::Drawing::Size(597, 49);
			this->panel1->TabIndex = 1;
			// 
			// btnClose
			// 
			this->btnClose->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnClose->Location = System::Drawing::Point(510, 14);
			this->btnClose->Name = "btnClose";
			this->btnClose->Size = System::Drawing::Size(75, 23);
			this->btnClose->TabIndex = 0;
			this->btnClose->Text = "&Close";
			this->btnClose->UseVisualStyleBackColor = true;
			this->btnClose->Click += gcnew System::EventHandler(this, &AttributeDialog::button1_click);
			// 
			// btnApply
			// 
			this->btnApply->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnApply->Location = System::Drawing::Point(400, 14);
			this->btnApply->Name = "btnApply";
			this->btnApply->Size = System::Drawing::Size(75, 23);
			this->btnApply->TabIndex = 5;
			this->btnApply->Text = "&Apply";
			this->btnApply->UseVisualStyleBackColor = true;
			this->btnApply->Click += gcnew System::EventHandler(this, &AttributeDialog::btnApply_Click);
			// 
			// progressBar
			// 
			this->progressBar->Location = System::Drawing::Point(111, 14);
			this->progressBar->Name = "progressBar";
			this->progressBar->Size = System::Drawing::Size(219, 25);
			this->progressBar->TabIndex = 6;
			// 
			// lblUpdateTable
			// 
			this->lblUpdateTable->AutoSize = true;
			this->lblUpdateTable->Location = System::Drawing::Point(20, 14);
			this->lblUpdateTable->Name = "lblUpdateTable";
			this->lblUpdateTable->Size = System::Drawing::Size(69, 13);
			this->lblUpdateTable->TabIndex = 7;
			this->lblUpdateTable->Text = "UpdateTable";
			// 
			// menuStrip1
			// 
			this->menuStrip1->Items->AddRange(gcnew array<System::Windows::Forms::ToolStripItem^>(4) {this->mnuEdit, this->mnuView, this->mnuSelection, this->mnuTools});
			this->menuStrip1->Location = System::Drawing::Point(0, 0);
			this->menuStrip1->Name = "menuStrip1";
			this->menuStrip1->Size = System::Drawing::Size(597, 24);
			this->menuStrip1->TabIndex = 2;
			this->menuStrip1->Text = "menuStrip1";
			// 
			// mnuEdit
			// 
			this->mnuEdit->DropDownItems->AddRange(gcnew array<System::Windows::Forms::ToolStripItem^>(3) {this->addFieldToolStripMenuItem, this->removeFieldToolStripMenuItem, this->renameFieldToolStripMenuItem});
			this->mnuEdit->Name = "mnuEdit";
			this->mnuEdit->Size = System::Drawing::Size(39, 20);
			this->mnuEdit->Text = "Edit";
			// 
			// addFieldToolStripMenuItem
			// 
			this->addFieldToolStripMenuItem->Name = "addFieldToolStripMenuItem";
			this->addFieldToolStripMenuItem->Size = System::Drawing::Size(145, 22);
			this->addFieldToolStripMenuItem->Text = "Add Field";
			this->addFieldToolStripMenuItem->Click += gcnew System::EventHandler(this, &AttributeDialog::addFieldToolStripMenuItem_Click);
			// 
			// removeFieldToolStripMenuItem
			// 
			this->removeFieldToolStripMenuItem->Name = "removeFieldToolStripMenuItem";
			this->removeFieldToolStripMenuItem->Size = System::Drawing::Size(145, 22);
			this->removeFieldToolStripMenuItem->Text = "Remove Field";
			this->removeFieldToolStripMenuItem->Click += gcnew System::EventHandler(this, &AttributeDialog::removeFieldToolStripMenuItem_Click);
			// 
			// renameFieldToolStripMenuItem
			// 
			this->renameFieldToolStripMenuItem->Name = "renameFieldToolStripMenuItem";
			this->renameFieldToolStripMenuItem->Size = System::Drawing::Size(145, 22);
			this->renameFieldToolStripMenuItem->Text = "Rename Field";
			this->renameFieldToolStripMenuItem->Click += gcnew System::EventHandler(this, &AttributeDialog::renameFieldToolStripMenuItem_Click);
			// 
			// mnuView
			// 
			this->mnuView->DropDownItems->AddRange(gcnew array<System::Windows::Forms::ToolStripItem^>(4) {this->showOnlySelectedShapesToolStripMenuItem, this->zoomToSelectedShapesToolStripMenuItem, this->zoomToShapeBeingEditedToolStripMenuItem, this->flashSelectedShapesToolStripMenuItem});
			this->mnuView->Name = "mnuView";
			this->mnuView->Size = System::Drawing::Size(44, 20);
			this->mnuView->Text = "View";
			// 
			// showOnlySelectedShapesToolStripMenuItem
			// 
			this->showOnlySelectedShapesToolStripMenuItem->Name = "showOnlySelectedShapesToolStripMenuItem";
			this->showOnlySelectedShapesToolStripMenuItem->Size = System::Drawing::Size(224, 22);
			this->showOnlySelectedShapesToolStripMenuItem->Text = "Show only Selected Shapes";
			this->showOnlySelectedShapesToolStripMenuItem->Click += gcnew System::EventHandler(this, &AttributeDialog::showOnlySelectedShapesToolStripMenuItem_Click);
			// 
			// zoomToSelectedShapesToolStripMenuItem
			// 
			this->zoomToSelectedShapesToolStripMenuItem->Name = "zoomToSelectedShapesToolStripMenuItem";
			this->zoomToSelectedShapesToolStripMenuItem->Size = System::Drawing::Size(224, 22);
			this->zoomToSelectedShapesToolStripMenuItem->Text = "Zoom to Selected Shapes";
			this->zoomToSelectedShapesToolStripMenuItem->Click += gcnew System::EventHandler(this, &AttributeDialog::zoomToSelectedShapesToolStripMenuItem_Click);
			// 
			// zoomToShapeBeingEditedToolStripMenuItem
			// 
			this->zoomToShapeBeingEditedToolStripMenuItem->Name = "zoomToShapeBeingEditedToolStripMenuItem";
			this->zoomToShapeBeingEditedToolStripMenuItem->Size = System::Drawing::Size(224, 22);
			this->zoomToShapeBeingEditedToolStripMenuItem->Text = "Zoom to Shape Being Edited";
			this->zoomToShapeBeingEditedToolStripMenuItem->Click += gcnew System::EventHandler(this, &AttributeDialog::zoomToShapeBeingEditedToolStripMenuItem_Click);
			// 
			// flashSelectedShapesToolStripMenuItem
			// 
			this->flashSelectedShapesToolStripMenuItem->Enabled = false;
			this->flashSelectedShapesToolStripMenuItem->Name = "flashSelectedShapesToolStripMenuItem";
			this->flashSelectedShapesToolStripMenuItem->Size = System::Drawing::Size(224, 22);
			this->flashSelectedShapesToolStripMenuItem->Text = "Flash Selected Shapes";
			this->flashSelectedShapesToolStripMenuItem->Click += gcnew System::EventHandler(this, &AttributeDialog::flashSelectedShapesToolStripMenuItem_Click);
			// 
			// mnuSelection
			// 
			this->mnuSelection->DropDownItems->AddRange(gcnew array<System::Windows::Forms::ToolStripItem^>(5) {this->queryToolStripMenuItem, this->selectAllToolStripMenuItem, this->selectNoneToolStripMenuItem, this->invertSelectionToolStripMenuItem, this->exportSelectedFeaturesToolStripMenuItem});
			this->mnuSelection->Name = "mnuSelection";
			this->mnuSelection->Size = System::Drawing::Size(67, 20);
			this->mnuSelection->Text = "Selection";
			// 
			// queryToolStripMenuItem
			// 
			this->queryToolStripMenuItem->Name = "queryToolStripMenuItem";
			this->queryToolStripMenuItem->ShortcutKeys = System::Windows::Forms::Keys::F6;
			this->queryToolStripMenuItem->Size = System::Drawing::Size(201, 22);
			this->queryToolStripMenuItem->Text = "Query";
			this->queryToolStripMenuItem->Click += gcnew System::EventHandler(this, &AttributeDialog::queryToolStripMenuItem_Click);
			// 
			// selectAllToolStripMenuItem
			// 
			this->selectAllToolStripMenuItem->Name = "selectAllToolStripMenuItem";
			this->selectAllToolStripMenuItem->Size = System::Drawing::Size(201, 22);
			this->selectAllToolStripMenuItem->Text = "Select All";
			this->selectAllToolStripMenuItem->Click += gcnew System::EventHandler(this, &AttributeDialog::selectAllToolStripMenuItem_Click);
			// 
			// selectNoneToolStripMenuItem
			// 
			this->selectNoneToolStripMenuItem->Name = "selectNoneToolStripMenuItem";
			this->selectNoneToolStripMenuItem->Size = System::Drawing::Size(201, 22);
			this->selectNoneToolStripMenuItem->Text = "Select None";
			this->selectNoneToolStripMenuItem->Click += gcnew System::EventHandler(this, &AttributeDialog::selectNoneToolStripMenuItem_Click);
			// 
			// invertSelectionToolStripMenuItem
			// 
			this->invertSelectionToolStripMenuItem->Name = "invertSelectionToolStripMenuItem";
			this->invertSelectionToolStripMenuItem->Size = System::Drawing::Size(201, 22);
			this->invertSelectionToolStripMenuItem->Text = "Invert Selection";
			this->invertSelectionToolStripMenuItem->Click += gcnew System::EventHandler(this, &AttributeDialog::invertSelectionToolStripMenuItem_Click);
			// 
			// exportSelectedFeaturesToolStripMenuItem
			// 
			this->exportSelectedFeaturesToolStripMenuItem->Name = "exportSelectedFeaturesToolStripMenuItem";
			this->exportSelectedFeaturesToolStripMenuItem->Size = System::Drawing::Size(201, 22);
			this->exportSelectedFeaturesToolStripMenuItem->Text = "Export Selected Features";
			this->exportSelectedFeaturesToolStripMenuItem->Click += gcnew System::EventHandler(this, &AttributeDialog::exportSelectedFeaturesToolStripMenuItem_Click);
			// 
			// mnuTools
			// 
			this->mnuTools->DropDownItems->AddRange(gcnew array<System::Windows::Forms::ToolStripItem^>(6) {this->findToolStripMenuItem, this->replaceToolStripMenuItem, this->importFieldDefinitionsFromDBFToolStripMenuItem, this->fieldCalculatorToolToolStripMenuItem, this->generateOrUpdateMWShapeIDFieldsToolStripMenuItem, this->copyShapeIDsToSpecifiedFieldToolStripMenuItem});
			this->mnuTools->Name = "mnuTools";
			this->mnuTools->Size = System::Drawing::Size(48, 20);
			this->mnuTools->Text = "Tools";
			// 
			// findToolStripMenuItem
			// 
			this->findToolStripMenuItem->Name = "findToolStripMenuItem";
			this->findToolStripMenuItem->Size = System::Drawing::Size(277, 22);
			this->findToolStripMenuItem->Text = "Find";
			this->findToolStripMenuItem->Click += gcnew System::EventHandler(this, &AttributeDialog::findToolStripMenuItem_Click);
			// 
			// replaceToolStripMenuItem
			// 
			this->replaceToolStripMenuItem->Name = "replaceToolStripMenuItem";
			this->replaceToolStripMenuItem->Size = System::Drawing::Size(277, 22);
			this->replaceToolStripMenuItem->Text = "Replace";
			this->replaceToolStripMenuItem->Click += gcnew System::EventHandler(this, &AttributeDialog::replaceToolStripMenuItem_Click);
			// 
			// importFieldDefinitionsFromDBFToolStripMenuItem
			// 
			this->importFieldDefinitionsFromDBFToolStripMenuItem->Name = "importFieldDefinitionsFromDBFToolStripMenuItem";
			this->importFieldDefinitionsFromDBFToolStripMenuItem->Size = System::Drawing::Size(277, 22);
			this->importFieldDefinitionsFromDBFToolStripMenuItem->Text = "Append Field Definitions from DBF";
			this->importFieldDefinitionsFromDBFToolStripMenuItem->Click += gcnew System::EventHandler(this, &AttributeDialog::importFieldDefinitionsFromDBFToolStripMenuItem_Click);
			// 
			// fieldCalculatorToolToolStripMenuItem
			// 
			this->fieldCalculatorToolToolStripMenuItem->Name = "fieldCalculatorToolToolStripMenuItem";
			this->fieldCalculatorToolToolStripMenuItem->Size = System::Drawing::Size(277, 22);
			this->fieldCalculatorToolToolStripMenuItem->Text = "Field Calculator Tool";
			this->fieldCalculatorToolToolStripMenuItem->Click += gcnew System::EventHandler(this, &AttributeDialog::fieldCalculatorToolToolStripMenuItem_Click);
			// 
			// generateOrUpdateMWShapeIDFieldsToolStripMenuItem
			// 
			this->generateOrUpdateMWShapeIDFieldsToolStripMenuItem->Enabled = false;
			this->generateOrUpdateMWShapeIDFieldsToolStripMenuItem->Name = "generateOrUpdateMWShapeIDFieldsToolStripMenuItem";
			this->generateOrUpdateMWShapeIDFieldsToolStripMenuItem->Size = System::Drawing::Size(277, 22);
			this->generateOrUpdateMWShapeIDFieldsToolStripMenuItem->Text = "Generate or Update MWShapeID Fields";
			this->generateOrUpdateMWShapeIDFieldsToolStripMenuItem->Click += gcnew System::EventHandler(this, &AttributeDialog::generateOrUpdateMWShapeIDFieldsToolStripMenuItem_Click);
			// 
			// copyShapeIDsToSpecifiedFieldToolStripMenuItem
			// 
			this->copyShapeIDsToSpecifiedFieldToolStripMenuItem->Name = "copyShapeIDsToSpecifiedFieldToolStripMenuItem";
			this->copyShapeIDsToSpecifiedFieldToolStripMenuItem->Size = System::Drawing::Size(277, 22);
			this->copyShapeIDsToSpecifiedFieldToolStripMenuItem->Text = "Copy Shape IDs to Specified Field...";
			this->copyShapeIDsToSpecifiedFieldToolStripMenuItem->Click += gcnew System::EventHandler(this, &AttributeDialog::copyShapeIDsToSpecifiedFieldToolStripMenuItem_Click);
			// 
			// panel2
			// 
			this->panel2->Controls->Add(this->lblFilePath);
			this->panel2->Controls->Add(this->lblSelectedNumber);
			this->panel2->Controls->Add(this->toolStrip);
			this->panel2->Dock = System::Windows::Forms::DockStyle::Top;
			this->panel2->Location = System::Drawing::Point(0, 24);
			this->panel2->Name = "panel2";
			this->panel2->Size = System::Drawing::Size(597, 69);
			this->panel2->TabIndex = 3;
			// 
			// lblFilePath
			// 
			this->lblFilePath->AutoSize = true;
			this->lblFilePath->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->lblFilePath->Location = System::Drawing::Point(3, 51);
			this->lblFilePath->Name = "lblFilePath";
			this->lblFilePath->Size = System::Drawing::Size(70, 16);
			this->lblFilePath->TabIndex = 10;
			this->lblFilePath->Text = "File Name";
			// 
			// lblSelectedNumber
			// 
			this->lblSelectedNumber->AutoSize = true;
			this->lblSelectedNumber->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 9.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->lblSelectedNumber->Location = System::Drawing::Point(3, 25);
			this->lblSelectedNumber->Name = "lblSelectedNumber";
			this->lblSelectedNumber->Size = System::Drawing::Size(93, 15);
			this->lblSelectedNumber->TabIndex = 9;
			this->lblSelectedNumber->Text = "0 Row Selected";
			// 
			// toolStrip
			// 
			this->toolStrip->Items->AddRange(gcnew array<System::Windows::Forms::ToolStripItem^>(7) {this->tsbtnZoomToSelected, this->tsbtnShowSelected, this->tsbtnImportFieldsFromDBF, this->tsbtnFieldCalculator, this->tsbtnRefreshMap, this->tsbtnRefresh, this->tsbtnQuery});
			this->toolStrip->Location = System::Drawing::Point(0, 0);
			this->toolStrip->Name = "toolStrip";
			this->toolStrip->Size = System::Drawing::Size(597, 25);
			this->toolStrip->TabIndex = 8;
			this->toolStrip->Text = "ToolStrip";
			// 
			// tsbtnZoomToSelected
			// 
			this->tsbtnZoomToSelected->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
			this->tsbtnZoomToSelected->Image = TopoGraphicxGIS::Properties->Resources->zoom;
			this->tsbtnZoomToSelected->ImageTransparentColor = System::Drawing::Color::Magenta;
			this->tsbtnZoomToSelected->Name = "tsbtnZoomToSelected";
			this->tsbtnZoomToSelected->Size = System::Drawing::Size(23, 22);
			this->tsbtnZoomToSelected->Text = "ZoomToSelected";
			this->tsbtnZoomToSelected->Click += gcnew System::EventHandler(this, &AttributeDialog::tsbtnZoomToSelected_Click);
			// 
			// tsbtnShowSelected
			// 
			this->tsbtnShowSelected->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
			this->tsbtnShowSelected->Image = TopoGraphicxGIS::Properties->Resources->table_edit;
			this->tsbtnShowSelected->ImageTransparentColor = System::Drawing::Color::Magenta;
			this->tsbtnShowSelected->Name = "tsbtnShowSelected";
			this->tsbtnShowSelected->Size = System::Drawing::Size(23, 22);
			this->tsbtnShowSelected->Text = "ShowSelected";
			this->tsbtnShowSelected->Click += gcnew System::EventHandler(this, &AttributeDialog::tsbtnShowSelected_Click);
			// 
			// tsbtnImportFieldsFromDBF
			// 
			this->tsbtnImportFieldsFromDBF->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
			this->tsbtnImportFieldsFromDBF->Image = TopoGraphicxGIS::Properties->Resources->down;
			this->tsbtnImportFieldsFromDBF->ImageTransparentColor = System::Drawing::Color::Magenta;
			this->tsbtnImportFieldsFromDBF->Name = "tsbtnImportFieldsFromDBF";
			this->tsbtnImportFieldsFromDBF->Size = System::Drawing::Size(23, 22);
			this->tsbtnImportFieldsFromDBF->Text = "AppendFieldsFromDBF";
			this->tsbtnImportFieldsFromDBF->Click += gcnew System::EventHandler(this, &AttributeDialog::tsbtnImportFieldsFromDBF_Click);
			// 
			// tsbtnFieldCalculator
			// 
			this->tsbtnFieldCalculator->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
			this->tsbtnFieldCalculator->Image = TopoGraphicxGIS::Properties->Resources->calculator;
			this->tsbtnFieldCalculator->ImageTransparentColor = System::Drawing::Color::Magenta;
			this->tsbtnFieldCalculator->Name = "tsbtnFieldCalculator";
			this->tsbtnFieldCalculator->Size = System::Drawing::Size(23, 22);
			this->tsbtnFieldCalculator->Text = "FieldCalculator";
			this->tsbtnFieldCalculator->Click += gcnew System::EventHandler(this, &AttributeDialog::tsbtnFieldCalculator_Click);
			// 
			// tsbtnRefreshMap
			// 
			this->tsbtnRefreshMap->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
			this->tsbtnRefreshMap->Image = TopoGraphicxGIS::Properties->Resources->color_scheme;
			this->tsbtnRefreshMap->ImageTransparentColor = System::Drawing::Color::Magenta;
			this->tsbtnRefreshMap->Name = "tsbtnRefreshMap";
			this->tsbtnRefreshMap->Size = System::Drawing::Size(23, 22);
			this->tsbtnRefreshMap->Text = "Refresh coloring scheme";
			this->tsbtnRefreshMap->Click += gcnew System::EventHandler(this, &AttributeDialog::tsbtnRefreshMap_Click);
			// 
			// tsbtnRefresh
			// 
			this->tsbtnRefresh->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
			this->tsbtnRefresh->Image = TopoGraphicxGIS::Properties->Resources->refresh;
			this->tsbtnRefresh->ImageTransparentColor = System::Drawing::Color::Magenta;
			this->tsbtnRefresh->Name = "tsbtnRefresh";
			this->tsbtnRefresh->Size = System::Drawing::Size(23, 22);
			this->tsbtnRefresh->Text = "Refresh Records to original";
			this->tsbtnRefresh->Click += gcnew System::EventHandler(this, &AttributeDialog::tsbtnRefresh_Click);
			// 
			// tsbtnQuery
			// 
			this->tsbtnQuery->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
			this->tsbtnQuery->Image = TopoGraphicxGIS::Properties->Resources->script;
			this->tsbtnQuery->ImageTransparentColor = System::Drawing::Color::Magenta;
			this->tsbtnQuery->Name = "tsbtnQuery";
			this->tsbtnQuery->Size = System::Drawing::Size(23, 22);
			this->tsbtnQuery->Text = "Query";
			this->tsbtnQuery->Click += gcnew System::EventHandler(this, &AttributeDialog::tsbtnQuery_Click);
			// 
			// dataGridView1
			// 
			this->dataGridView1->AllowUserToResizeRows = false;
			this->dataGridView1->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dataGridView1->Dock = System::Windows::Forms::DockStyle::Fill;
			this->dataGridView1->Location = System::Drawing::Point(0, 93);
			this->dataGridView1->Name = "dataGridView1";
			this->dataGridView1->Size = System::Drawing::Size(597, 346);
			this->dataGridView1->TabIndex = 4;
			this->dataGridView1->SelectionChanged += gcnew System::EventHandler(this, &AttributeDialog::dataGridView1_SelectionChanged);
			// 
			// AttributeDialog
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(597, 488);
			this->Controls->Add(this->dataGridView1);
			this->Controls->Add(this->panel2);
			this->Controls->Add(this->panel1);
			this->Controls->Add(this->menuStrip1);
			this->Icon = (safe_cast<System::Drawing::Icon^>(resources->GetObject("$this.Icon")));
			this->MainMenuStrip = this->menuStrip1;
			this->Name = "AttributeDialog";
			this->StartPosition = System::Windows::Forms::FormStartPosition::Manual;
			this->Text = "Attribute Table Editor";
			this->panel1->ResumeLayout(false);
			this->panel1->PerformLayout();
			this->menuStrip1->ResumeLayout(false);
			this->menuStrip1->PerformLayout();
			this->panel2->ResumeLayout(false);
			this->panel2->PerformLayout();
			this->toolStrip->ResumeLayout(false);
			this->toolStrip->PerformLayout();
			(safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}

		void AttributeDialog::SelectFeatures(IEnumerable<IFeature^> ^features)
		{
			// Prevent infinite recursion by checking to ensure that the update did not originate from here.
			if (_ignoreSelectionChanged)
			{
				return;
			}
			List<int> ^rows = gcnew List<int>();
			for each (IFeature ^f in features)
			{
				rows->Add(f->FID);
			}
			_ignoreSelectionChanged = true;
			dataGridView1->ClearSelection();
			for each (int row in rows)
			{
				//dataGridView1.SelectedRows[row].Selected = true;
				//It should be full row of collectiion
				dataGridView1->Rows[row]->Selected = true;
				dataGridView1->FirstDisplayedScrollingRowIndex = row;

			}
			DisplaySelectedRowNumberLable(rows->Count);
			dataGridView1->Refresh();
			_ignoreSelectionChanged = false;
		}

		void AttributeDialog::DisplaySelectedRowNumberLable(int numRows)
		{
			lblSelectedNumber->Text = (numRows + " of " + (dataGridView1->RowCount - 1) + " Slected");
		}

		void AttributeDialog::DisplayFilePathLable(String ^file)
		{
			lblFilePath->Text = file;
		}

		void AttributeDialog::SellectAllRow()
		{
			// Prevent infinite recursion by checking to ensure that the update did not originate from here.
			if (_ignoreSelectionChanged)
			{
				return;
			}
			_ignoreSelectionChanged = false;
			SelectAll();
			OnSelectionChanged();
		}

		bool AttributeDialog::ShowSelectedRows::get()
		{
			return _showSelectedRows;
		}

		void AttributeDialog::ShowSelectedRows::set(bool value)
		{
			_showSelectedRows = value;
		}

		Object ^AttributeDialog::DataSource::get()
		{
			return dataGridView1->DataSource;
		}

		void AttributeDialog::DataSource::set(Object ^value)
		{
			dataGridView1->DataSource = value;
		}

		DataGridViewSelectedRowCollection ^AttributeDialog::Selection::get()
		{
			return dataGridView1->SelectedRows;
		}

		bool AttributeDialog::IgnoreSelectionChanged::get()
		{
			return _ignoreSelectionChanged;
		}

		void AttributeDialog::IgnoreSelectionChanged::set(bool value)
		{
			_ignoreSelectionChanged = value;
		}

		int AttributeDialog::CurrentIndexRow::get()
		{
			return _index;
		}

		void AttributeDialog::CurrentIndexRow::set(int value)
		{
			_index = value;
		}

		void AttributeDialog::FeatureSetData::set(IFeatureSet ^value)
		{
			_fs = value;
		}

		IFeatureSet ^AttributeDialog::FeatureSetData::get()
		{
			return _fs;
		}

		void AttributeDialog::button1_click(Object ^sender, EventArgs ^e)
		{
			if (MessageBox::Show("Would you like to save the changes?","Conformation",MessageBoxButtons::YesNo,MessageBoxIcon::Question) == System::Windows::Forms::DialogResult::Yes)
			{
				ApplyClickedButton();
			}
			Hide();
		}

		void AttributeDialog::dataGridView1_SelectionChanged(Object ^sender, EventArgs ^e)
		{
			OnSelectionChanged();
		}

		void AttributeDialog::tsbtnQuery_Click(Object ^sender, EventArgs ^e)
		{
			if (QueryExe() == false)
			{
				MessageBox::Show("Could not Execute the Query");
			}
		}

		void AttributeDialog::tsbtnRefresh_Click(Object ^sender, EventArgs ^e)
		{
			RefreshDataGridView();
		}

		void AttributeDialog::tsbtnRefreshMap_Click(Object ^sender, EventArgs ^e)
		{
			OnRefreshMap();
		}

		void AttributeDialog::tsbtnFieldCalculator_Click(Object ^sender, EventArgs ^e)
		{
			FieldCalculationEexcute();
		}

		void AttributeDialog::tsbtnImportFieldsFromDBF_Click(Object ^sender, EventArgs ^e)
		{
			if (ImportFieldsFromDbf() == false)
			{
				MessageBox::Show("Could not Import Colum fields");
			}
		}

		void AttributeDialog::tsbtnShowSelected_Click(Object ^sender, EventArgs ^e)
		{
			if (_showSelectedRows == false)
			{
				_showSelectedRows = true;
			}
			else
			{
				_showSelectedRows = false;
			}

			SelectedShowRow();
		}

		void AttributeDialog::btnApply_Click(Object ^sender, EventArgs ^e)
		{
			ApplyClickedButton();
		}

		void AttributeDialog::tsbtnZoomToSelected_Click(Object ^sender, EventArgs ^e)
		{
			OnSelectioinZoom();
		}

		void AttributeDialog::OnClosing(CancelEventArgs ^e)
		{
			_ignoreSelectionChanged = true;
			System::Windows::Forms::Form::OnClosing(e);
		}

		void AttributeDialog::OnSelectionChanged()
		{
			if (_ignoreSelectionChanged)
			{
				return;
			}
			_ignoreSelectionChanged = true;
			SelectionChanged(this, gcnew EventArgs());
			_ignoreSelectionChanged = false;
		}

		void AttributeDialog::OnSelectioinZoom()
		{
			if (_ignoreSelectionChanged)
			{
				return;
			}
			_ignoreSelectionChanged = true;
			//if (tsbtnZoomToSelected.Click != null) 
			SelectioinZoom(this, gcnew EventArgs());
			_ignoreSelectionChanged = false;
		}

		void AttributeDialog::OnRefreshMap()
		{
			if (_ignoreSelectionChanged)
			{
				return;
			}
			_ignoreSelectionChanged = true;

			//Call the event Handeler
			RefreshMap(this, gcnew EventArgs());
			_ignoreSelectionChanged = false;
		}

		void AttributeDialog::OnzoomToShapeBeingEdited()
		{
			if (_ignoreSelectionChanged)
			{
				return;
			}
			_ignoreSelectionChanged = true;

			//Call the event Handeler

			ZoomToShapeBeingEdited(this, gcnew EventArgs());
			_ignoreSelectionChanged = false;
		}

		void AttributeDialog::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void AttributeDialog::addFieldToolStripMenuItem_Click(Object ^sender, EventArgs ^e)
		{
			if (CreateNewColumn() == false)
			{
				MessageBox::Show("Could not create new field");
			}
		}

		void AttributeDialog::removeFieldToolStripMenuItem_Click(Object ^sender, EventArgs ^e)
		{
			List<String^> ^field = gcnew List<String^>();
			List<String^> ^selectedField = gcnew List<String^>();

			//collect the field
			DataTable ^dt = dynamic_cast<DataTable^>(dataGridView1->DataSource);
			if (dt == nullptr)
			{
				return;
			}
			for each (DataColumn ^dc in dt->Columns)
			{
				field->Add(dc->ToString());
			}
			frmDeleteField ^frmDel = gcnew frmDeleteField(field);
			if (frmDel->ShowDialog() == System::Windows::Forms::DialogResult::OK)
			{
				if (MessageBox::Show(MessageStrings::RemoveFields, MessageStrings::Confirm, MessageBoxButtons::YesNo, MessageBoxIcon::Question) == System::Windows::Forms::DialogResult::Yes)
				{
					selectedField = frmDel->SelectedFieldIdList;
				}
			}
			for each (String ^fi in selectedField)
			{
				dt->Columns->Remove(fi);
			}
		}

		void AttributeDialog::renameFieldToolStripMenuItem_Click(Object ^sender, EventArgs ^e)
		{
			//collect the field
			List<String^> ^field = gcnew List<String^>();
			DataTable ^dt = dynamic_cast<DataTable^>(dataGridView1->DataSource);
			if (dt == nullptr)
			{
				return;
			}
			for each (DataColumn ^dc in dt->Columns)
			{
				field->Add(dc->ToString());
			}

			ReNameField ^reNameField = gcnew ReNameField(field);
			if (reNameField->ShowDialog() != System::Windows::Forms::DialogResult::OK)
			{
				return;
			}
			int index = dt->Columns->IndexOf(reNameField->ResultCombination[0]);
			dt->Columns[index]->ColumnName = reNameField->ResultCombination[1]; //rename column
		}

		void AttributeDialog::showOnlySelectedShapesToolStripMenuItem_Click(Object ^sender, EventArgs ^e)
		{
			if (_showSelectedRows == false)
			{
				_showSelectedRows = true;
			}
			else
			{
				_showSelectedRows = false;
			}

			SelectedShowRow();
		}

		void AttributeDialog::zoomToSelectedShapesToolStripMenuItem_Click(Object ^sender, EventArgs ^e)
		{
			OnSelectioinZoom();
		}

		void AttributeDialog::zoomToShapeBeingEditedToolStripMenuItem_Click(Object ^sender, EventArgs ^e)
		{
			if (dataGridView1->CurrentRow == nullptr)
			{
				return;
			}
			_index = dataGridView1->CurrentRow->Index; //get current curser point
			OnzoomToShapeBeingEdited();
		}

		void AttributeDialog::flashSelectedShapesToolStripMenuItem_Click(Object ^sender, EventArgs ^e)
		{

		}

		void AttributeDialog::queryToolStripMenuItem_Click(Object ^sender, EventArgs ^e)
		{
			if (QueryExe() == false)
			{
				MessageBox::Show(MessageStrings::CouldNotExecuteQuery);
			}
		}

		void AttributeDialog::selectAllToolStripMenuItem_Click(Object ^sender, EventArgs ^e)
		{
			SelectAll();
			OnSelectionChanged();
		}

		void AttributeDialog::selectNoneToolStripMenuItem_Click(Object ^sender, EventArgs ^e)
		{
			SelectNone();
			OnSelectionChanged();
		}

		void AttributeDialog::invertSelectionToolStripMenuItem_Click(Object ^sender, EventArgs ^e)
		{
			InvertSelection();
			OnSelectionChanged();
		}

		void AttributeDialog::findToolStripMenuItem_Click(Object ^sender, EventArgs ^e)
		{
			InputBox ^inbox = gcnew InputBox(MessageStrings::EnterFindString, MessageStrings::Find);
			if (inbox->ShowDialog() != System::Windows::Forms::DialogResult::OK)
			{
				return;
			}

			String ^exp = inbox->Result;
			if (exp == nullptr)
			{
				return;
			}
			if (FindString(exp) == false)
			{
				MessageBox::Show(MessageStrings::NoMatch);
			}

		}

		void AttributeDialog::exportSelectedFeaturesToolStripMenuItem_Click(Object ^sender, EventArgs ^e)
		{
			DataGridViewSelectedRowCollection ^selectedRow = dataGridView1->SelectedRows;
			IFeatureSet ^tempFs = gcnew FeatureSet();
			if (selectedRow->Count == 0)
			{
				return; //no row selected
			}
			SaveFileDialog ^sdlg = gcnew SaveFileDialog();
			sdlg->Filter = "Rich Text Files (*.shp )|*.SHP";
			if (sdlg->ShowDialog() == System::Windows::Forms::DialogResult::OK)
			{
				for each (DataGridViewRow ^dgRow in selectedRow)
				{
					tempFs->Features->Add(_fs->Features[dgRow->Index]);
				}
				tempFs->SaveAs(sdlg->FileName, true);
			}
		}

		void AttributeDialog::replaceToolStripMenuItem_Click(Object ^sender, EventArgs ^e)
		{
			Replace ^frmReplace = gcnew Replace();
			if (frmReplace->ShowDialog() != System::Windows::Forms::DialogResult::OK)
			{
				return;
			}
			String ^findString = frmReplace->FindString;
			String ^replaceString = frmReplace->ReplaceString;
			if (ReplaceString(findString, replaceString) == false)
			{
				MessageBox::Show(MessageStrings::CouldNotFindReplace);
			}
		}

		void AttributeDialog::importFieldDefinitionsFromDBFToolStripMenuItem_Click(Object ^sender, EventArgs ^e)
		{
			if (ImportFieldsFromDbf() == false)
			{
				MessageBox::Show(MessageStrings::FieldImportFailed);
			}
		}

		void AttributeDialog::fieldCalculatorToolToolStripMenuItem_Click(Object ^sender, EventArgs ^e)
		{
			FieldCalculationEexcute();
		}

		void AttributeDialog::generateOrUpdateMWShapeIDFieldsToolStripMenuItem_Click(Object ^sender, EventArgs ^e)
		{

		}

		void AttributeDialog::copyShapeIDsToSpecifiedFieldToolStripMenuItem_Click(Object ^sender, EventArgs ^e)
		{
			List<String^> ^field = gcnew List<String^>();
			DataTable ^dt = dynamic_cast<DataTable^>(dataGridView1->DataSource);
			bool IsNew = false;
			String ^fieldName;
			if (dt == nullptr)
			{
				return;
			}
			for each (DataColumn ^dc in dt->Columns)
			{
				field->Add(dc->ToString());
			}
			SelectField ^frmSeFie = gcnew SelectField(field);
			if (frmSeFie->ShowDialog() == System::Windows::Forms::DialogResult::OK)
			{
				fieldName = frmSeFie->FieldName;
				int index = _fs->DataTable->Columns->IndexOf(frmSeFie->FieldName);
				if (index == -1)
				{
					IsNew = true;
				}
				if (CopyFid(fieldName,IsNew) == false)
				{
					MessageBox::Show("Could not copy FID");
				}
			}
		}

		void AttributeDialog::SelectedShowRow()
		{
			DataGridViewSelectedRowCollection ^dtgSelectedRows = dataGridView1->SelectedRows; //take the selected rows

				if (_showSelectedRows)
				{
					if (dtgSelectedRows->Count == 0)
					{
						return;
					}

					DataTable ^dt = gcnew DataTable();
					int noOfCol = _fs->DataTable->Columns->Count;
					//Add all column header
					for (int i = 0; i < noOfCol; i++)
					{
						DataColumn ^dtcol = gcnew DataColumn(_fs->DataTable->Columns[i].ToString(), _fs->DataTable->Columns[i].DataType);
						dt->Columns->Add(dtcol);
					}

					//Add all the selected rows
					for each (DataGridViewRow ^row in dtgSelectedRows)
					{
						//Create new datarow that match to the table.
						DataRow ^dr = dt->NewRow();
						//Add all the cloum field to that particular dataRow
						for (int i = 0; i < noOfCol; i++)
						{
							dr[i] = _fs->DataTable->Rows[row->Index].ItemArray[i];
						}
						dt->Rows->Add(dr);
					}
					dataGridView1->DataSource = dt;
				}
				else
				{
					dataGridView1->DataSource = _fs->DataTable;
					dataGridView1->ClearSelection();
				}
		}

		void AttributeDialog::FieldCalculationEexcute()
		{
			AttributeCalculator ^attributeCal = gcnew AttributeCalculator();
			attributeCal->Show();
			attributeCal->FeatureSet = _fs;
			List<String^> ^fieldList = gcnew List<String^>();
			for each (DataColumn ^dataCol in _fs->DataTable->Columns)
			{
				fieldList->Add(dataCol->ToString());
			}

			attributeCal->LoadTableField(fieldList); //Load all fields
			attributeCal->NewFieldAdded += gcnew System::EventHandler(this, &AttributeDialog::attributeCal_NewFieldAdded); //when user click new field to put the calulated values.

		}

		void AttributeDialog::attributeCal_NewFieldAdded(Object ^sender, EventArgs ^e)
		{
			AttributeCalculator ^attributeCal = dynamic_cast<AttributeCalculator^>(sender);
			if (attributeCal != nullptr)
			{
				_fs = attributeCal->FeatureSet;
			}
		}

		void AttributeDialog::ApplyClickedButton()
		{
			DataTable ^dt = dynamic_cast<DataTable^>(dataGridView1->DataSource);
			if (dt == nullptr)
			{
				return;
			}
			int noOfCol = dt->Columns->Count;

			//Add all column header
			for (int i = 0; i < dt->Columns->Count; i++)
			{
				DataColumn ^dtcol = gcnew DataColumn(dt->Columns[i].ToString(), dt->Columns[i].DataType);

				if (_fs->DataTable->Columns->Contains(dtcol->ColumnName) == false) //Do not copy if already exist
				{
					_fs->DataTable->Columns->Add(dtcol);
				}
			}

			//Add all the records
			for (int r = 0;r < dt->Rows->Count;r++)
			{
				//Create new datarow that match to the table.
				DataRow ^dr = _fs->DataTable->NewRow();
				//Add all the cloum field to that particular dataRow
				for (int i = 0; i < noOfCol; i++)
				{
					_fs->DataTable->Rows[r][i] = dt->Rows[r].ItemArray[i];
				}
			}

			if (noOfCol == 0)
			{
				MessageBox::Show(MessageStrings::NoRowInTable);
				return;
			}
			_fs->Save();
			return;
		}

		void AttributeDialog::RefreshDataGridView()
		{
			if (_fs->DataTable != nullptr)
			{
				_fs->FillAttributes();
			}
			else
			{
				return;
			}
			dataGridView1->DataSource = _fs->DataTable;
			return;
		}

		bool AttributeDialog::ImportFieldsFromDbf()
		{
			OpenFileDialog ^dlg = gcnew OpenFileDialog();
			dlg->Filter = "Rich Text Files (*.dbf)|*.DBF";
			FeatureSet ^fs = gcnew FeatureSet();
			FeatureSet ^fsTemp = gcnew FeatureSet();
			fsTemp->CopyFeatures(_fs, true);
			if (dlg->ShowDialog() != System::Windows::Forms::DialogResult::OK)
			{
				return false;
			}
			String ^shapeFilePath2 = dlg->FileName;
			int count = shapeFilePath2->Length;
			shapeFilePath2 = shapeFilePath2->Remove(count - 4, 4); //remove the extension of the file
			shapeFilePath2 = shapeFilePath2 + ".shp"; //add
			fs->Open(shapeFilePath2);
			//fs.FillAttributes();//No need to fill since we take only schema.

			int noOfCol = fs->DataTable->Columns->Count;
			//Add all column header
			for (int i = 0; i < noOfCol; i++)
			{
				DataColumn ^dtcol = gcnew DataColumn(fs->DataTable->Columns[i].ColumnName, fs->DataTable->Columns[i].DataType);
				if (fsTemp->DataTable->Columns->Contains(fs->DataTable->Columns[i].ColumnName) == false)
				{
					fsTemp->DataTable->Columns->Add(dtcol);
				}
			}
			dataGridView1->DataSource = fsTemp->DataTable;
			return true;
		}

		bool AttributeDialog::QueryExe()
		{

			QueryDialog ^sqlFrm = gcnew QueryDialog();
			sqlFrm->Table = _fs->DataTable; //Set table
			List<IFeature^> ^resultFetureList = gcnew List<IFeature^>();
			resultFetureList->Clear();
			String ^resultExpresion = nullptr;
			if (sqlFrm->ShowDialog() == System::Windows::Forms::DialogResult::OK)
			{
				resultExpresion = sqlFrm->Expression; //get experession
			}
			if (resultExpresion != nullptr)
			{
				Cursor->Current = Cursors::WaitCursor;
				resultFetureList = _fs->SelectByAttribute(resultExpresion); //execute expression
				Cursor->Current = Cursors::Default;

				//Progress bar setting
				progressBar->Visible = true;
				progressBar->Minimum = 0;
				progressBar->Maximum = resultFetureList->Count;
				progressBar->Value = 1;
				progressBar->Step = 1;

				dataGridView1->ClearSelection();
				for each (IFeature ^f in resultFetureList)
				{
					dataGridView1->Rows[f->FID]->Selected = true;
					progressBar->PerformStep();
				}
				OnSelectionChanged();
				dataGridView1->Refresh();
			}
			else
			{
				return false;
			}

			return true;
		}

		bool AttributeDialog::CreateNewColumn()
		{
			AddNewColum ^addCol = gcnew AddNewColum();
			DataTable ^dt = dynamic_cast<DataTable^>(dataGridView1->DataSource);
			if (dt == nullptr)
			{
				return false;
			}
			if (addCol->ShowDialog() != System::Windows::Forms::DialogResult::OK)
			{
				return false;
			}
			dt->Columns->Add(addCol->Name, addCol->Type);

			return true;
		}

		void AttributeDialog::SelectAll()
		{
			if (_ignoreSelectionChanged)
			{
				return;
			}

			_ignoreSelectionChanged = true;
			for (int i = 0; i < dataGridView1->RowCount - 1; i++)
			{
				dataGridView1->Rows[i]->Selected = true;
			}
			_ignoreSelectionChanged = false;
		}

		void AttributeDialog::SelectNone()
		{
			if (_ignoreSelectionChanged)
			{
				return;
			}

			_ignoreSelectionChanged = true;
			for (int i = 0; i < dataGridView1->RowCount - 1; i++)
			{
				if (dataGridView1->Rows[i].Selected)
				{
					dataGridView1->Rows[i]->Selected = false;
				}
			}
			_ignoreSelectionChanged = false;
		}

		void AttributeDialog::InvertSelection()
		{
			if (_ignoreSelectionChanged)
			{
				return;
			}

			_ignoreSelectionChanged = true;
			for (int i = 0; i < dataGridView1->RowCount - 1; i++)
			{
				if (dataGridView1->Rows[i].Selected)
				{
					dataGridView1->Rows[i]->Selected = false;
				}
				else
				{
					dataGridView1->Rows[i]->Selected = true;
				}
			}
			_ignoreSelectionChanged = false;
		}

		bool AttributeDialog::FindString(String ^exp)
		{

			if (exp == nullptr)
			{
				return false;
			}
			exp->Trim();
			exp = exp->ToLower();
			bool rowFiended = false;
			String ^dgExp;
			int numRow = dataGridView1->RowCount;
			int numCol = dataGridView1->ColumnCount;
			progressBar->Visible = true;
			progressBar->Minimum = 0;
			progressBar->Maximum = numRow - 1;
			progressBar->Value = 1;
			progressBar->Step = 1;

			int category;
			if (exp->IndexOf("*", 0) == 0) //stating with "*"
			{
				category = 1;
				exp = exp->Remove(0, 1);
			}
			else if (exp->IndexOf("*", exp->Length - 1) == exp->Length - 1) //ending with "*"
			{
				category = 2;
				exp = exp->Remove(exp->Length - 1, 1);
			}
			else //take as normal case
			{
				category = 0;
			}

			for (int r = 0; r < numRow; r++)
			{
				//******Progress Bar
				progressBar->PerformStep();

				for (int c = 0; c < numCol; c++)
				{
					if (dataGridView1[c, r]->Value == nullptr)
					{
						continue;
					}
					dgExp = dataGridView1[c, r]->Value->ToString(); //cell value
					dgExp = dgExp->ToLower();
					if (category == 1) //stating with "*"
					{
						if (dgExp->EndsWith(exp)) //check it occur at the end
						{
							dataGridView1->Rows[r]->Selected = true;
							rowFiended = true;
						}
					}
					else if (category == 2) //ending with "*"
					{
						if (dgExp->StartsWith(exp)) //check it occur at the begining
						{
							dataGridView1->Rows[r]->Selected = true;
							rowFiended = true;
						}
					}
					else //take as normal case
					{
						if (dgExp == exp) //check it occur exacly same work
						{
							dataGridView1->Rows[r]->Selected = true;
							rowFiended = true;
						}
					}
				}
			}
			OnSelectionChanged();
			dataGridView1->Refresh();
			return rowFiended;

		}

		bool AttributeDialog::ReplaceString(String ^exp, String ^expReplace)
		{
			if (exp == nullptr)
			{
				return false;
			}
			exp->Trim();
			exp = exp->ToLower();
			bool rowFiended = false;
			String ^dgExp;
			int numRow = dataGridView1->RowCount;
			int numCol = dataGridView1->ColumnCount;
			progressBar->Visible = true;
			progressBar->Minimum = 0;
			progressBar->Maximum = numRow - 1;
			progressBar->Value = 1;
			progressBar->Step = 1;

			int category;
			if (exp->IndexOf("*", 0) == 0) //stating with "*"
			{
				category = 1;
				exp = exp->Remove(0, 1);
			}
			else if (exp->IndexOf("*", exp->Length - 1) == exp->Length - 1) //ending with "*"
			{
				category = 2;
				exp = exp->Remove(exp->Length - 1, 1);
			}
			else //take as normal case
			{
				category = 0;
			}

			for (int r = 0; r < numRow; r++)
			{
				//******Progress Bar
				progressBar->PerformStep();

				for (int c = 0; c < numCol; c++)
				{
					if (dataGridView1[c, r]->Value == nullptr)
					{
						continue;
					}
					dgExp = dataGridView1[c, r]->Value->ToString(); //cell value
					dgExp = dgExp->ToLower();
					bool itemReplaced = false;
					if (category == 1) //stating with "*"
					{
						if (dgExp->EndsWith(exp)) //check it occur at the end
						{
							dataGridView1->Rows[r]->Selected = true;
							rowFiended = true;
							itemReplaced = true;
						}
					}
					else if (category == 2) //ending with "*"
					{
						if (dgExp->StartsWith(exp)) //check it occur at the begining
						{
							dataGridView1->Rows[r]->Selected = true;
							rowFiended = true;
							itemReplaced = true;
						}
					}
					else //take as normal case
					{
						if (dgExp == exp) //check it occur exacly same work
						{
							dataGridView1->Rows[r]->Selected = true;
							rowFiended = true;
							itemReplaced = true;
						}
					}
					//Replace the values
					if (itemReplaced)
					{
						if (dataGridView1[c, r]->ValueType == String::typeid)
						{
							dataGridView1[c, r]->Value = expReplace;
						}
						else if (dataGridView1[c, r]->ValueType == double::typeid)
						{
							dataGridView1[c, r]->Value = Convert::ToDouble(expReplace);
						}
						else if (dataGridView1[c, r]->ValueType == int::typeid)
						{
							dataGridView1[c, r]->Value = Convert::ToInt32(expReplace);
						}
						else
						{
							MessageBox::Show("Unfamilier datatype to replace");
							return false;
						}
					}
				}
			}
			OnSelectionChanged();
			dataGridView1->Refresh();
			return rowFiended;
		}

		bool AttributeDialog::CopyFid(String ^field, bool isNewField)
		{
			if (field == nullptr)
			{
				return false;
			}
			int colIndex = -1;
			if (isNewField == true) //create now field
			{
				DataTable ^dt = dynamic_cast<DataTable^>(dataGridView1->DataSource);
				dt->Columns->Add(field, int::typeid);
				dataGridView1->DataSource = dt;
				colIndex = _fs->DataTable->Columns->Count - 1;

			}
			else
			{
				for each (DataColumn ^dtCol in _fs->DataTable->Columns) //Take Column Index
				{
					if (field == dtCol->ColumnName)
					{
						colIndex = dtCol->Ordinal;
					}
				}
				if (colIndex == -1)
				{
					MessageBox::Show("Could not find the field in datagrid colums");
					return false;
				}
			}

			for (int i = 0; i < _fs->DataTable->Rows->Count; i++) //assign the values
			{
				dataGridView1[colIndex, i]->Value = i;
			}

			return true;
		}
	}
}
