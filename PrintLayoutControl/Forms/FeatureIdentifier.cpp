#include "FeatureIdentifier.h"
#include "ListBoxDialog.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::Text;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Components;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		void FeatureIdentifier::InitializeComponent()
		{
			this->splitContainer1 = gcnew System::Windows::Forms::SplitContainer();
			this->treFeatures = gcnew System::Windows::Forms::TreeView();
			this->dgvAttributes = gcnew System::Windows::Forms::DataGridView();
			this->splitContainer1->Panel1->SuspendLayout();
			this->splitContainer1->Panel2->SuspendLayout();
			this->splitContainer1->SuspendLayout();
			(safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvAttributes))->BeginInit();
			this->SuspendLayout();
			// 
			// splitContainer1
			// 
			this->splitContainer1->Dock = System::Windows::Forms::DockStyle::Fill;
			this->splitContainer1->Location = System::Drawing::Point(0, 0);
			this->splitContainer1->Name = "splitContainer1";
			// 
			// splitContainer1.Panel1
			// 
			this->splitContainer1->Panel1->Controls->Add(this->treFeatures);
			// 
			// splitContainer1.Panel2
			// 
			this->splitContainer1->Panel2->Controls->Add(this->dgvAttributes);
			this->splitContainer1->Size = System::Drawing::Size(599, 444);
			this->splitContainer1->SplitterDistance = 245;
			this->splitContainer1->TabIndex = 0;
			// 
			// treFeatures
			// 
			this->treFeatures->Dock = System::Windows::Forms::DockStyle::Fill;
			this->treFeatures->Location = System::Drawing::Point(0, 0);
			this->treFeatures->Name = "treFeatures";
			this->treFeatures->Size = System::Drawing::Size(245, 444);
			this->treFeatures->TabIndex = 0;
			this->treFeatures->AfterSelect += gcnew System::Windows::Forms::TreeViewEventHandler(this, &FeatureIdentifier::treFeatures_AfterSelect);
			// 
			// dgvAttributes
			// 
			this->dgvAttributes->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dgvAttributes->Dock = System::Windows::Forms::DockStyle::Fill;
			this->dgvAttributes->Location = System::Drawing::Point(0, 0);
			this->dgvAttributes->Name = "dgvAttributes";
			this->dgvAttributes->Size = System::Drawing::Size(350, 444);
			this->dgvAttributes->TabIndex = 0;
			// 
			// FeatureIdentifier
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(599, 444);
			this->Controls->Add(this->splitContainer1);
			this->Name = "FeatureIdentifier";
			this->Text = "FeatureIdentifier";
			this->TopMost = true;
			this->splitContainer1->Panel1->ResumeLayout(false);
			this->splitContainer1->Panel2->ResumeLayout(false);
			this->splitContainer1->ResumeLayout(false);
			(safe_cast<System::ComponentModel::ISupportInitialize^>(this->dgvAttributes))->EndInit();
			this->ResumeLayout(false);

		}

		FeatureIdentifier::FeatureIdentifier()
		{
			InitializeComponent();
			treFeatures->MouseUp += gcnew System::Windows::Forms::MouseEventHandler(this, &FeatureIdentifier::treFeatures_MouseUp);
			mnuTreeContext = gcnew ContextMenu();
			_mnuSelectMenu = gcnew MenuItem("Select Feature");
			_mnuSelectMenu->Click += gcnew System::EventHandler(this, &FeatureIdentifier::selectMenu_Click);
			_mnuAssignIdField = gcnew MenuItem("Assign ID Field");
			_mnuAssignIdField->Click += gcnew System::EventHandler(this, &FeatureIdentifier::_mnuAssignIdField_Click);
			//mnuTreeContext.MenuItems.Add(_mnuSelectMenu);

			_featureIDFields = gcnew Dictionary<String^, String^>();
		}

		void FeatureIdentifier::_mnuAssignIdField_Click(Object ^sender, EventArgs ^e)
		{
			IFeatureLayer ^fl = dynamic_cast<IFeatureLayer^>(treFeatures->SelectedNode->Tag);
			if (fl != nullptr)
			{
				_lstBox = gcnew ListBoxDialog();

				int count = fl->DataSet->DataTable->Columns->Count;
				array<Object^> ^obj = gcnew array<Object^>(count);
				for (int i = 0; i < count;i++)
				{
					obj[i] = fl->DataSet->DataTable->Columns[i].ColumnName;
				}
				_lstBox->Clear();
				_lstBox->Add(obj);
				if (_lstBox->ShowDialog(this) != System::Windows::Forms::DialogResult::OK)
				{
					return;
				}
				if (_featureIDFields->ContainsKey(fl->LegendText) == false)
				{
					_featureIDFields->Add(fl->LegendText, safe_cast<String^>(_lstBox->SelectedItem));
				}
				else
				{
					_featureIDFields[fl->LegendText] = safe_cast<String^>(_lstBox->SelectedItem);
				}
				SuspendLayout();

				List<IFeatureLayer^> ^oldLayers = gcnew List<IFeatureLayer^>();
				for each (TreeNode ^node in treFeatures->Nodes)
				{
					oldLayers->Add(dynamic_cast<IFeatureLayer^>(node->Tag));
				}

				Clear();
				for each (IFeatureLayer ^layer in oldLayers)
				{
					Add(layer, _activeRegion);
				}
				ReSelect();
				ResumeLayout();
			}

		}

		void FeatureIdentifier::selectMenu_Click(Object ^sender, EventArgs ^e)
		{
			IFeature ^feature = dynamic_cast<IFeature^>(treFeatures->SelectedNode->Tag);
			IFeatureLayer ^layer = dynamic_cast<IFeatureLayer^>(treFeatures->SelectedNode->Parent->Tag);
			if (feature != nullptr && layer != nullptr)
			{
				layer->Select(feature);
			}
		}

		void FeatureIdentifier::treFeatures_MouseUp(Object ^sender, MouseEventArgs ^e)
		{

			if (e->Button == MouseButtons::Right)
			{
				TreeNode ^clickedNode = treFeatures->GetNodeAt(e->X, e->Y);
				IFeature ^f = dynamic_cast<IFeature^>(clickedNode->Tag);
				if (f != nullptr)
				{
					treFeatures->SelectedNode = clickedNode;
					mnuTreeContext->MenuItems->Clear();
					mnuTreeContext->MenuItems->Add(_mnuSelectMenu);
					mnuTreeContext->Show(treFeatures, e->Location);
				}
				IFeatureLayer ^fl = dynamic_cast<IFeatureLayer^>(clickedNode->Tag);
				if (fl != nullptr)
				{
					treFeatures->SelectedNode = clickedNode;
					mnuTreeContext->MenuItems->Clear();
					mnuTreeContext->MenuItems->Add(_mnuAssignIdField);
					mnuTreeContext->Show(treFeatures, e->Location);
				}
			}
		}

		void FeatureIdentifier::Clear()
		{
			if (treFeatures->SelectedNode != nullptr)
			{
				TreeNode ^node = treFeatures->SelectedNode;
				if (node->Parent != nullptr)
				{
					_previouslySelectedLayerName = node->Parent->Text;
				}
			}
			treFeatures->SuspendLayout();
			treFeatures->Nodes->Clear();
			treFeatures->ResumeLayout();

		}

		void FeatureIdentifier::Add(IFeatureLayer ^layer, IEnvelope ^bounds)
		{
			_activeRegion = bounds;
			treFeatures->SuspendLayout();

			TreeNode ^nodeLayer = treFeatures->Nodes->Add(layer->LegendText);
			nodeLayer->Tag = layer;
			nodeLayer->Name = layer->LegendText;
			List<IFeature^> ^result = layer->DataSet->Select(bounds);
			for each (IFeature ^feature in result)
			{
				String ^name = feature->FID.ToString();
				if (_featureIDFields->ContainsKey(layer->LegendText))
				{
					name += " - " + feature->DataRow[_featureIDFields[layer->LegendText]];
				}
				TreeNode ^node = nodeLayer->Nodes->Add(name);
				node->Tag = feature;
			}
			treFeatures->ResumeLayout();
		}

		void FeatureIdentifier::ReSelect()
		{
			if (_previouslySelectedLayerName != nullptr)
			{
				TreeNode ^parent = treFeatures->Nodes[_previouslySelectedLayerName];
				if (parent != nullptr)
				{
					parent->Expand();
					TreeNode ^child = parent->FirstNode;
					treFeatures->SelectedNode = child;
				}
				else
				{
					if (treFeatures->Nodes->Count > 0)
					{
						treFeatures->Nodes[0].Expand();
						treFeatures->SelectedNode = treFeatures->Nodes[0].FirstNode;
					}
				}
			}
			else
			{
				if (treFeatures->Nodes->Count > 0)
				{
					treFeatures->Nodes[0].Expand();
					treFeatures->SelectedNode = treFeatures->Nodes[0].FirstNode;
				}

			}

		}

		void FeatureIdentifier::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void FeatureIdentifier::treFeatures_AfterSelect(Object ^sender, TreeViewEventArgs ^e)
		{
			IFeature ^f = dynamic_cast<IFeature^>(e->Node->Tag);
			if (f == nullptr)
			{
				return;
			}
			DataTable ^dt = gcnew DataTable();
			dt->Columns->Add("Field Name");
			dt->Columns->Add("Value");
			if (f->DataRow == nullptr)
			{
				f->ParentFeatureSet.FillAttributes();
			}
			for (int iField = 0; iField < f->DataRow.ItemArray->Length; iField++)
			{
				DataRow ^dr = dt->NewRow();
				dr["Field Name"] = f->ParentFeatureSet.DataTable->Columns[iField].ColumnName;
				dr["Value"] = f->DataRow[iField].ToString();
				dt->Rows->Add(dr);
			}
			dgvAttributes->DataSource = dt;
		}

		void FeatureIdentifier::OnClosing(CancelEventArgs ^e)
		{
			e->Cancel = true;
			this->Hide();
		}
	}
}
