//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "FeatureIdentifier.h"
#include "ListBoxDialog.h"

using namespace MapWindow::Data;
using namespace MapWindow::Drawing;
using namespace MapWindow::Components;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Forms
	{

		void FeatureIdentifier::InitializeComponent()
		{
			this->splitContainer1 = new System::Windows::Forms::SplitContainer();
			this->treFeatures = new System::Windows::Forms::TreeView();
			this->dgvAttributes = new System::Windows::Forms::DataGridView();
			this->splitContainer1->Panel1.SuspendLayout();
			this->splitContainer1->Panel2.SuspendLayout();
			this->splitContainer1->SuspendLayout();
			(static_cast<System::ComponentModel::ISupportInitialize*>(this->dgvAttributes))->BeginInit();
			this->SuspendLayout();
			// 
			// splitContainer1
			// 
			this->splitContainer1->Dock = System::Windows::Forms::DockStyle::Fill;
			this->splitContainer1->Location = new System::Drawing::Point(0, 0);
			this->splitContainer1->Name = L"splitContainer1";
			// 
			// splitContainer1.Panel1
			// 
			this->splitContainer1->Panel1.Controls->Add(this->treFeatures);
			// 
			// splitContainer1.Panel2
			// 
			this->splitContainer1->Panel2.Controls->Add(this->dgvAttributes);
			this->splitContainer1->Size = new System::Drawing::Size(599, 444);
			this->splitContainer1->SplitterDistance = 245;
			this->splitContainer1->TabIndex = 0;
			// 
			// treFeatures
			// 
			this->treFeatures->Dock = System::Windows::Forms::DockStyle::Fill;
			this->treFeatures->Location = new System::Drawing::Point(0, 0);
			this->treFeatures->Name = L"treFeatures";
			this->treFeatures->Size = new System::Drawing::Size(245, 444);
			this->treFeatures->TabIndex = 0;
			this->treFeatures->AfterSelect += new System::Windows::Forms::TreeViewEventHandler(this->treFeatures_AfterSelect);
			// 
			// dgvAttributes
			// 
			this->dgvAttributes->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvAttributes->Dock = System::Windows::Forms::DockStyle::Fill;
			this->dgvAttributes->Location = new System::Drawing::Point(0, 0);
			this->dgvAttributes->Name = L"dgvAttributes";
			this->dgvAttributes->Size = new System::Drawing::Size(350, 444);
			this->dgvAttributes->TabIndex = 0;
			// 
			// FeatureIdentifier
			// 
			this->AutoScaleDimensions = new System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = new System::Drawing::Size(599, 444);
			this->Controls->Add(this->splitContainer1);
			this->Name = L"FeatureIdentifier";
			this->Text = L"FeatureIdentifier";
			this->TopMost = true;
			this->splitContainer1->Panel1.ResumeLayout(false);
			this->splitContainer1->Panel2.ResumeLayout(false);
			this->splitContainer1->ResumeLayout(false);
			(static_cast<System::ComponentModel::ISupportInitialize*>(this->dgvAttributes))->EndInit();
			this->ResumeLayout(false);

		}

		FeatureIdentifier::FeatureIdentifier()
		{
			InitializeComponent();
			treFeatures->MouseUp += new MouseEventHandler(treFeatures_MouseUp);
			mnuTreeContext = new ContextMenu();
			_mnuSelectMenu = new MenuItem(L"Select Feature");
			_mnuSelectMenu->Click += new EventHandler(selectMenu_Click);
			_mnuAssignIdField = new MenuItem(L"Assign ID Field");
			_mnuAssignIdField->Click += new EventHandler(_mnuAssignIdField_Click);
			//mnuTreeContext.MenuItems.Add(_mnuSelectMenu);

			_featureIDFields = std::unordered_map<std::wstring, std::wstring>();
		}

		void FeatureIdentifier::_mnuAssignIdField_Click(std::any sender, EventArgs *e)
		{
			IFeatureLayer *fl = dynamic_cast<IFeatureLayer*>(treFeatures->SelectedNode->Tag);
			if (fl != nullptr)
			{
				_lstBox = new ListBoxDialog();

				int count = fl->DataSet.DataTable.Columns->Count;
				std::vector<std::any> obj(count);
				for (int i = 0; i < count;i++)
				{
					obj[i] = fl->DataSet.DataTable.Columns[i].ColumnName;
				}
				_lstBox->Clear();
				_lstBox->Add(obj);
				if (_lstBox->ShowDialog(this) != System::Windows::Forms::DialogResult::OK)
				{
					return;
				}
				if (_featureIDFields.find(fl->LegendText) != _featureIDFields.end() == false)
				{
					_featureIDFields.emplace(fl->LegendText, std::any_cast<std::wstring>(_lstBox->SelectedItem));
				}
				else
				{
					_featureIDFields[fl->LegendText] = std::any_cast<std::wstring>(_lstBox->SelectedItem);
				}
				SuspendLayout();

				std::vector<IFeatureLayer*> oldLayers;
				for (TreeNode *node : treFeatures->Nodes)
				{
					oldLayers.push_back(dynamic_cast<IFeatureLayer*>(node->Tag));
				}

				Clear();
				for (auto layer : oldLayers)
				{
					Add(layer, _activeRegion);
				}
				ReSelect();
				ResumeLayout();
			}

		}

		void FeatureIdentifier::selectMenu_Click(std::any sender, EventArgs *e)
		{
			IFeature *feature = dynamic_cast<IFeature*>(treFeatures->SelectedNode->Tag);
			IFeatureLayer *layer = dynamic_cast<IFeatureLayer*>(treFeatures->SelectedNode.Parent->Tag);
			if (feature != nullptr && layer != nullptr)
			{
				layer->Select(feature);
			}
		}

		void FeatureIdentifier::treFeatures_MouseUp(std::any sender, MouseEventArgs *e)
		{

			if (e->Button == MouseButtons::Right)
			{
				TreeNode *clickedNode = treFeatures->GetNodeAt(e->X, e->Y);
				IFeature *f = dynamic_cast<IFeature*>(clickedNode->Tag);
				if (f != nullptr)
				{
					treFeatures->SelectedNode = clickedNode;
					mnuTreeContext->MenuItems->Clear();

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
