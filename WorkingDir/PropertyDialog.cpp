#include "PropertyDialog.h"

using namespace MapWindow::Drawing;
namespace MapWindow
{
	namespace Forms
	{

		PropertyDialog::PropertyDialog()
		{
			InitializeComponent();

		}

		PropertyDialog::PropertyDialog(IWindowsFormsEditorService *dialogProvider) : PropertyDialog()
		{
			_dialogProvider = dialogProvider;


		}

		void PropertyDialog::InitializeComponent()
		{
			this->propertyGrid1 = new System::Windows::Forms::PropertyGrid();
			this->cmdOK = new System::Windows::Forms::Button();
			this->cmdCancel = new System::Windows::Forms::Button();
			this->cmdApply = new System::Windows::Forms::Button();
			this->SuspendLayout();
			// 
			// propertyGrid1
			// 
			this->propertyGrid1->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom) | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->propertyGrid1->Location = new System::Drawing::Point(0, 0);
			this->propertyGrid1->Name = L"propertyGrid1";
			this->propertyGrid1->Size = new System::Drawing::Size(535, 685);
			this->propertyGrid1->TabIndex = 0;
			// 
			// cmdOK
			// 
			this->cmdOK->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->cmdOK->Location = new System::Drawing::Point(477, 710);
			this->cmdOK->Name = L"cmdOK";
			this->cmdOK->Size = new System::Drawing::Size(45, 23);
			this->cmdOK->TabIndex = 1;
			this->cmdOK->Text = L"OK";
			this->cmdOK->UseVisualStyleBackColor = true;
			this->cmdOK->Click += new System::EventHandler(this->cmdOK_click);
			// 
			// cmdCancel
			// 
			this->cmdCancel->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->cmdCancel->Location = new System::Drawing::Point(319, 710);
			this->cmdCancel->Name = L"cmdCancel";
			this->cmdCancel->Size = new System::Drawing::Size(75, 23);
			this->cmdCancel->TabIndex = 2;
			this->cmdCancel->Text = L"Cancel";
			this->cmdCancel->UseVisualStyleBackColor = true;
			this->cmdCancel->Click += new System::EventHandler(this->cmdCancel_click);
			// 
			// cmdApply
			// 
			this->cmdApply->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->cmdApply->Location = new System::Drawing::Point(400, 710);
			this->cmdApply->Name = L"cmdApply";
			this->cmdApply->Size = new System::Drawing::Size(62, 23);
			this->cmdApply->TabIndex = 3;
			this->cmdApply->Text = L"Apply";
			this->cmdApply->UseVisualStyleBackColor = true;
			this->cmdApply->Click += new System::EventHandler(this->cmdApply_click);
			// 
			// frmPropertyDialog
			// 
			this->AutoScaleDimensions = new System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = new System::Drawing::Size(534, 745);
			this->Controls->Add(this->cmdApply);
			this->Controls->Add(this->cmdCancel);
			this->Controls->Add(this->cmdOK);
			this->Controls->Add(this->propertyGrid1);
			this->Name = L"frmPropertyDialog";
			this->Text = L"Layer Properties";
			this->ResumeLayout(false);

		}

		PropertyGrid *PropertyDialog::getPropertyGrid() const
		{
			return propertyGrid1;
		}

		void PropertyDialog::setPropertyGrid(PropertyGrid *value)
		{
			propertyGrid1 = value;
		}

		void PropertyDialog::OnChangesApplied()
		{


			if (ChangesApplied != nullptr)
			{
				for (auto listener : ChangesApplied->listeners())
				{
					listener(this, new System.EventArgs());
				}
			}
		}

		void PropertyDialog::cmdApply_click(std::any sender, EventArgs *e)
		{
			OnChangesApplied();
		}

		void PropertyDialog::cmdOK_click(std::any sender, EventArgs *e)
		{
			this->DialogResult = System::Windows::Forms::DialogResult::OK;
			OnChangesApplied();
			this->Close();
		}

		void PropertyDialog::cmdCancel_click(std::any sender, EventArgs *e)
		{
			this->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->Close();
		}

		void PropertyDialog::Dispose(bool disposing)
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
