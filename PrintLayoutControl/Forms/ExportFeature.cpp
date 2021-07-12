#include "ExportFeature.h"

using namespace System;
using namespace System::Windows::Forms;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		void ExportFeature::InitializeComponent()
		{
			this->cmbFeatureSpecification = gcnew System::Windows::Forms::ComboBox();
			this->label1 = gcnew System::Windows::Forms::Label();
			this->label2 = gcnew System::Windows::Forms::Label();
			this->txtOutput = gcnew System::Windows::Forms::TextBox();
			this->btnBrowse = gcnew System::Windows::Forms::Button();
			this->btnCancel = gcnew System::Windows::Forms::Button();
			this->btnOK = gcnew System::Windows::Forms::Button();
			this->SuspendLayout();
			// 
			// cmbFeatureSpecification
			// 
			this->cmbFeatureSpecification->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->cmbFeatureSpecification->FormattingEnabled = true;
			this->cmbFeatureSpecification->Location = System::Drawing::Point(58, 9);
			this->cmbFeatureSpecification->Name = "cmbFeatureSpecification";
			this->cmbFeatureSpecification->Size = System::Drawing::Size(302, 21);
			this->cmbFeatureSpecification->TabIndex = 1;
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Location = System::Drawing::Point(12, 12);
			this->label1->Name = "label1";
			this->label1->Size = System::Drawing::Size(40, 13);
			this->label1->TabIndex = 0;
			this->label1->Text = "&Export:";
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Location = System::Drawing::Point(12, 44);
			this->label2->Name = "label2";
			this->label2->Size = System::Drawing::Size(162, 13);
			this->label2->TabIndex = 2;
			this->label2->Text = "&Output shapefile or feature class:";
			// 
			// txtOutput
			// 
			this->txtOutput->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->txtOutput->Location = System::Drawing::Point(15, 60);
			this->txtOutput->Name = "txtOutput";
			this->txtOutput->Size = System::Drawing::Size(307, 20);
			this->txtOutput->TabIndex = 3;
			// 
			// btnBrowse
			// 
			this->btnBrowse->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right)));
			this->btnBrowse->Image = TopoGraphicxGIS::Images->FolderOpen;
			this->btnBrowse->Location = System::Drawing::Point(328, 58);
			this->btnBrowse->Name = "btnBrowse";
			this->btnBrowse->Size = System::Drawing::Size(31, 23);
			this->btnBrowse->TabIndex = 4;
			this->btnBrowse->UseVisualStyleBackColor = true;
			this->btnBrowse->Click += gcnew System::EventHandler(this, &ExportFeature::btnBrowse_Click);
			// 
			// btnCancel
			// 
			this->btnCancel->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnCancel->Location = System::Drawing::Point(285, 102);
			this->btnCancel->Name = "btnCancel";
			this->btnCancel->Size = System::Drawing::Size(75, 23);
			this->btnCancel->TabIndex = 6;
			this->btnCancel->Text = "Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += gcnew System::EventHandler(this, &ExportFeature::btnCancel_Click);
			// 
			// btnOK
			// 
			this->btnOK->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnOK->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->btnOK->Location = System::Drawing::Point(204, 102);
			this->btnOK->Name = "btnOK";
			this->btnOK->Size = System::Drawing::Size(75, 23);
			this->btnOK->TabIndex = 5;
			this->btnOK->Text = "OK";
			this->btnOK->UseVisualStyleBackColor = true;
			this->btnOK->Click += gcnew System::EventHandler(this, &ExportFeature::btnOK_Click);
			// 
			// ExportFeature
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(372, 137);
			this->Controls->Add(this->btnOK);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->btnBrowse);
			this->Controls->Add(this->txtOutput);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->label1);
			this->Controls->Add(this->cmbFeatureSpecification);
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->MinimumSize = System::Drawing::Size(193, 171);
			this->Name = "ExportFeature";
			this->ShowIcon = false;
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = "Export Feature Data";
			this->ResumeLayout(false);
			this->PerformLayout();

		}

		ExportFeature::ExportFeature()
		{
			InitializeComponent();
			cmbFeatureSpecification->Items->Add(MessageStrings::FeaturesAll);
			cmbFeatureSpecification->Items->Add(MessageStrings::FeaturesSelected);
			cmbFeatureSpecification->Items->Add(MessageStrings::FeaturesExtent);
			cmbFeatureSpecification->SelectedIndex = 0;
		}

		void ExportFeature::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void ExportFeature::btnBrowse_Click(Object ^sender, EventArgs ^e)
		{
			SaveFileDialog ^ofd = gcnew SaveFileDialog();
			ofd->Filter = TopoGraphicxGIS::Components->DataManager.DefaultDataManager.VectorWriteFilter;
			if (ofd->ShowDialog() != System::Windows::Forms::DialogResult::OK)
			{
				return;
			}
			txtOutput->Text = ofd->FileName;


		}

		void ExportFeature::btnOK_Click(Object ^sender, EventArgs ^e)
		{
			this->Close();
		}

		void ExportFeature::btnCancel_Click(Object ^sender, EventArgs ^e)
		{
			this->Close();
		}

		int ExportFeature::FeaturesIndex::get()
		{
			return cmbFeatureSpecification->SelectedIndex;
		}

		String ^ExportFeature::Filename::get()
		{
			return txtOutput->Text;
		}

		void ExportFeature::Filename::set(String ^value)
		{
			String ^baseFile = System::IO::Path::GetDirectoryName(value) + System::IO::Path::DirectorySeparatorChar + System::IO::Path::GetFileNameWithoutExtension(value);
			int i = 1;
			String ^outFile = value;
			String ^ext = System::IO::Path::GetExtension(value);

			while (System::IO::File::Exists(outFile))
			{
			   outFile = baseFile + i.ToString() + ext;
			   i++;
			}
			txtOutput->Text = outFile;
		}
	}
}
