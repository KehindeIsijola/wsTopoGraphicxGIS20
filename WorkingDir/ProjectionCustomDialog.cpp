//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "ProjectionCustomDialog.h"

using namespace MapWindow::Projections;
namespace MapWindow
{
	namespace Forms
	{

		void ProjectionCustomDialog::InitializeComponent()
		{
			this->panel1 = new System::Windows::Forms::Panel();
			this->btnApply = new System::Windows::Forms::Button();
			this->btnCancel = new System::Windows::Forms::Button();
			this->cmdOk = new System::Windows::Forms::Button();
			this->label1 = new System::Windows::Forms::Label();
			this->cmbTransform = new System::Windows::Forms::ComboBox();
			this->comboBox1 = new System::Windows::Forms::ComboBox();
			this->label2 = new System::Windows::Forms::Label();
			this->chkSouth = new System::Windows::Forms::CheckBox();
			this->grpGeographic = new System::Windows::Forms::GroupBox();
			this->dbB = new MapWindow::Components->DoubleBox();
			this->dbA = new MapWindow::Components->DoubleBox();
			this->radWGS84 = new System::Windows::Forms::RadioButton();
			this->radGridShift = new System::Windows::Forms::RadioButton();
			this->rad7 = new System::Windows::Forms::RadioButton();
			this->rad3 = new System::Windows::Forms::RadioButton();
			this->cmbEllipsoid = new System::Windows::Forms::ComboBox();
			this->label5 = new System::Windows::Forms::Label();
			this->cmbDatums = new System::Windows::Forms::ComboBox();
			this->label4 = new System::Windows::Forms::Label();
			this->dbMeridian = new MapWindow::Components->DoubleBox();
			this->label3 = new System::Windows::Forms::Label();
			this->cmbMeridian = new System::Windows::Forms::ComboBox();
			this->dbZone = new MapWindow::Components->DoubleBox();
			this->dbLat2 = new MapWindow::Components->DoubleBox();
			this->dbLat1 = new MapWindow::Components->DoubleBox();
			this->dbScaleFactor = new MapWindow::Components->DoubleBox();
			this->dbLatitudeOfOrigin = new MapWindow::Components->DoubleBox();
			this->dbCentralMeridian = new MapWindow::Components->DoubleBox();
			this->dbFalseNorthing = new MapWindow::Components->DoubleBox();
			this->dbFalseEasting = new MapWindow::Components->DoubleBox();
			this->panel1->SuspendLayout();
			this->grpGeographic->SuspendLayout();
			this->SuspendLayout();
			// 
			// panel1
			// 
			this->panel1->Controls->Add(this->btnApply);
			this->panel1->Controls->Add(this->btnCancel);
			this->panel1->Controls->Add(this->cmdOk);
			this->panel1->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->panel1->Location = new System::Drawing::Point(0, 458);
			this->panel1->Name = L"panel1";
			this->panel1->Size = new System::Drawing::Size(444, 51);
			this->panel1->TabIndex = 14;
			// 
			// btnApply
			// 
			this->btnApply->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnApply->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnApply->Location = new System::Drawing::Point(357, 16);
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
			this->btnCancel->Location = new System::Drawing::Point(276, 16);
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
			this->cmdOk->Location = new System::Drawing::Point(195, 16);
			this->cmdOk->Name = L"cmdOk";
			this->cmdOk->Size = new System::Drawing::Size(75, 23);
			this->cmdOk->TabIndex = 0;
			this->cmdOk->Text = L"OK";
			this->cmdOk->UseVisualStyleBackColor = true;
			this->cmdOk->Click += new System::EventHandler(this->cmdOk_Click);
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Location = new System::Drawing::Point(12, 18);
			this->label1->Name = L"label1";
			this->label1->Size = new System::Drawing::Size(107, 13);
			this->label1->TabIndex = 0;
			this->label1->Text = L"Projection &Transform:";
			// 
			// cmbTransform
			// 
			this->cmbTransform->FormattingEnabled = true;
			this->cmbTransform->Location = new System::Drawing::Point(125, 15);
			this->cmbTransform->Name = L"cmbTransform";
			this->cmbTransform->Size = new System::Drawing::Size(305, 21);
			this->cmbTransform->TabIndex = 1;
			// 
			// comboBox1
			// 
			this->comboBox1->FormattingEnabled = true;
			this->comboBox1->Items->AddRange({L"Meters", L"Feet", L"International Feet"});
			this->comboBox1->Location = new System::Drawing::Point(309, 143);
			this->comboBox1->Name = L"comboBox1";
			this->comboBox1->Size = new System::Drawing::Size(121, 21);
			this->comboBox1->TabIndex = 10;
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Location = new System::Drawing::Point(242, 148);
			this->label2->Name = L"label2";
			this->label2->Size = new System::Drawing::Size(61, 13);
			this->label2->TabIndex = 9;
			this->label2->Text = L"Linear Unit:";
			// 
			// chkSouth
			// 
			this->chkSouth->AutoSize = true;
			this->chkSouth->Location = new System::Drawing::Point(195, 180);

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
