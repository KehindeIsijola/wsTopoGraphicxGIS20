//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "ProjectionSelectDialog.h"

using namespace MapWindow::Projections;
namespace MapWindow
{
	namespace Forms
	{

		void ProjectionSelectDialog::InitializeComponent()
		{
			this->panel1 = new System::Windows::Forms::Panel();
			this->btnApply = new System::Windows::Forms::Button();
			this->btnCancel = new System::Windows::Forms::Button();
			this->cmdOk = new System::Windows::Forms::Button();
			this->cmbMajorCategory = new System::Windows::Forms::ComboBox();
			this->cmbMinorCategory = new System::Windows::Forms::ComboBox();
			this->grpType = new System::Windows::Forms::GroupBox();
			this->radGeographic = new System::Windows::Forms::RadioButton();
			this->radProjected = new System::Windows::Forms::RadioButton();
			this->button1 = new System::Windows::Forms::Button();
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
			this->panel1->Location = new System::Drawing::Point(0, 201);
			this->panel1->Name = L"panel1";
			this->panel1->Size = new System::Drawing::Size(258, 42);
			this->panel1->TabIndex = 4;
			// 
			// btnApply
			// 
			this->btnApply->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnApply->Location = new System::Drawing::Point(171, 7);
			this->btnApply->Name = L"btnApply";
			this->btnApply->Size = new System::Drawing::Size(75, 23);
			this->btnApply->TabIndex = 2;
			this->btnApply->Text = L"&Apply";
			this->btnApply->UseVisualStyleBackColor = true;
			this->btnApply->Click += new System::EventHandler(this->btnApply_Click);
			// 
			// btnCancel
			// 
			this->btnCancel->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnCancel->Location = new System::Drawing::Point(90, 7);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = new System::Drawing::Size(75, 23);
			this->btnCancel->TabIndex = 1;
			this->btnCancel->Text = L"Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += new System::EventHandler(this->btnCancel_Click);
			// 
			// cmdOk
			// 
			this->cmdOk->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->cmdOk->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->cmdOk->Location = new System::Drawing::Point(9, 7);
			this->cmdOk->Name = L"cmdOk";
			this->cmdOk->Size = new System::Drawing::Size(75, 23);
			this->cmdOk->TabIndex = 0;
			this->cmdOk->Text = L"OK";
			this->cmdOk->UseVisualStyleBackColor = true;
			this->cmdOk->Click += new System::EventHandler(this->cmdOk_Click);
			// 
			// cmbMajorCategory
			// 
			this->cmbMajorCategory->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->cmbMajorCategory->FormattingEnabled = true;
			this->cmbMajorCategory->Location = new System::Drawing::Point(7, 108);
			this->cmbMajorCategory->Name = L"cmbMajorCategory";
			this->cmbMajorCategory->Size = new System::Drawing::Size(242, 21);
			this->cmbMajorCategory->TabIndex = 1;
			this->cmbMajorCategory->SelectedIndexChanged += new System::EventHandler(this->cmbMajorCategory_SelectedIndexChanged);
			// 
			// cmbMinorCategory
			// 
			this->cmbMinorCategory->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->cmbMinorCategory->FormattingEnabled = true;
			this->cmbMinorCategory->Location = new System::Drawing::Point(7, 135);
			this->cmbMinorCategory->Name = L"cmbMinorCategory";
			this->cmbMinorCategory->Size = new System::Drawing::Size(243, 21);
			this->cmbMinorCategory->TabIndex = 2;
			// 
			// grpType
			// 
			this->grpType->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->grpType->Controls->Add(this->radGeographic);
			this->grpType->Controls->Add(this->radProjected);
			this->grpType->Location = new System::Drawing::Point(12, 15);
			this->grpType->Name = L"grpType";
			this->grpType->Size = new System::Drawing::Size(236, 74);
			this->grpType->TabIndex = 0;
			this->grpType->TabStop = false;
			this->grpType->Text = L"Projection Type";
			// 
			// radGeographic
			// 
			this->radGeographic->AutoSize = true;
			this->radGeographic->Location = new System::Drawing::Point(24, 44);
			this->radGeographic->Name = L"radGeographic";
			this->radGeographic->Size = new System::Drawing::Size(80, 17);
			this->radGeographic->TabIndex = 1;
			this->radGeographic->Text = L"&Geographic";
			this->radGeographic->UseVisualStyleBackColor = true;
			// 
			// radProjected
			// 
			this->radProjected->AutoSize = true;
			this->radProjected->Checked = true;
			this->radProjected->Location = new System::Drawing::Point(24, 21);
			this->radProjected->Name = L"radProjected";
			this->radProjected->Size = new System::Drawing::Size(70, 17);
			this->radProjected->TabIndex = 0;
			this->radProjected->TabStop = true;
			this->radProjected->Text = L"&Projected";
			this->radProjected->UseVisualStyleBackColor = true;
			this->radProjected->CheckedChanged += new System::EventHandler(this->radProjected_CheckedChanged);
			// 
			// button1
			// 
			this->button1->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->button1->Location = new System::Drawing::Point(6, 162);
			this->button1->Name = L"button1";
			this->button1->Size = new System::Drawing::Size(244, 28);
			this->button1->TabIndex = 3;
			this->button1->Text = L"&Custom";
			this->button1->UseVisualStyleBackColor = true;
			// 
			// ProjectionSelectDialog
			// 
			this->AcceptButton = this->cmdOk;

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
