#include "LineSymbolDialog.h"
#include "../AddCustomSymbolDialog.h"
#include "DetailedLineSymbolDialog.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		LineSymbolDialog::LineSymbolDialog()
		{
			InitializeComponent();

			_original = gcnew LineSymbolizer();
			_symbolizer = gcnew LineSymbolizer();
			_symbolizer2 = gcnew LineSymbolizer();
			Configure();
		}

		LineSymbolDialog::LineSymbolDialog(ILineSymbolizer ^symbolizer)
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
			predefinedLineSymbolControl1->SymbolSelected += gcnew EventHandler(this, &LineSymbolDialog::predefinedSymbolControl_SymbolSelected);
			predefinedLineSymbolControl1->DoubleClick += gcnew EventHandler(this, &LineSymbolDialog::predefinedLineSymbolControl1_DoubleClick);
			symbolPreview1->DoubleClick += gcnew EventHandler(this, &LineSymbolDialog::SymbolPreview_DoubleClick);
		}

		void LineSymbolDialog::InitializeComponent()
		{
			this->lblSymbologyType = gcnew System::Windows::Forms::Label();
			this->lblPredefinedSymbol = gcnew System::Windows::Forms::Label();
			this->lblSymbolPreview = gcnew System::Windows::Forms::Label();
			this->btnSymbolDetails = gcnew System::Windows::Forms::Button();
			this->cmbCategories = gcnew System::Windows::Forms::ComboBox();
			this->predefinedLineSymbolControl1 = gcnew TopoGraphicxGIS::Components->PredefinedLineSymbolControl();
			this->symbolPreview1 = gcnew TopoGraphicxGIS::Components->SymbolPreview();
			this->dialogButtons1 = gcnew TopoGraphicxGIS::Components->DialogButtons();
			this->SuspendLayout();
			// 
			// lblSymbologyType
			// 
			this->lblSymbologyType->AutoSize = true;
			this->lblSymbologyType->Location = System::Drawing::Point(12, 21);
			this->lblSymbologyType->Name = "lblSymbologyType";
			this->lblSymbologyType->Size = System::Drawing::Size(113, 13);
			this->lblSymbologyType->TabIndex = 1;
			this->lblSymbologyType->Text = "&Map Symbol Category:";
			// 
			// lblPredefinedSymbol
			// 
			this->lblPredefinedSymbol->AutoSize = true;
			this->lblPredefinedSymbol->Location = System::Drawing::Point(12, 54);
			this->lblPredefinedSymbol->Name = "lblPredefinedSymbol";
			this->lblPredefinedSymbol->Size = System::Drawing::Size(134, 13);
			this->lblPredefinedSymbol->TabIndex = 3;
			this->lblPredefinedSymbol->Text = "&Choose predefined symbol:";
			// 
			// lblSymbolPreview
			// 
			this->lblSymbolPreview->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right)));
			this->lblSymbolPreview->AutoSize = true;
			this->lblSymbolPreview->Location = System::Drawing::Point(302, 18);
			this->lblSymbolPreview->Name = "lblSymbolPreview";
			this->lblSymbolPreview->Size = System::Drawing::Size(48, 13);
			this->lblSymbolPreview->TabIndex = 0;
			this->lblSymbolPreview->Text = "Preview:";
			// 
			// btnSymbolDetails
			// 
			this->btnSymbolDetails->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnSymbolDetails->Location = System::Drawing::Point(305, 283);
			this->btnSymbolDetails->Name = "btnSymbolDetails";
			this->btnSymbolDetails->Size = System::Drawing::Size(154, 40);
			this->btnSymbolDetails->TabIndex = 6;
			this->btnSymbolDetails->Text = "&Symbol Details..";
			this->btnSymbolDetails->UseVisualStyleBackColor = true;
			this->btnSymbolDetails->Click += gcnew System::EventHandler(this, &LineSymbolDialog::btnSymbolDetails_Click);
			// 
			// cmbCategories
			// 
			this->cmbCategories->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->cmbCategories->FormattingEnabled = true;
			this->cmbCategories->Location = System::Drawing::Point(140, 18);
			this->cmbCategories->Name = "cmbCategories";
			this->cmbCategories->Size = System::Drawing::Size(147, 21);
			this->cmbCategories->TabIndex = 2;
			this->cmbCategories->SelectedIndexChanged += gcnew System::EventHandler(this, &LineSymbolDialog::cmbCategories_SelectedIndexChanged);
			// 
			// predefinedLineSymbolControl1
			// 
			this->predefinedLineSymbolControl1->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom) | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->predefinedLineSymbolControl1->BackColor = System::Drawing::Color::White;
			this->predefinedLineSymbolControl1->CategoryFilter = "";
			this->predefinedLineSymbolControl1->CellMargin = 8;
			this->predefinedLineSymbolControl1->CellSize = System::Drawing::Size(62, 62);
			this->predefinedLineSymbolControl1->ControlRectangle = System::Drawing::Rectangle(0, 0, 272, 253);
			this->predefinedLineSymbolControl1->DefaultCategoryFilter = "All";
			this->predefinedLineSymbolControl1->DynamicColumns = true;
			this->predefinedLineSymbolControl1->IsInitialized = false;
			this->predefinedLineSymbolControl1->IsSelected = true;
			this->predefinedLineSymbolControl1->Location = System::Drawing::Point(15, 73);
			this->predefinedLineSymbolControl1->Name = "predefinedLineSymbolControl1";
			this->predefinedLineSymbolControl1->SelectedIndex = -1;
			this->predefinedLineSymbolControl1->SelectionBackColor = System::Drawing::Color::LightGray;
			this->predefinedLineSymbolControl1->SelectionForeColor = System::Drawing::Color::White;
			this->predefinedLineSymbolControl1->ShowSymbolNames = true;
			this->predefinedLineSymbolControl1->Size = System::Drawing::Size(272, 253);
			this->predefinedLineSymbolControl1->TabIndex = 5;
			this->predefinedLineSymbolControl1->Text = "predefinedLineSymbolControl1";
			this->predefinedLineSymbolControl1->TextFont = gcnew System::Drawing::Font("Arial", 8.0F);
			this->predefinedLineSymbolControl1->VerticalScrollEnabled = true;
			// 
			// symbolPreview1
			// 
			this->symbolPreview1->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right)));
			this->symbolPreview1->BackColor = System::Drawing::Color::White;
			this->symbolPreview1->Location = System::Drawing::Point(305, 34);
			this->symbolPreview1->Name = "symbolPreview1";
			this->symbolPreview1->Size = System::Drawing::Size(154, 80);
			this->symbolPreview1->TabIndex = 4;
			// 
			// dialogButtons1
			// 
			this->dialogButtons1->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->dialogButtons1->Location = System::Drawing::Point(0, 332);
			this->dialogButtons1->Name = "dialogButtons1";
			this->dialogButtons1->Size = System::Drawing::Size(471, 25);
			this->dialogButtons1->TabIndex = 7;
			// 
			// LineSymbolDialog
			// 
			this->ClientSize = System::Drawing::Size(471, 357);
			this->Controls->Add(this->dialogButtons1);
			this->Controls->Add(this->predefinedLineSymbolControl1);
			this->Controls->Add(this->cmbCategories);
			this->Controls->Add(this->symbolPreview1);
			this->Controls->Add(this->btnSymbolDetails);
			this->Controls->Add(this->lblSymbolPreview);
			this->Controls->Add(this->lblPredefinedSymbol);
			this->Controls->Add(this->lblSymbologyType);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->HelpButton = true;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->MinimumSize = System::Drawing::Size(400, 250);
			this->Name = "LineSymbolDialog";
			this->Text = "Select Line Symbol";
			this->ResumeLayout(false);
			this->PerformLayout();

		}

		void LineSymbolDialog::predefinedSymbolControl_SymbolSelected(Object ^sender, EventArgs ^e)
		{
			CustomLineSymbolizer ^customSymbol = predefinedLineSymbolControl1->SelectedSymbolizer;

			if (customSymbol != nullptr)
			{
				_symbolizer = customSymbol->Symbolizer;
				UpdatePreview();
			}
		}

		void LineSymbolDialog::SymbolPreview_DoubleClick(Object ^sender, EventArgs ^e)
		{
			if (_symbolizer != nullptr && _original != nullptr)
			{
			   ShowDetailsDialog();
			}
		}

		void LineSymbolDialog::predefinedLineSymbolControl1_DoubleClick(Object ^sender, EventArgs ^e)
		{
			OnApplyChanges();
			DialogResult = System::Windows::Forms::DialogResult::OK;
			Close();
		}

		void LineSymbolDialog::btnSymbolDetails_Click(Object ^sender, EventArgs ^e)
		{

			if (_symbolizer != nullptr && _original != nullptr)
			{
				ShowDetailsDialog();
			}
		}

		void LineSymbolDialog::btnApply_Click(Object ^sender, EventArgs ^e)
		{
			OnApplyChanges();
		}

		void LineSymbolDialog::btnOK_Click(Object ^sender, EventArgs ^e)
		{
			OnApplyChanges();
			Close();
		}

		void LineSymbolDialog::btnCancel_Click(Object ^sender, EventArgs ^e)
		{
			Close();
		}

		void LineSymbolDialog::cmbCategories_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
			predefinedLineSymbolControl1->CategoryFilter = cmbCategories->SelectedItem->ToString();
		}

		void LineSymbolDialog::detailsDialog_AddToCustomSymbols(Object ^sender, LineSymbolizerEventArgs ^e)
		{
			// Here a dialog is displayed. The user can enter the custom symbol name and category
			// in the dialog.
			AddCustomSymbolDialog ^dlg = gcnew AddCustomSymbolDialog(_categories, e->Symbolizer);
			dlg->ShowDialog();

			CustomLineSymbolizer ^newSym = dynamic_cast<CustomLineSymbolizer^>(dlg->CustomSymbolizer);
			if (newSym != nullptr)
			{
				//check if user added a new category
				if (!_categories->Contains(newSym->Category))
				{
					_categories->Add(newSym->Category);
				}
				UpdateCategories();

				predefinedLineSymbolControl1->SymbolizerList->Insert(0, newSym);
				predefinedLineSymbolControl1->Invalidate();
			}

			//TODO: save the custom symbolizer to xml / serialized file.
			//predefinedLineSymbolControl1.SaveToXml("test.xml");
		}

		void LineSymbolDialog::detailsDialog_ChangesApplied(Object ^sender, EventArgs ^e)
		{
			//unselect any symbolizers in the control
			predefinedLineSymbolControl1->IsSelected = false;

			UpdatePreview(_symbolizer2);
		}

		void LineSymbolDialog::UpdatePreview()
		{
			symbolPreview1->UpdatePreview(_symbolizer);
		}

		void LineSymbolDialog::UpdatePreview(IFeatureSymbolizer ^symbolizer)
		{
			symbolPreview1->UpdatePreview(symbolizer);
		}

		void LineSymbolDialog::ShowDetailsDialog()
		{

			DetailedLineSymbolDialog ^detailsDialog = gcnew DetailedLineSymbolDialog(_original);
			detailsDialog->ChangesApplied += gcnew System::EventHandler(this, &LineSymbolDialog::detailsDialog_ChangesApplied);
			detailsDialog->ShowDialog();
		}

		void LineSymbolDialog::LoadDefaultSymbols()
		{
			CustomLineSymbolProvider ^prov = gcnew CustomLineSymbolProvider();

			_categories = prov->GetAvailableCategories();
			UpdateCategories();
		}

		void LineSymbolDialog::UpdateCategories()
		{
			cmbCategories->SuspendLayout();
			cmbCategories->Items->Clear();
			cmbCategories->Items->Add("All");
			for each (String ^cat in _categories)
			{
				cmbCategories->Items->Add(cat);
			}
			cmbCategories->SelectedIndex = 0;
			cmbCategories->ResumeLayout();
		}

		void LineSymbolDialog::OnApplyChanges()
		{
			UpdatePreview();
			_original->CopyProperties(_symbolizer);
			ChangesApplied(this, gcnew EventArgs());
		}

		void LineSymbolDialog::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}
	}
}
