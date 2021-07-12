#include "ProjectionCustomDialog.h"

using namespace System;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Projections;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		void ProjectionCustomDialog::InitializeComponent()
		{
			this->panel1 = gcnew System::Windows::Forms::Panel();
			this->btnApply = gcnew System::Windows::Forms::Button();
			this->btnCancel = gcnew System::Windows::Forms::Button();
			this->cmdOk = gcnew System::Windows::Forms::Button();
			this->label1 = gcnew System::Windows::Forms::Label();
			this->cmbTransform = gcnew System::Windows::Forms::ComboBox();
			this->comboBox1 = gcnew System::Windows::Forms::ComboBox();
			this->label2 = gcnew System::Windows::Forms::Label();
			this->chkSouth = gcnew System::Windows::Forms::CheckBox();
			this->grpGeographic = gcnew System::Windows::Forms::GroupBox();
			this->dbB = gcnew TopoGraphicxGIS::Components->DoubleBox();
			this->dbA = gcnew TopoGraphicxGIS::Components->DoubleBox();
			this->radWGS84 = gcnew System::Windows::Forms::RadioButton();
			this->radGridShift = gcnew System::Windows::Forms::RadioButton();
			this->rad7 = gcnew System::Windows::Forms::RadioButton();
			this->rad3 = gcnew System::Windows::Forms::RadioButton();
			this->cmbEllipsoid = gcnew System::Windows::Forms::ComboBox();
			this->label5 = gcnew System::Windows::Forms::Label();
			this->cmbDatums = gcnew System::Windows::Forms::ComboBox();
			this->label4 = gcnew System::Windows::Forms::Label();
			this->dbMeridian = gcnew TopoGraphicxGIS::Components->DoubleBox();
			this->label3 = gcnew System::Windows::Forms::Label();
			this->cmbMeridian = gcnew System::Windows::Forms::ComboBox();
			this->dbZone = gcnew TopoGraphicxGIS::Components->DoubleBox();
			this->dbLat2 = gcnew TopoGraphicxGIS::Components->DoubleBox();
			this->dbLat1 = gcnew TopoGraphicxGIS::Components->DoubleBox();
			this->dbScaleFactor = gcnew TopoGraphicxGIS::Components->DoubleBox();
			this->dbLatitudeOfOrigin = gcnew TopoGraphicxGIS::Components->DoubleBox();
			this->dbCentralMeridian = gcnew TopoGraphicxGIS::Components->DoubleBox();
			this->dbFalseNorthing = gcnew TopoGraphicxGIS::Components->DoubleBox();
			this->dbFalseEasting = gcnew TopoGraphicxGIS::Components->DoubleBox();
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
			this->panel1->Location = System::Drawing::Point(0, 458);
			this->panel1->Name = "panel1";
			this->panel1->Size = System::Drawing::Size(444, 51);
			this->panel1->TabIndex = 14;
			// 
			// btnApply
			// 
			this->btnApply->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnApply->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnApply->Location = System::Drawing::Point(357, 16);
			this->btnApply->Name = "btnApply";
			this->btnApply->Size = System::Drawing::Size(75, 23);
			this->btnApply->TabIndex = 2;
			this->btnApply->Text = "&Apply";
			this->btnApply->UseVisualStyleBackColor = true;
			this->btnApply->Click += gcnew System::EventHandler(this, &ProjectionCustomDialog::btnApply_Click);
			// 
			// btnCancel
			// 
			this->btnCancel->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnCancel->Location = System::Drawing::Point(276, 16);
			this->btnCancel->Name = "btnCancel";
			this->btnCancel->Size = System::Drawing::Size(75, 23);
			this->btnCancel->TabIndex = 1;
			this->btnCancel->Text = "Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += gcnew System::EventHandler(this, &ProjectionCustomDialog::btnCancel_Click);
			// 
			// cmdOk
			// 
			this->cmdOk->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->cmdOk->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->cmdOk->Location = System::Drawing::Point(195, 16);
			this->cmdOk->Name = "cmdOk";
			this->cmdOk->Size = System::Drawing::Size(75, 23);
			this->cmdOk->TabIndex = 0;
			this->cmdOk->Text = "OK";
			this->cmdOk->UseVisualStyleBackColor = true;
			this->cmdOk->Click += gcnew System::EventHandler(this, &ProjectionCustomDialog::cmdOk_Click);
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Location = System::Drawing::Point(12, 18);
			this->label1->Name = "label1";
			this->label1->Size = System::Drawing::Size(107, 13);
			this->label1->TabIndex = 0;
			this->label1->Text = "Projection &Transform:";
			// 
			// cmbTransform
			// 
			this->cmbTransform->FormattingEnabled = true;
			this->cmbTransform->Location = System::Drawing::Point(125, 15);
			this->cmbTransform->Name = "cmbTransform";
			this->cmbTransform->Size = System::Drawing::Size(305, 21);
			this->cmbTransform->TabIndex = 1;
			// 
			// comboBox1
			// 
			this->comboBox1->FormattingEnabled = true;
			this->comboBox1->Items->AddRange(gcnew array<System::Object^>(3) {"Meters", "Feet", "International Feet"});
			this->comboBox1->Location = System::Drawing::Point(309, 143);
			this->comboBox1->Name = "comboBox1";
			this->comboBox1->Size = System::Drawing::Size(121, 21);
			this->comboBox1->TabIndex = 10;
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Location = System::Drawing::Point(242, 148);
			this->label2->Name = "label2";
			this->label2->Size = System::Drawing::Size(61, 13);
			this->label2->TabIndex = 9;
			this->label2->Text = "Linear Unit:";
			// 
			// chkSouth
			// 
			this->chkSouth->AutoSize = true;
			this->chkSouth->Location = System::Drawing::Point(195, 180);
			this->chkSouth->Name = "chkSouth";
			this->chkSouth->Size = System::Drawing::Size(54, 17);
			this->chkSouth->TabIndex = 12;
			this->chkSouth->Text = "&South";
			this->chkSouth->UseVisualStyleBackColor = true;
			// 
			// grpGeographic
			// 
			this->grpGeographic->Controls->Add(this->dbB);
			this->grpGeographic->Controls->Add(this->dbA);
			this->grpGeographic->Controls->Add(this->radWGS84);
			this->grpGeographic->Controls->Add(this->radGridShift);
			this->grpGeographic->Controls->Add(this->rad7);
			this->grpGeographic->Controls->Add(this->rad3);
			this->grpGeographic->Controls->Add(this->cmbEllipsoid);
			this->grpGeographic->Controls->Add(this->label5);
			this->grpGeographic->Controls->Add(this->cmbDatums);
			this->grpGeographic->Controls->Add(this->label4);
			this->grpGeographic->Controls->Add(this->dbMeridian);
			this->grpGeographic->Controls->Add(this->label3);
			this->grpGeographic->Controls->Add(this->cmbMeridian);
			this->grpGeographic->Location = System::Drawing::Point(12, 210);
			this->grpGeographic->Name = "grpGeographic";
			this->grpGeographic->Size = System::Drawing::Size(417, 242);
			this->grpGeographic->TabIndex = 13;
			this->grpGeographic->TabStop = false;
			this->grpGeographic->Text = "Geographic Info";
			// 
			// dbB
			// 
			this->dbB->BackColorInvalid = System::Drawing::Color::Salmon;
			this->dbB->BackColorRegular = System::Drawing::Color::Empty;
			this->dbB->Caption = "Semi-Minor Axis:";
			this->dbB->InvalidHelp = "The value entered could not be correctly parsed into a valid double precision flo" +
				"ating point value.";
			this->dbB->IsValid = true;
			this->dbB->Location = System::Drawing::Point(222, 208);
			this->dbB->Name = "dbB";
			this->dbB->RegularHelp = "Enter a double precision floating point value.";
			this->dbB->Size = System::Drawing::Size(189, 27);
			this->dbB->TabIndex = 12;
			this->dbB->Value = 0;
			// 
			// dbA
			// 
			this->dbA->BackColorInvalid = System::Drawing::Color::Salmon;
			this->dbA->BackColorRegular = System::Drawing::Color::Empty;
			this->dbA->Caption = "Semi-Major Axis:";
			this->dbA->InvalidHelp = "The value entered could not be correctly parsed into a valid double precision flo" +
				"ating point value.";
			this->dbA->IsValid = true;
			this->dbA->Location = System::Drawing::Point(22, 208);
			this->dbA->Name = "dbA";
			this->dbA->RegularHelp = "Enter a double precision floating point value.";
			this->dbA->Size = System::Drawing::Size(189, 27);
			this->dbA->TabIndex = 11;
			this->dbA->Value = 0;
			// 
			// radWGS84
			// 
			this->radWGS84->AutoSize = true;
			this->radWGS84->Location = System::Drawing::Point(287, 118);
			this->radWGS84->Name = "radWGS84";
			this->radWGS84->Size = System::Drawing::Size(63, 17);
			this->radWGS84->TabIndex = 8;
			this->radWGS84->TabStop = true;
			this->radWGS84->Text = "&WGS84";
			this->radWGS84->UseVisualStyleBackColor = true;
			// 
			// radGridShift
			// 
			this->radGridShift->AutoSize = true;
			this->radGridShift->Location = System::Drawing::Point(287, 95);
			this->radGridShift->Name = "radGridShift";
			this->radGridShift->Size = System::Drawing::Size(68, 17);
			this->radGridShift->TabIndex = 6;
			this->radGridShift->TabStop = true;
			this->radGridShift->Text = "&Grid Shift";
			this->radGridShift->UseVisualStyleBackColor = true;
			// 
			// rad7
			// 
			this->rad7->AutoSize = true;
			this->rad7->Location = System::Drawing::Point(185, 118);
			this->rad7->Name = "rad7";
			this->rad7->Size = System::Drawing::Size(82, 17);
			this->rad7->TabIndex = 7;
			this->rad7->TabStop = true;
			this->rad7->Text = "&7 Parameter";
			this->rad7->UseVisualStyleBackColor = true;
			// 
			// rad3
			// 
			this->rad3->AutoSize = true;
			this->rad3->Location = System::Drawing::Point(185, 95);
			this->rad3->Name = "rad3";
			this->rad3->Size = System::Drawing::Size(82, 17);
			this->rad3->TabIndex = 5;
			this->rad3->TabStop = true;
			this->rad3->Text = "&3 Parameter";
			this->rad3->UseVisualStyleBackColor = true;
			// 
			// cmbEllipsoid
			// 
			this->cmbEllipsoid->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbEllipsoid->FormattingEnabled = true;
			this->cmbEllipsoid->Location = System::Drawing::Point(22, 181);
			this->cmbEllipsoid->Name = "cmbEllipsoid";
			this->cmbEllipsoid->Size = System::Drawing::Size(189, 21);
			this->cmbEllipsoid->TabIndex = 10;
			this->cmbEllipsoid->SelectedIndexChanged += gcnew System::EventHandler(this, &ProjectionCustomDialog::cmbEllipsoid_SelectedIndexChanged);
			// 
			// label5
			// 
			this->label5->AutoSize = true;
			this->label5->Location = System::Drawing::Point(10, 165);
			this->label5->Name = "label5";
			this->label5->Size = System::Drawing::Size(84, 13);
			this->label5->TabIndex = 9;
			this->label5->Text = "Known &Ellipsoid:";
			// 
			// cmbDatums
			// 
			this->cmbDatums->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbDatums->FormattingEnabled = true;
			this->cmbDatums->Location = System::Drawing::Point(23, 95);
			this->cmbDatums->Name = "cmbDatums";
			this->cmbDatums->Size = System::Drawing::Size(137, 21);
			this->cmbDatums->TabIndex = 4;
			this->cmbDatums->SelectedIndexChanged += gcnew System::EventHandler(this, &ProjectionCustomDialog::cmbDatums_SelectedIndexChanged);
			// 
			// label4
			// 
			this->label4->AutoSize = true;
			this->label4->Location = System::Drawing::Point(10, 79);
			this->label4->Name = "label4";
			this->label4->Size = System::Drawing::Size(82, 13);
			this->label4->TabIndex = 3;
			this->label4->Text = "Known &Datums:";
			// 
			// dbMeridian
			// 
			this->dbMeridian->AutoSize = true;
			this->dbMeridian->BackColorInvalid = System::Drawing::Color::Salmon;
			this->dbMeridian->BackColorRegular = System::Drawing::Color::Empty;
			this->dbMeridian->Caption = "Custom Longitude:";
			this->dbMeridian->InvalidHelp = "The value entered could not be correctly parsed into a valid double precision flo" +
				"ating point value.";
			this->dbMeridian->IsValid = true;
			this->dbMeridian->Location = System::Drawing::Point(185, 34);
			this->dbMeridian->Name = "dbMeridian";
			this->dbMeridian->RegularHelp = "Enter a double precision floating point value.";
			this->dbMeridian->Size = System::Drawing::Size(226, 27);
			this->dbMeridian->TabIndex = 2;
			this->dbMeridian->Value = 0;
			// 
			// label3
			// 
			this->label3->AutoSize = true;
			this->label3->Location = System::Drawing::Point(10, 21);
			this->label3->Name = "label3";
			this->label3->Size = System::Drawing::Size(91, 13);
			this->label3->TabIndex = 0;
			this->label3->Text = "Known &Meridians:";
			// 
			// cmbMeridian
			// 
			this->cmbMeridian->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbMeridian->FormattingEnabled = true;
			this->cmbMeridian->Location = System::Drawing::Point(21, 37);
			this->cmbMeridian->Name = "cmbMeridian";
			this->cmbMeridian->Size = System::Drawing::Size(139, 21);
			this->cmbMeridian->TabIndex = 1;
			this->cmbMeridian->SelectedIndexChanged += gcnew System::EventHandler(this, &ProjectionCustomDialog::cmbMeridian_SelectedIndexChanged);
			// 
			// dbZone
			// 
			this->dbZone->AutoSize = true;
			this->dbZone->BackColorInvalid = System::Drawing::Color::Salmon;
			this->dbZone->BackColorRegular = System::Drawing::Color::Empty;
			this->dbZone->Caption = "Zone:";
			this->dbZone->InvalidHelp = "The value entered could not be correctly parsed into a valid double precision flo" +
				"ating point value.";
			this->dbZone->IsValid = true;
			this->dbZone->Location = System::Drawing::Point(15, 173);
			this->dbZone->Name = "dbZone";
			this->dbZone->RegularHelp = "Enter a double precision floating point value.";
			this->dbZone->Size = System::Drawing::Size(122, 27);
			this->dbZone->TabIndex = 11;
			this->dbZone->Value = 0;
			// 
			// dbLat2
			// 
			this->dbLat2->AutoSize = true;
			this->dbLat2->BackColorInvalid = System::Drawing::Color::Salmon;
			this->dbLat2->BackColorRegular = System::Drawing::Color::Empty;
			this->dbLat2->Caption = "Standard Parallel 2:";
			this->dbLat2->InvalidHelp = "The value entered could not be correctly parsed into a valid double precision flo" +
				"ating point value.";
			this->dbLat2->IsValid = true;
			this->dbLat2->Location = System::Drawing::Point(223, 107);
			this->dbLat2->Name = "dbLat2";
			this->dbLat2->RegularHelp = "Enter a double precision floating point value.";
			this->dbLat2->Size = System::Drawing::Size(207, 27);
			this->dbLat2->TabIndex = 7;
			this->dbLat2->Value = 0;
			// 
			// dbLat1
			// 
			this->dbLat1->AutoSize = true;
			this->dbLat1->BackColorInvalid = System::Drawing::Color::Salmon;
			this->dbLat1->BackColorRegular = System::Drawing::Color::Empty;
			this->dbLat1->Caption = "Standard Parallel 1:";
			this->dbLat1->InvalidHelp = "The value entered could not be correctly parsed into a valid double precision flo" +
				"ating point value.";
			this->dbLat1->IsValid = true;
			this->dbLat1->Location = System::Drawing::Point(12, 107);
			this->dbLat1->Name = "dbLat1";
			this->dbLat1->RegularHelp = "Enter a double precision floating point value.";
			this->dbLat1->Size = System::Drawing::Size(198, 27);
			this->dbLat1->TabIndex = 6;
			this->dbLat1->Value = 0;
			// 
			// dbScaleFactor
			// 
			this->dbScaleFactor->AutoSize = true;
			this->dbScaleFactor->BackColorInvalid = System::Drawing::Color::Salmon;
			this->dbScaleFactor->BackColorRegular = System::Drawing::Color::Empty;
			this->dbScaleFactor->Caption = "Scale Factor:";
			this->dbScaleFactor->InvalidHelp = "The value entered could not be correctly parsed into a valid double precision flo" +
				"ating point value.";
			this->dbScaleFactor->IsValid = true;
			this->dbScaleFactor->Location = System::Drawing::Point(12, 140);
			this->dbScaleFactor->Name = "dbScaleFactor";
			this->dbScaleFactor->RegularHelp = "Enter a double precision floating point value.";
			this->dbScaleFactor->Size = System::Drawing::Size(198, 27);
			this->dbScaleFactor->TabIndex = 8;
			this->dbScaleFactor->Value = 0;
			// 
			// dbLatitudeOfOrigin
			// 
			this->dbLatitudeOfOrigin->AutoSize = true;
			this->dbLatitudeOfOrigin->BackColorInvalid = System::Drawing::Color::Salmon;
			this->dbLatitudeOfOrigin->BackColorRegular = System::Drawing::Color::Empty;
			this->dbLatitudeOfOrigin->Caption = "Latitude of Origin:";
			this->dbLatitudeOfOrigin->InvalidHelp = "The value entered could not be correctly parsed into a valid double precision flo" +
				"ating point value.";
			this->dbLatitudeOfOrigin->IsValid = true;
			this->dbLatitudeOfOrigin->Location = System::Drawing::Point(223, 76);
			this->dbLatitudeOfOrigin->Name = "dbLatitudeOfOrigin";
			this->dbLatitudeOfOrigin->RegularHelp = "Enter a double precision floating point value.";
			this->dbLatitudeOfOrigin->Size = System::Drawing::Size(207, 26);
			this->dbLatitudeOfOrigin->TabIndex = 5;
			this->dbLatitudeOfOrigin->Value = 0;
			// 
			// dbCentralMeridian
			// 
			this->dbCentralMeridian->AutoSize = true;
			this->dbCentralMeridian->BackColorInvalid = System::Drawing::Color::Salmon;
			this->dbCentralMeridian->BackColorRegular = System::Drawing::Color::Empty;
			this->dbCentralMeridian->Caption = "Central Meridian:";
			this->dbCentralMeridian->InvalidHelp = "The value entered could not be correctly parsed into a valid double precision flo" +
				"ating point value.";
			this->dbCentralMeridian->IsValid = true;
			this->dbCentralMeridian->Location = System::Drawing::Point(12, 76);
			this->dbCentralMeridian->Name = "dbCentralMeridian";
			this->dbCentralMeridian->RegularHelp = "Enter a double precision floating point value.";
			this->dbCentralMeridian->Size = System::Drawing::Size(198, 26);
			this->dbCentralMeridian->TabIndex = 4;
			this->dbCentralMeridian->Value = 0;
			// 
			// dbFalseNorthing
			// 
			this->dbFalseNorthing->AutoSize = true;
			this->dbFalseNorthing->BackColorInvalid = System::Drawing::Color::Salmon;
			this->dbFalseNorthing->BackColorRegular = System::Drawing::Color::Empty;
			this->dbFalseNorthing->Caption = "False Northing:";
			this->dbFalseNorthing->InvalidHelp = "The value entered could not be correctly parsed into a valid double precision flo" +
				"ating point value.";
			this->dbFalseNorthing->IsValid = true;
			this->dbFalseNorthing->Location = System::Drawing::Point(216, 45);
			this->dbFalseNorthing->Name = "dbFalseNorthing";
			this->dbFalseNorthing->RegularHelp = "Enter a double precision floating point value.";
			this->dbFalseNorthing->Size = System::Drawing::Size(214, 26);
			this->dbFalseNorthing->TabIndex = 3;
			this->dbFalseNorthing->Value = 0;
			// 
			// dbFalseEasting
			// 
			this->dbFalseEasting->AutoSize = true;
			this->dbFalseEasting->BackColorInvalid = System::Drawing::Color::Salmon;
			this->dbFalseEasting->BackColorRegular = System::Drawing::Color::Empty;
			this->dbFalseEasting->Caption = "False Easting:";
			this->dbFalseEasting->InvalidHelp = "The value entered could not be correctly parsed into a valid double precision flo" +
				"ating point value.";
			this->dbFalseEasting->IsValid = true;
			this->dbFalseEasting->Location = System::Drawing::Point(12, 45);
			this->dbFalseEasting->Name = "dbFalseEasting";
			this->dbFalseEasting->RegularHelp = "Enter a double precision floating point value.";
			this->dbFalseEasting->Size = System::Drawing::Size(198, 29);
			this->dbFalseEasting->TabIndex = 2;
			this->dbFalseEasting->Value = 0;
			// 
			// ProjectionCustomDialog
			// 
			this->AcceptButton = this->cmdOk;
			this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->CancelButton = this->btnCancel;
			this->ClientSize = System::Drawing::Size(444, 509);
			this->Controls->Add(this->grpGeographic);
			this->Controls->Add(this->chkSouth);
			this->Controls->Add(this->dbZone);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->comboBox1);
			this->Controls->Add(this->dbLat2);
			this->Controls->Add(this->dbLat1);
			this->Controls->Add(this->dbScaleFactor);
			this->Controls->Add(this->dbLatitudeOfOrigin);
			this->Controls->Add(this->dbCentralMeridian);
			this->Controls->Add(this->dbFalseNorthing);
			this->Controls->Add(this->dbFalseEasting);
			this->Controls->Add(this->cmbTransform);
			this->Controls->Add(this->label1);
			this->Controls->Add(this->panel1);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->HelpButton = true;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = "ProjectionCustomDialog";
			this->ShowIcon = false;
			this->ShowInTaskbar = false;
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = "Custom Projection";
			this->Load += gcnew System::EventHandler(this, &ProjectionCustomDialog::ProjectionCustomDialog_Load);
			this->panel1->ResumeLayout(false);
			this->grpGeographic->ResumeLayout(false);
			this->grpGeographic->PerformLayout();
			this->ResumeLayout(false);
			this->PerformLayout();

		}

		ProjectionCustomDialog::ProjectionCustomDialog()
		{
			InitializeComponent();
		}

		ProjectionInfo ^ProjectionCustomDialog::SelectedProjectionInfo::get()
		{
			return _selectedProjectionInfo;
		}

		void ProjectionCustomDialog::SelectedProjectionInfo::set(ProjectionInfo ^value)
		{
			_selectedProjectionInfo = value;
		}

		void ProjectionCustomDialog::btnApply_Click(Object ^sender, EventArgs ^e)
		{
			OnApplyChanges();
		}

		void ProjectionCustomDialog::btnCancel_Click(Object ^sender, EventArgs ^e)
		{
			Close();
		}

		void ProjectionCustomDialog::cmdOk_Click(Object ^sender, EventArgs ^e)
		{
			OnApplyChanges();
			Close();
		}

		void ProjectionCustomDialog::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void ProjectionCustomDialog::OnApplyChanges()
		{
			ChangesApplied(this, gcnew EventArgs());
		}

		void ProjectionCustomDialog::ProjectionCustomDialog_Load(Object ^sender, EventArgs ^e)
		{
			for each (ITransform ^transform in TransformManager::DefaultTransformManager::Transforms)
			{
				cmbTransform->Items->Add(transform->Name);
			}
			cmbTransform->SelectedIndex = 0;

			array<String^> ^meridians = Enum::GetNames(Proj4Meridians::typeid);
			for each (String ^meridian in meridians)
			{
				cmbMeridian->Items->Add(meridian);
			}
			cmbMeridian->SelectedIndex = 0;

			array<String^> ^datums = Enum::GetNames(Proj4Datums::typeid);
			for each (String ^datum in datums)
			{
				cmbDatums->Items->Add(datum);
			}
			cmbDatums->SelectedIndex = 0;

			array<String^> ^ellipsoids = Enum::GetNames(Proj4Ellipsoids::typeid);
			for each (String ^ellipsoid in ellipsoids)
			{
				cmbEllipsoid->Items->Add(ellipsoid);
			}
			cmbEllipsoid->SelectedIndex = 0;

		}

		void ProjectionCustomDialog::cmbDatums_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
			Datum ^d = gcnew Datum(safe_cast<String^>(cmbDatums->SelectedItem));
			_selectedProjectionInfo->GeographicInfo->Datum = d;
			switch (d->DatumType)
			{
				case DatumTypes::GridShift:
					radGridShift->Checked = true;
					break;
				case DatumTypes::Param3:
					rad3->Checked = true;
					break;
				case DatumTypes::Param7:
					rad7->Checked = true;
					break;
				case DatumTypes::WGS84:
					radWGS84->Checked = true;
					break;
			}
			cmbEllipsoid->SelectedItem = d->Spheroid->Name;
		}

		void ProjectionCustomDialog::cmbEllipsoid_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
			Proj4Ellipsoids ^ell = safe_cast<Proj4Ellipsoids^>(Enum::Parse(Proj4Ellipsoids::typeid, safe_cast<String^>(cmbEllipsoid->SelectedItem)));
			Spheroid ^sph = gcnew Spheroid(ell);
			_selectedProjectionInfo->GeographicInfo.Datum->Spheroid = sph;
			dbA->Value = sph->EquatorialRadius;
			dbB->Value = sph->PolarRadius;
		}

		void ProjectionCustomDialog::cmbMeridian_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
			Proj4Meridians ^mer = safe_cast<Proj4Meridians^>(Enum::Parse(Proj4Meridians::typeid, safe_cast<String^>(cmbMeridian->SelectedItem)));
			Meridian ^m = gcnew Meridian(mer);
			_selectedProjectionInfo->GeographicInfo->Meridian = m;
			dbMeridian->Value = m->Longitude;
		}
	}
}
