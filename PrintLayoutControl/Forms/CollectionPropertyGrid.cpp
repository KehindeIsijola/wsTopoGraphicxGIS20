#include "CollectionPropertyGrid.h"

using namespace System;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Components;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		void CollectionPropertyGrid::InitializeComponent()
		{
			this->panel1 = gcnew System::Windows::Forms::Panel();
			this->splitContainer1 = gcnew System::Windows::Forms::SplitContainer();
			this->ccItems = gcnew TopoGraphicxGIS::Components->CollectionControl();
			this->propertyGrid1 = gcnew System::Windows::Forms::PropertyGrid();
			this->dialogButtons1 = gcnew TopoGraphicxGIS::Components->DialogButtons();
			this->panel1->SuspendLayout();
			this->splitContainer1->Panel1->SuspendLayout();
			this->splitContainer1->Panel2->SuspendLayout();
			this->splitContainer1->SuspendLayout();
			this->SuspendLayout();
			// 
			// panel1
			// 
			this->panel1->Controls->Add(this->dialogButtons1);
			this->panel1->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->panel1->Location = System::Drawing::Point(0, 436);
			this->panel1->Name = "panel1";
			this->panel1->Size = System::Drawing::Size(483, 51);
			this->panel1->TabIndex = 0;
			// 
			// splitContainer1
			// 
			this->splitContainer1->Dock = System::Windows::Forms::DockStyle::Fill;
			this->splitContainer1->Location = System::Drawing::Point(0, 0);
			this->splitContainer1->Name = "splitContainer1";
			// 
			// splitContainer1.Panel1
			// 
			this->splitContainer1->Panel1->Controls->Add(this->ccItems);
			// 
			// splitContainer1.Panel2
			// 
			this->splitContainer1->Panel2->Controls->Add(this->propertyGrid1);
			this->splitContainer1->Size = System::Drawing::Size(483, 436);
			this->splitContainer1->SplitterDistance = 161;
			this->splitContainer1->TabIndex = 1;
			// 
			// ccItems
			// 
			this->ccItems->Dock = System::Windows::Forms::DockStyle::Fill;
			this->ccItems->Location = System::Drawing::Point(0, 0);
			this->ccItems->Name = "ccItems";
			this->ccItems->SelectedName = nullptr;
			this->ccItems->SelectedObject = nullptr;
			this->ccItems->Size = System::Drawing::Size(161, 436);
			this->ccItems->TabIndex = 0;
			// 
			// propertyGrid1
			// 
			this->propertyGrid1->Dock = System::Windows::Forms::DockStyle::Fill;
			this->propertyGrid1->Location = System::Drawing::Point(0, 0);
			this->propertyGrid1->Name = "propertyGrid1";
			this->propertyGrid1->Size = System::Drawing::Size(318, 436);
			this->propertyGrid1->TabIndex = 0;
			// 
			// dialogButtons1
			// 
			this->dialogButtons1->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->dialogButtons1->Location = System::Drawing::Point(0, 6);
			this->dialogButtons1->Name = "dialogButtons1";
			this->dialogButtons1->Size = System::Drawing::Size(483, 45);
			this->dialogButtons1->TabIndex = 0;
			// 
			// CollectionPropertyGrid
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(483, 487);
			this->Controls->Add(this->splitContainer1);
			this->Controls->Add(this->panel1);
			this->Name = "CollectionPropertyGrid";
			this->ShowIcon = false;
			this->ShowInTaskbar = false;
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = "CollectionPropertyGrid";
			this->panel1->ResumeLayout(false);
			this->splitContainer1->Panel1->ResumeLayout(false);
			this->splitContainer1->Panel2->ResumeLayout(false);
			this->splitContainer1->ResumeLayout(false);
			this->ResumeLayout(false);

		}

		CollectionPropertyGrid::CollectionPropertyGrid()
		{
			InitializeComponent();
			Configure();
		}

		CollectionPropertyGrid::CollectionPropertyGrid(INamedList ^list)
		{
			InitializeComponent();
			NamedList = list;
			ccItems->AddClicked += ccItems_AddClicked;
			ccItems->SelectedItemChanged += ccItems_SelectedItemChanged;
			ccItems_SelectedItemChanged(ccItems, gcnew EventArgs());
			ccItems->RemoveClicked += ccItems_RemoveClicked;
			Configure();
		}

		void CollectionPropertyGrid::Configure()
		{
			dialogButtons1->OkClicked += btnOk_Click;
			dialogButtons1->CancelClicked += btnCancel_Click;
			dialogButtons1->ApplyClicked += btnApply_Click;
		}

		void CollectionPropertyGrid::ccItems_RemoveClicked(Object ^sender, EventArgs ^e)
		{
			propertyGrid1->SelectedObject = ccItems->SelectedObject;
		}

		INamedList ^CollectionPropertyGrid::NamedList::get()
		{
			if (ccItems != nullptr)
			{
				return ccItems->ItemNames;
			}
			return nullptr;
		}

		void CollectionPropertyGrid::NamedList::set(INamedList ^value)
		{
			ccItems->ItemNames = value;
		}

		void CollectionPropertyGrid::ccItems_AddClicked(Object ^sender, EventArgs ^e)
		{
			OnAddClicked();
		}

		void CollectionPropertyGrid::ccItems_SelectedItemChanged(Object ^sender, EventArgs ^e)
		{
			propertyGrid1->SelectedObject = ccItems->SelectedObject;
		}

		void CollectionPropertyGrid::btnApply_Click(Object ^sender, EventArgs ^e)
		{
			OnApplyChanges();
		}

		void CollectionPropertyGrid::btnCancel_Click(Object ^sender, EventArgs ^e)
		{
			Close();
		}

		void CollectionPropertyGrid::btnOk_Click(Object ^sender, EventArgs ^e)
		{
			OnApplyChanges();
			Close();
		}

		void CollectionPropertyGrid::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void CollectionPropertyGrid::OnAddClicked()
		{
			AddItemClicked(this, gcnew EventArgs());
		}

		void CollectionPropertyGrid::OnApplyChanges()
		{
			ChangesApplied(this, gcnew EventArgs());
		}
	}
}
