#include "DetailedPolygonSymbolDialog.h"

using namespace System;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		void DetailedPolygonSymbolDialog::InitializeComponent()
		{
			this->panel1 = gcnew System::Windows::Forms::Panel();
			this->dialogButtons1 = gcnew TopoGraphicxGIS::Components->DialogButtons();
			this->detailedPolygonSymbolControl1 = gcnew TopoGraphicxGIS::Forms::DetailedPolygonSymbolControl();
			this->panel1->SuspendLayout();
			this->SuspendLayout();
			// 
			// panel1
			// 
			this->panel1->Controls->Add(this->dialogButtons1);
			this->panel1->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->panel1->Location = System::Drawing::Point(0, 398);
			this->panel1->Name = "panel1";
			this->panel1->Size = System::Drawing::Size(583, 28);
			this->panel1->TabIndex = 1;
			// 
			// dialogButtons1
			// 
			this->dialogButtons1->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->dialogButtons1->Location = System::Drawing::Point(0, 3);
			this->dialogButtons1->Name = "dialogButtons1";
			this->dialogButtons1->Size = System::Drawing::Size(583, 25);
			this->dialogButtons1->TabIndex = 0;
			// 
			// detailedPolygonSymbolControl1
			// 
			this->detailedPolygonSymbolControl1->Dock = System::Windows::Forms::DockStyle::Fill;
			this->detailedPolygonSymbolControl1->Location = System::Drawing::Point(0, 0);
			this->detailedPolygonSymbolControl1->Name = "detailedPolygonSymbolControl1";
			this->detailedPolygonSymbolControl1->Size = System::Drawing::Size(583, 398);
			this->detailedPolygonSymbolControl1->TabIndex = 0;
			// 
			// DetailedPolygonSymbolDialog
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(583, 426);
			this->Controls->Add(this->detailedPolygonSymbolControl1);
			this->Controls->Add(this->panel1);
			this->HelpButton = true;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = "DetailedPolygonSymbolDialog";
			this->ShowIcon = false;
			this->ShowInTaskbar = false;
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = "Polygon Symbolizer Properties";
			this->panel1->ResumeLayout(false);
			this->ResumeLayout(false);

		}

		DetailedPolygonSymbolDialog::DetailedPolygonSymbolDialog()
		{
			InitializeComponent();
			Configure();
		}

		DetailedPolygonSymbolDialog::DetailedPolygonSymbolDialog(IPolygonSymbolizer ^original)
		{
			InitializeComponent();
			detailedPolygonSymbolControl1->Initialize(original);
			Configure();
		}

		void DetailedPolygonSymbolDialog::Configure()
		{
			dialogButtons1->OkClicked += btnOk_Click;
			dialogButtons1->CancelClicked += btnCancel_Click;
			dialogButtons1->ApplyClicked += btnApply_Click;
		}

		void DetailedPolygonSymbolDialog::btnApply_Click(Object ^sender, EventArgs ^e)
		{
			OnApplyChanges();
		}

		void DetailedPolygonSymbolDialog::btnCancel_Click(Object ^sender, EventArgs ^e)
		{
			Close();
		}

		void DetailedPolygonSymbolDialog::btnOk_Click(Object ^sender, EventArgs ^e)
		{
			OnApplyChanges();
			Close();
		}

		void DetailedPolygonSymbolDialog::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void DetailedPolygonSymbolDialog::OnApplyChanges()
		{
			detailedPolygonSymbolControl1->ApplyChanges();
			ChangesApplied(this, gcnew EventArgs());
		}
	}
}
