//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "CollectionPropertyGrid.h"

using namespace MapWindow::Components;
using namespace MapWindow::Main;
namespace MapWindow
{
	namespace Forms
	{

		void CollectionPropertyGrid::InitializeComponent()
		{
			this->panel1 = new System::Windows::Forms::Panel();
			this->splitContainer1 = new System::Windows::Forms::SplitContainer();
			this->ccItems = new MapWindow::Components->CollectionControl();
			this->propertyGrid1 = new System::Windows::Forms::PropertyGrid();
			this->dialogButtons1 = new MapWindow::Components->DialogButtons();
			this->panel1->SuspendLayout();
			this->splitContainer1->Panel1.SuspendLayout();
			this->splitContainer1->Panel2.SuspendLayout();
			this->splitContainer1->SuspendLayout();
			this->SuspendLayout();
			// 
			// panel1
			// 
			this->panel1->Controls->Add(this->dialogButtons1);
			this->panel1->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->panel1->Location = new System::Drawing::Point(0, 436);
			this->panel1->Name = L"panel1";
			this->panel1->Size = new System::Drawing::Size(483, 51);
			this->panel1->TabIndex = 0;
			// 
			// splitContainer1
			// 
			this->splitContainer1->Dock = System::Windows::Forms::DockStyle::Fill;
			this->splitContainer1->Location = new System::Drawing::Point(0, 0);
			this->splitContainer1->Name = L"splitContainer1";
			// 
			// splitContainer1.Panel1
			// 
			this->splitContainer1->Panel1.Controls->Add(this->ccItems);
			// 
			// splitContainer1.Panel2
			// 
			this->splitContainer1->Panel2.Controls->Add(this->propertyGrid1);
			this->splitContainer1->Size = new System::Drawing::Size(483, 436);
			this->splitContainer1->SplitterDistance = 161;
			this->splitContainer1->TabIndex = 1;
			// 
			// ccItems
			// 
			this->ccItems->Dock = System::Windows::Forms::DockStyle::Fill;
			this->ccItems->Location = new System::Drawing::Point(0, 0);
			this->ccItems->Name = L"ccItems";
			this->ccItems->SelectedName = nullptr;
			this->ccItems->SelectedObject = nullptr;
			this->ccItems->Size = new System::Drawing::Size(161, 436);
			this->ccItems->TabIndex = 0;
			// 
			// propertyGrid1
			// 
			this->propertyGrid1->Dock = System::Windows::Forms::DockStyle::Fill;
			this->propertyGrid1->Location = new System::Drawing::Point(0, 0);
			this->propertyGrid1->Name = L"propertyGrid1";
			this->propertyGrid1->Size = new System::Drawing::Size(318, 436);
			this->propertyGrid1->TabIndex = 0;
			// 
			// dialogButtons1
			// 
			this->dialogButtons1->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->dialogButtons1->Location = new System::Drawing::Point(0, 6);
			this->dialogButtons1->Name = L"dialogButtons1";
			this->dialogButtons1->Size = new System::Drawing::Size(483, 45);
			this->dialogButtons1->TabIndex = 0;
			// 
			// CollectionPropertyGrid
			// 
			this->AutoScaleDimensions = new System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = new System::Drawing::Size(483, 487);
			this->Controls->Add(this->splitContainer1);
			this->Controls->Add(this->panel1);
			this->Name = L"CollectionPropertyGrid";
			this->ShowIcon = false;
			this->ShowInTaskbar = false;
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"CollectionPropertyGrid";
			this->panel1->ResumeLayout(false);
			this->splitContainer1->Panel1.ResumeLayout(false);
			this->splitContainer1->Panel2.ResumeLayout(false);
			this->splitContainer1->ResumeLayout(false);
			this->ResumeLayout(false);

		}

		CollectionPropertyGrid::CollectionPropertyGrid()
		{
			InitializeComponent();
			Configure();
		}

		CollectionPropertyGrid::CollectionPropertyGrid(INamedList *list)
		{
			InitializeComponent();
			setNamedList(list);
			ccItems->AddClicked += ccItems_AddClicked;
			ccItems->SelectedItemChanged += ccItems_SelectedItemChanged;
			EventArgs tempVar();
			ccItems_SelectedItemChanged(ccItems, &tempVar);
			ccItems->RemoveClicked += ccItems_RemoveClicked;
			Configure();
		}

		void CollectionPropertyGrid::Configure()
		{
			dialogButtons1->OkClicked += btnOk_Click;
			dialogButtons1->CancelClicked += btnCancel_Click;
			dialogButtons1->ApplyClicked += btnApply_Click;
		}

		void CollectionPropertyGrid::ccItems_RemoveClicked(std::any sender, EventArgs *e)
		{
			propertyGrid1->SelectedObject = ccItems->SelectedObject;
		}

		INamedList *CollectionPropertyGrid::getNamedList() const
		{
			if (ccItems != nullptr)
			{
				return ccItems->ItemNames;
			}
			return nullptr;
		}

		void CollectionPropertyGrid::setNamedList(INamedList *value)
		{
			ccItems->ItemNames = value;
		}

		void CollectionPropertyGrid::ccItems_AddClicked(std::any sender, EventArgs *e)
		{
			OnAddClicked();
		}

		void CollectionPropertyGrid::ccItems_SelectedItemChanged(std::any sender, EventArgs *e)
		{
			propertyGrid1->SelectedObject = ccItems->SelectedObject;
		}

		void CollectionPropertyGrid::btnApply_Click(std::any sender, EventArgs *e)
		{
			OnApplyChanges();
		}

		void CollectionPropertyGrid::btnCancel_Click(std::any sender, EventArgs *e)
		{
			Close();
		}

		void CollectionPropertyGrid::btnOk_Click(std::any sender, EventArgs *e)
		{
			OnApplyChanges();
			Close();
		}

		void CollectionPropertyGrid::Dispose(bool disposing)
		{
			if (disposing && (components != nullptr))
			{

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
