#include "PropertyDialog.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::Text;
using namespace System::Windows::Forms;
using namespace System::Windows::Forms::Design;
using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		PropertyDialog::PropertyDialog()
		{
			InitializeComponent();

		}

		PropertyDialog::PropertyDialog(IWindowsFormsEditorService ^dialogProvider) : PropertyDialog()
		{
			_dialogProvider = dialogProvider;


		}

		void PropertyDialog::InitializeComponent()
		{
			this->propertyGrid1 = gcnew System::Windows::Forms::PropertyGrid();
			this->cmdOK = gcnew System::Windows::Forms::Button();
			this->cmdCancel = gcnew System::Windows::Forms::Button();
			this->cmdApply = gcnew System::Windows::Forms::Button();
			this->SuspendLayout();
			// 
			// propertyGrid1
			// 
			this->propertyGrid1->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom) | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->propertyGrid1->Location = System::Drawing::Point(0, 0);
			this->propertyGrid1->Name = "propertyGrid1";
			this->propertyGrid1->Size = System::Drawing::Size(535, 685);
			this->propertyGrid1->TabIndex = 0;
			// 
			// cmdOK
			// 
			this->cmdOK->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->cmdOK->Location = System::Drawing::Point(477, 710);
			this->cmdOK->Name = "cmdOK";
			this->cmdOK->Size = System::Drawing::Size(45, 23);
			this->cmdOK->TabIndex = 1;
			this->cmdOK->Text = "OK";
			this->cmdOK->UseVisualStyleBackColor = true;
			this->cmdOK->Click += gcnew System::EventHandler(this, &PropertyDialog::cmdOK_click);
			// 
			// cmdCancel
			// 
			this->cmdCancel->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->cmdCancel->Location = System::Drawing::Point(319, 710);
			this->cmdCancel->Name = "cmdCancel";
			this->cmdCancel->Size = System::Drawing::Size(75, 23);
			this->cmdCancel->TabIndex = 2;
			this->cmdCancel->Text = "Cancel";
			this->cmdCancel->UseVisualStyleBackColor = true;
			this->cmdCancel->Click += gcnew System::EventHandler(this, &PropertyDialog::cmdCancel_click);
			// 
			// cmdApply
			// 
			this->cmdApply->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->cmdApply->Location = System::Drawing::Point(400, 710);
			this->cmdApply->Name = "cmdApply";
			this->cmdApply->Size = System::Drawing::Size(62, 23);
			this->cmdApply->TabIndex = 3;
			this->cmdApply->Text = "Apply";
			this->cmdApply->UseVisualStyleBackColor = true;
			this->cmdApply->Click += gcnew System::EventHandler(this, &PropertyDialog::cmdApply_click);
			// 
			// frmPropertyDialog
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(534, 745);
			this->Controls->Add(this->cmdApply);
			this->Controls->Add(this->cmdCancel);
			this->Controls->Add(this->cmdOK);
			this->Controls->Add(this->propertyGrid1);
			this->Name = "frmPropertyDialog";
			this->Text = "Layer Properties";
			this->ResumeLayout(false);

		}

		PropertyGrid ^PropertyDialog::PropertyGrid::get()
		{
			return propertyGrid1;
		}

		void PropertyDialog::PropertyGrid::set(PropertyGrid ^value)
		{
			propertyGrid1 = value;
		}

		void PropertyDialog::OnChangesApplied()
		{


			ChangesApplied(this, gcnew System::EventArgs());
		}

		void PropertyDialog::cmdApply_click(Object ^sender, EventArgs ^e)
		{
			OnChangesApplied();
		}

		void PropertyDialog::cmdOK_click(Object ^sender, EventArgs ^e)
		{
			this->DialogResult = System::Windows::Forms::DialogResult::OK;
			OnChangesApplied();
			this->Close();
		}

		void PropertyDialog::cmdCancel_click(Object ^sender, EventArgs ^e)
		{
			this->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->Close();
		}

		void PropertyDialog::DisposeObject(bool disposing)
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
