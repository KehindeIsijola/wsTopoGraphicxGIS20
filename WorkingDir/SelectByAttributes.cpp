//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "SelectByAttributes.h"

using namespace MapWindow::Data;
using namespace MapWindow::Drawing;
using namespace MapWindow::Components;
namespace MapWindow
{
	namespace Forms
	{

		void SelectByAttributes::InitializeComponent()
		{
			this->components = new System::ComponentModel::Container();
			this->lblLayer = new System::Windows::Forms::Label();
			this->cmbLayers = new System::Windows::Forms::ComboBox();
			this->lblMethod = new System::Windows::Forms::Label();
			this->cmbMethod = new System::Windows::Forms::ComboBox();
			this->btnOk = new System::Windows::Forms::Button();
			this->btnApply = new System::Windows::Forms::Button();
			this->ttHelp = new System::Windows::Forms::ToolTip(this->components);
			this->btnClose = new System::Windows::Forms::Button();
			this->sqlQueryControl1 = new MapWindow::Components->SQLQueryControl();
			this->SuspendLayout();
			// 
			// lblLayer
			// 
			this->lblLayer->AutoSize = true;
			this->lblLayer->Location = new System::Drawing::Point(12, 15);
			this->lblLayer->Name = L"lblLayer";
			this->lblLayer->Size = new System::Drawing::Size(36, 13);
			this->lblLayer->TabIndex = 0;
			this->lblLayer->Text = L"&Layer:";
			// 
			// cmbLayers
			// 
			this->cmbLayers->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->cmbLayers->FormattingEnabled = true;
			this->cmbLayers->Location = new System::Drawing::Point(80, 12);
			this->cmbLayers->Name = L"cmbLayers";
			this->cmbLayers->Size = new System::Drawing::Size(308, 21);
			this->cmbLayers->TabIndex = 1;
			this->ttHelp->SetToolTip(this->cmbLayers, L"Choose a FeatureLayer to modify the selection of");
			this->cmbLayers->SelectedIndexChanged += new System::EventHandler(this->cmbLayers_SelectedIndexChanged);
			// 
			// lblMethod
			// 
			this->lblMethod->AutoSize = true;
			this->lblMethod->Location = new System::Drawing::Point(12, 42);
			this->lblMethod->Name = L"lblMethod";
			this->lblMethod->Size = new System::Drawing::Size(46, 13);
			this->lblMethod->TabIndex = 2;
			this->lblMethod->Text = L"&Method:";
			// 
			// cmbMethod
			// 
			this->cmbMethod->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->cmbMethod->FormattingEnabled = true;
			this->cmbMethod->Items->AddRange({L"Create a new selection", L"Append to the exsiting selection", L"Remove from the existing selection", L"Select from the existing selection"});
			this->cmbMethod->Location = new System::Drawing::Point(80, 39);
			this->cmbMethod->Name = L"cmbMethod";
			this->cmbMethod->Size = new System::Drawing::Size(308, 21);
			this->cmbMethod->TabIndex = 3;
			this->ttHelp->SetToolTip(this->cmbMethod, L"Choose a method of altering the attributes");
			// 
			// btnOk
			// 
			this->btnOk->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnOk->Location = new System::Drawing::Point(151, 410);
			this->btnOk->Name = L"btnOk";
			this->btnOk->Size = new System::Drawing::Size(75, 23);
			this->btnOk->TabIndex = 5;
			this->btnOk->Text = L"OK";
			this->btnOk->UseVisualStyleBackColor = true;
			this->btnOk->Click += new System::EventHandler(this->btnOk_Click);
			// 
			// btnApply
			// 
			this->btnApply->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnApply->Location = new System::Drawing::Point(313, 410);
			this->btnApply->Name = L"btnApply";
			this->btnApply->Size = new System::Drawing::Size(75, 23);
			this->btnApply->TabIndex = 7;
			this->btnApply->Text = L"&Apply";
			this->btnApply->UseVisualStyleBackColor = true;
			this->btnApply->Click += new System::EventHandler(this->btnApply_Click);
			// 
			// btnClose
			// 
			this->btnClose->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnClose->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnClose->Location = new System::Drawing::Point(232, 410);
			this->btnClose->Name = L"btnClose";
			this->btnClose->Size = new System::Drawing::Size(75, 23);
			this->btnClose->TabIndex = 6;
			this->btnClose->Text = L"Close";
			this->btnClose->UseVisualStyleBackColor = true;
			this->btnClose->Click += new System::EventHandler(this->btnClose_Click);
			// 
			// sqlQueryControl1
			// 
			this->sqlQueryControl1->ExpressionText = L"";
			this->sqlQueryControl1->Location = new System::Drawing::Point(15, 66);
			this->sqlQueryControl1->Name = L"sqlQueryControl1";
			this->sqlQueryControl1->Size = new System::Drawing::Size(368, 338);
			this->sqlQueryControl1->TabIndex = 4;
			this->sqlQueryControl1->Table = nullptr;
			// 
			// SelectByAttributes
			// 
			this->AcceptButton = this->btnOk;
			this->AutoScaleDimensions = new System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->CancelButton = this->btnClose;
			this->ClientSize = new System::Drawing::Size(400, 445);
			this->Controls->Add(this->sqlQueryControl1);
			this->Controls->Add(this->btnClose);
			this->Controls->Add(this->btnApply);
			this->Controls->Add(this->btnOk);
			this->Controls->Add(this->cmbMethod);
			this->Controls->Add(this->lblMethod);
			this->Controls->Add(this->cmbLayers);
			this->Controls->Add(this->lblLayer);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->HelpButton = true;

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
