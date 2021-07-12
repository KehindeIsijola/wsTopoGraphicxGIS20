//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "ExportFeature.h"

namespace MapWindow
{
	namespace Forms
	{

		void ExportFeature::InitializeComponent()
		{
			this->cmbFeatureSpecification = new System::Windows::Forms::ComboBox();
			this->label1 = new System::Windows::Forms::Label();
			this->label2 = new System::Windows::Forms::Label();
			this->txtOutput = new System::Windows::Forms::TextBox();
			this->btnBrowse = new System::Windows::Forms::Button();
			this->btnCancel = new System::Windows::Forms::Button();
			this->btnOK = new System::Windows::Forms::Button();
			this->SuspendLayout();
			// 
			// cmbFeatureSpecification
			// 
			this->cmbFeatureSpecification->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->cmbFeatureSpecification->FormattingEnabled = true;
			this->cmbFeatureSpecification->Location = new System::Drawing::Point(58, 9);
			this->cmbFeatureSpecification->Name = L"cmbFeatureSpecification";
			this->cmbFeatureSpecification->Size = new System::Drawing::Size(302, 21);
			this->cmbFeatureSpecification->TabIndex = 1;
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Location = new System::Drawing::Point(12, 12);
			this->label1->Name = L"label1";
			this->label1->Size = new System::Drawing::Size(40, 13);
			this->label1->TabIndex = 0;
			this->label1->Text = L"&Export:";
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Location = new System::Drawing::Point(12, 44);
			this->label2->Name = L"label2";
			this->label2->Size = new System::Drawing::Size(162, 13);
			this->label2->TabIndex = 2;
			this->label2->Text = L"&Output shapefile or feature class:";
			// 
			// txtOutput
			// 
			this->txtOutput->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->txtOutput->Location = new System::Drawing::Point(15, 60);
			this->txtOutput->Name = L"txtOutput";
			this->txtOutput->Size = new System::Drawing::Size(307, 20);
			this->txtOutput->TabIndex = 3;
			// 
			// btnBrowse
			// 
			this->btnBrowse->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right)));
			this->btnBrowse->Image = MapWindow::Images::FolderOpen;
			this->btnBrowse->Location = new System::Drawing::Point(328, 58);
			this->btnBrowse->Name = L"btnBrowse";
			this->btnBrowse->Size = new System::Drawing::Size(31, 23);
			this->btnBrowse->TabIndex = 4;
			this->btnBrowse->UseVisualStyleBackColor = true;
			this->btnBrowse->Click += new System::EventHandler(this->btnBrowse_Click);
			// 
			// btnCancel
			// 
			this->btnCancel->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnCancel->Location = new System::Drawing::Point(285, 102);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = new System::Drawing::Size(75, 23);
			this->btnCancel->TabIndex = 6;
			this->btnCancel->Text = L"Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += new System::EventHandler(this->btnCancel_Click);
			// 
			// btnOK
			// 
			this->btnOK->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnOK->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->btnOK->Location = new System::Drawing::Point(204, 102);
			this->btnOK->Name = L"btnOK";
			this->btnOK->Size = new System::Drawing::Size(75, 23);
			this->btnOK->TabIndex = 5;
			this->btnOK->Text = L"OK";
			this->btnOK->UseVisualStyleBackColor = true;
			this->btnOK->Click += new System::EventHandler(this->btnOK_Click);
			// 
			// ExportFeature
			// 
			this->AutoScaleDimensions = new System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = new System::Drawing::Size(372, 137);
			this->Controls->Add(this->btnOK);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->btnBrowse);
			this->Controls->Add(this->txtOutput);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->label1);
			this->Controls->Add(this->cmbFeatureSpecification);
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->MinimumSize = new System::Drawing::Size(193, 171);
			this->Name = L"ExportFeature";
			this->ShowIcon = false;
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Export Feature Data";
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

		void ExportFeature::Dispose(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void ExportFeature::btnBrowse_Click(std::any sender, EventArgs *e)
		{
			SaveFileDialog *ofd = new SaveFileDialog();
			ofd->Filter = MapWindow::Components->DataManager.DefaultDataManager.VectorWriteFilter;
			if (ofd->ShowDialog() != System::Windows::Forms::DialogResult::OK)
			{
				return;
			}
			txtOutput->Text = ofd->FileName;


		}

		void ExportFeature::btnOK_Click(std::any sender, EventArgs *e)
		{
			this->Close();
		}

		void ExportFeature::btnCancel_Click(std::any sender, EventArgs *e)
		{
			this->Close();
		}


//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
