//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "AttributeDialog.h"
#include "MapWindow.Forms.frmDeleteField.h"
#include "MapWindow.Forms.ReNameField.h"
#include "../InputBox.h"
#include "MapWindow.Forms.Replace.h"
#include "MapWindow.Forms.AttributeCalculator.h"
#include "../QueryDialog.h"
#include "MapWindow.Forms.AddNewColum.h"

using namespace MapWindow::Data;
using namespace MapWindow::Drawing;
using namespace MapWindow::Forms::Attributes;
namespace MapWindow
{
	namespace Forms
	{

		AttributeDialog::AttributeDialog()
		{
			InitializeComponent();
			Configure();
		}

		AttributeDialog::AttributeDialog(IFeatureLayer *parentLayer)
		{
			_ifeatureLayer = parentLayer;
			parentLayer->SelectedFeatures.Changed += SelectedFeaturesChanged;
			InitializeComponent();
			Configure();
		}

		void AttributeDialog::Configure()
		{
			dataGridView1->Font = new Font(L"Arial Unicode MS", 10, FontStyle::Regular);
		}

		void AttributeDialog::SelectedFeaturesChanged(std::any sender, EventArgs *e)
		{
			if (_ignoreSelectionChanged)
			{
				return;
			}
			IFilterCollection *fc = dynamic_cast<IFilterCollection*>(sender);

			std::vector<int> rows;
			if (fc != nullptr)
			{
				for (auto f : fc)
				{
					rows.push_back(f->FID);
				}
			}
			_ignoreSelectionChanged = true;
			dataGridView1->ClearSelection();

			for (auto row : rows)
			{
				dataGridView1->Rows[row]->Selected = true;
				dataGridView1->FirstDisplayedScrollingRowIndex = row;
			}
			DisplaySelectedRowNumberLable(rows.size());
			dataGridView1->Refresh();
			_ignoreSelectionChanged = false;
		}

		void AttributeDialog::InitializeComponent()
		{
			System::ComponentModel::ComponentResourceManager *resources = new System::ComponentModel::ComponentResourceManager(AttributeDialog::typeid);
			this->panel1 = new System::Windows::Forms::Panel();
			this->btnClose = new System::Windows::Forms::Button();
			this->btnApply = new System::Windows::Forms::Button();
			this->progressBar = new System::Windows::Forms::ProgressBar();
			this->lblUpdateTable = new System::Windows::Forms::Label();
			this->menuStrip1 = new System::Windows::Forms::MenuStrip();
			this->mnuEdit = new System::Windows::Forms::ToolStripMenuItem();
			this->addFieldToolStripMenuItem = new System::Windows::Forms::ToolStripMenuItem();
			this->removeFieldToolStripMenuItem = new System::Windows::Forms::ToolStripMenuItem();
			this->renameFieldToolStripMenuItem = new System::Windows::Forms::ToolStripMenuItem();
			this->mnuView = new System::Windows::Forms::ToolStripMenuItem();
			this->showOnlySelectedShapesToolStripMenuItem = new System::Windows::Forms::ToolStripMenuItem();
			this->zoomToSelectedShapesToolStripMenuItem = new System::Windows::Forms::ToolStripMenuItem();
			this->zoomToShapeBeingEditedToolStripMenuItem = new System::Windows::Forms::ToolStripMenuItem();
			this->flashSelectedShapesToolStripMenuItem = new System::Windows::Forms::ToolStripMenuItem();
			this->mnuSelection = new System::Windows::Forms::ToolStripMenuItem();
			this->queryToolStripMenuItem = new System::Windows::Forms::ToolStripMenuItem();
			this->selectAllToolStripMenuItem = new System::Windows::Forms::ToolStripMenuItem();
			this->selectNoneToolStripMenuItem = new System::Windows::Forms::ToolStripMenuItem();
			this->invertSelectionToolStripMenuItem = new System::Windows::Forms::ToolStripMenuItem();
			this->exportSelectedFeaturesToolStripMenuItem = new System::Windows::Forms::ToolStripMenuItem();
			this->mnuTools = new System::Windows::Forms::ToolStripMenuItem();
			this->findToolStripMenuItem = new System::Windows::Forms::ToolStripMenuItem();
			this->replaceToolStripMenuItem = new System::Windows::Forms::ToolStripMenuItem();
			this->importFieldDefinitionsFromDBFToolStripMenuItem = new System::Windows::Forms::ToolStripMenuItem();
			this->fieldCalculatorToolToolStripMenuItem = new System::Windows::Forms::ToolStripMenuItem();
			this->generateOrUpdateMWShapeIDFieldsToolStripMenuItem = new System::Windows::Forms::ToolStripMenuItem();
			this->copyShapeIDsToSpecifiedFieldToolStripMenuItem = new System::Windows::Forms::ToolStripMenuItem();
			this->panel2 = new System::Windows::Forms::Panel();
			this->lblFilePath = new System::Windows::Forms::Label();
			this->lblSelectedNumber = new System::Windows::Forms::Label();
			this->toolStrip = new System::Windows::Forms::ToolStrip();
			this->tsbtnZoomToSelected = new System::Windows::Forms::ToolStripButton();
			this->tsbtnShowSelected = new System::Windows::Forms::ToolStripButton();
			this->tsbtnImportFieldsFromDBF = new System::Windows::Forms::ToolStripButton();
			this->tsbtnFieldCalculator = new System::Windows::Forms::ToolStripButton();
			this->tsbtnRefreshMap = new System::Windows::Forms::ToolStripButton();
			this->tsbtnRefresh = new System::Windows::Forms::ToolStripButton();
			this->tsbtnQuery = new System::Windows::Forms::ToolStripButton();
			this->dataGridView1 = new System::Windows::Forms::DataGridView();
			this->panel1->SuspendLayout();
			this->menuStrip1->SuspendLayout();
			this->panel2->SuspendLayout();
			this->toolStrip->SuspendLayout();
			(static_cast<System::ComponentModel::ISupportInitialize*>(this->dataGridView1))->BeginInit();
			this->SuspendLayout();
			// 
			// panel1
			// 
			this->panel1->Controls->Add(this->btnClose);
			this->panel1->Controls->Add(this->btnApply);
			this->panel1->Controls->Add(this->progressBar);
			this->panel1->Controls->Add(this->lblUpdateTable);
			this->panel1->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->panel1->Location = new System::Drawing::Point(0, 439);
			this->panel1->Name = L"panel1";
			this->panel1->Size = new System::Drawing::Size(597, 49);
			this->panel1->TabIndex = 1;
			// 
			// btnClose
			// 
			this->btnClose->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnClose->Location = new System::Drawing::Point(510, 14);
			this->btnClose->Name = L"btnClose";
			this->btnClose->Size = new System::Drawing::Size(75, 23);
			this->btnClose->TabIndex = 0;
			this->btnClose->Text = L"&Close";

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
