#include "ProjectionSelectDialog.h"

using namespace System;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Projections;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		void ProjectionSelectDialog::InitializeComponent()
		{
			this->panel1 = gcnew System::Windows::Forms::Panel();
			this->btnApply = gcnew System::Windows::Forms::Button();
			this->btnCancel = gcnew System::Windows::Forms::Button();
			this->cmdOk = gcnew System::Windows::Forms::Button();
			this->cmbMajorCategory = gcnew System::Windows::Forms::ComboBox();
			this->cmbMinorCategory = gcnew System::Windows::Forms::ComboBox();
			this->grpType = gcnew System::Windows::Forms::GroupBox();
			this->radGeographic = gcnew System::Windows::Forms::RadioButton();
			this->radProjected = gcnew System::Windows::Forms::RadioButton();
			this->button1 = gcnew System::Windows::Forms::Button();
			this->panel1->SuspendLayout();
			this->grpType->SuspendLayout();
			this->SuspendLayout();
			// 
			// panel1
			// 
			this->panel1->Controls->Add(this->btnApply);
			this->panel1->Controls->Add(this->btnCancel);
			this->panel1->Controls->Add(this->cmdOk);
			this->panel1->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->panel1->Location = System::Drawing::Point(0, 201);
			this->panel1->Name = "panel1";
			this->panel1->Size = System::Drawing::Size(258, 42);
			this->panel1->TabIndex = 4;
			// 
			// btnApply
			// 
			this->btnApply->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnApply->Location = System::Drawing::Point(171, 7);
			this->btnApply->Name = "btnApply";
			this->btnApply->Size = System::Drawing::Size(75, 23);
			this->btnApply->TabIndex = 2;
			this->btnApply->Text = "&Apply";
			this->btnApply->UseVisualStyleBackColor = true;
			this->btnApply->Click += gcnew System::EventHandler(this, &ProjectionSelectDialog::btnApply_Click);
			// 
			// btnCancel
			// 
			this->btnCancel->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnCancel->Location = System::Drawing::Point(90, 7);
			this->btnCancel->Name = "btnCancel";
			this->btnCancel->Size = System::Drawing::Size(75, 23);
			this->btnCancel->TabIndex = 1;
			this->btnCancel->Text = "Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += gcnew System::EventHandler(this, &ProjectionSelectDialog::btnCancel_Click);
			// 
			// cmdOk
			// 
			this->cmdOk->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->cmdOk->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->cmdOk->Location = System::Drawing::Point(9, 7);
			this->cmdOk->Name = "cmdOk";
			this->cmdOk->Size = System::Drawing::Size(75, 23);
			this->cmdOk->TabIndex = 0;
			this->cmdOk->Text = "OK";
			this->cmdOk->UseVisualStyleBackColor = true;
			this->cmdOk->Click += gcnew System::EventHandler(this, &ProjectionSelectDialog::cmdOk_Click);
			// 
			// cmbMajorCategory
			// 
			this->cmbMajorCategory->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->cmbMajorCategory->FormattingEnabled = true;
			this->cmbMajorCategory->Location = System::Drawing::Point(7, 108);
			this->cmbMajorCategory->Name = "cmbMajorCategory";
			this->cmbMajorCategory->Size = System::Drawing::Size(242, 21);
			this->cmbMajorCategory->TabIndex = 1;
			this->cmbMajorCategory->SelectedIndexChanged += gcnew System::EventHandler(this, &ProjectionSelectDialog::cmbMajorCategory_SelectedIndexChanged);
			// 
			// cmbMinorCategory
			// 
			this->cmbMinorCategory->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->cmbMinorCategory->FormattingEnabled = true;
			this->cmbMinorCategory->Location = System::Drawing::Point(7, 135);
			this->cmbMinorCategory->Name = "cmbMinorCategory";
			this->cmbMinorCategory->Size = System::Drawing::Size(243, 21);
			this->cmbMinorCategory->TabIndex = 2;
			// 
			// grpType
			// 
			this->grpType->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->grpType->Controls->Add(this->radGeographic);
			this->grpType->Controls->Add(this->radProjected);
			this->grpType->Location = System::Drawing::Point(12, 15);
			this->grpType->Name = "grpType";
			this->grpType->Size = System::Drawing::Size(236, 74);
			this->grpType->TabIndex = 0;
			this->grpType->TabStop = false;
			this->grpType->Text = "Projection Type";
			// 
			// radGeographic
			// 
			this->radGeographic->AutoSize = true;
			this->radGeographic->Location = System::Drawing::Point(24, 44);
			this->radGeographic->Name = "radGeographic";
			this->radGeographic->Size = System::Drawing::Size(80, 17);
			this->radGeographic->TabIndex = 1;
			this->radGeographic->Text = "&Geographic";
			this->radGeographic->UseVisualStyleBackColor = true;
			// 
			// radProjected
			// 
			this->radProjected->AutoSize = true;
			this->radProjected->Checked = true;
			this->radProjected->Location = System::Drawing::Point(24, 21);
			this->radProjected->Name = "radProjected";
			this->radProjected->Size = System::Drawing::Size(70, 17);
			this->radProjected->TabIndex = 0;
			this->radProjected->TabStop = true;
			this->radProjected->Text = "&Projected";
			this->radProjected->UseVisualStyleBackColor = true;
			this->radProjected->CheckedChanged += gcnew System::EventHandler(this, &ProjectionSelectDialog::radProjected_CheckedChanged);
			// 
			// button1
			// 
			this->button1->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->button1->Location = System::Drawing::Point(6, 162);
			this->button1->Name = "button1";
			this->button1->Size = System::Drawing::Size(244, 28);
			this->button1->TabIndex = 3;
			this->button1->Text = "&Custom";
			this->button1->UseVisualStyleBackColor = true;
			// 
			// ProjectionSelectDialog
			// 
			this->AcceptButton = this->cmdOk;
			this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->CancelButton = this->btnCancel;
			this->ClientSize = System::Drawing::Size(258, 243);
			this->Controls->Add(this->button1);
			this->Controls->Add(this->grpType);
			this->Controls->Add(this->cmbMinorCategory);
			this->Controls->Add(this->cmbMajorCategory);
			this->Controls->Add(this->panel1);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->HelpButton = true;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = "ProjectionSelectDialog";
			this->ShowIcon = false;
			this->ShowInTaskbar = false;
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = "Select a Projection";
			this->Load += gcnew System::EventHandler(this, &ProjectionSelectDialog::ProjectionSelectDialog_Load);
			this->panel1->ResumeLayout(false);
			this->grpType->ResumeLayout(false);
			this->grpType->PerformLayout();
			this->ResumeLayout(false);

		}

		ProjectionSelectDialog::ProjectionSelectDialog()
		{
			InitializeComponent();
			LoadMajorCategories();
			LoadMinorCategories();
		}

		ProjectionInfo ^ProjectionSelectDialog::SelectedCoordinateSystem::get()
		{
			return _selectedCoordinateSystem;
		}

		void ProjectionSelectDialog::SelectedCoordinateSystem::set(ProjectionInfo ^value)
		{
			_selectedCoordinateSystem = value;
		}

		void ProjectionSelectDialog::btnApply_Click(Object ^sender, EventArgs ^e)
		{
			OnApplyChanges();
		}

		void ProjectionSelectDialog::btnCancel_Click(Object ^sender, EventArgs ^e)
		{
			Close();
		}

		void ProjectionSelectDialog::cmdOk_Click(Object ^sender, EventArgs ^e)
		{
			OnApplyChanges();
			Close();
		}

		void ProjectionSelectDialog::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void ProjectionSelectDialog::OnApplyChanges()
		{
			ChangesApplied(this, gcnew EventArgs());
		}

		void ProjectionSelectDialog::ProjectionSelectDialog_Load(Object ^sender, EventArgs ^e)
		{
			LoadMajorCategories();

		}

		void ProjectionSelectDialog::radProjected_CheckedChanged(Object ^sender, EventArgs ^e)
		{
			LoadMajorCategories();

		}

		void ProjectionSelectDialog::LoadMajorCategories()
		{
			if (radProjected->Checked)
			{
				cmbMajorCategory->SuspendLayout();
				cmbMajorCategory->Items->Clear();
				array<String^> ^names = KnownCoordinateSystems::Projected::Names;
				for each (String ^name in names)
				{
					cmbMajorCategory->Items->Add(name);
				}
				cmbMajorCategory->SelectedIndex = 0;
				cmbMajorCategory->ResumeLayout();
			}
			else
			{
				cmbMajorCategory->SuspendLayout();
				cmbMajorCategory->Items->Clear();
				array<String^> ^names = KnownCoordinateSystems::Geographic::Names;
				for each (String ^name in names)
				{
					cmbMajorCategory->Items->Add(name);
				}
				cmbMajorCategory->SelectedIndex = 0;
				cmbMajorCategory->ResumeLayout();
			}
		}

		void ProjectionSelectDialog::LoadMinorCategories()
		{
			if (radProjected->Checked)
			{
				CoordinateSystemCategory ^c = KnownCoordinateSystems::Projected::GetCategory(safe_cast<String^>(cmbMajorCategory->SelectedItem));
				if (c == nullptr)
				{
					return;
				}
				cmbMinorCategory->SuspendLayout();
				cmbMinorCategory->Items->Clear();
				array<String^> ^names = c->Names;
				for each (String ^name in names)
				{
					cmbMinorCategory->Items->Add(name);
				}
				cmbMinorCategory->SelectedIndex = 0;
				_selectedCoordinateSystem = c->GetProjection(names[0]);
				cmbMinorCategory->ResumeLayout();
			}
			else
			{
				CoordinateSystemCategory ^c = KnownCoordinateSystems::Geographic::GetCategory(safe_cast<String^>(cmbMajorCategory->SelectedItem));
				cmbMinorCategory->SuspendLayout();
				cmbMinorCategory->Items->Clear();
				array<String^> ^names = c->Names;
				for each (String ^name in names)
				{
					cmbMinorCategory->Items->Add(name);
				}
				cmbMinorCategory->SelectedIndex = 0;
				_selectedCoordinateSystem = c->GetProjection(names[0]);
				cmbMinorCategory->ResumeLayout();
			}
		}

		void ProjectionSelectDialog::cmbMajorCategory_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
			LoadMinorCategories();
		}
	}
}
