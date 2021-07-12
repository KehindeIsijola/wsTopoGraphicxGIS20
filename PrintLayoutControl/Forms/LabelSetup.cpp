#include "LabelSetup.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Components;
using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		void LabelSetup::InitializeComponent()
		{
			this->components = gcnew System::ComponentModel::Container();
			System::ComponentModel::ComponentResourceManager ^resources = gcnew System::ComponentModel::ComponentResourceManager(LabelSetup::typeid);
			this->cmdOK = gcnew System::Windows::Forms::Button();
			this->cmdCancel = gcnew System::Windows::Forms::Button();
			this->cmdApply = gcnew System::Windows::Forms::Button();
			this->lblHelp = gcnew System::Windows::Forms::Label();
			this->panel1 = gcnew System::Windows::Forms::Panel();
			this->ttLabelSetup = gcnew System::Windows::Forms::ToolTip(this->components);
			this->cmbPriorityField = gcnew System::Windows::Forms::ComboBox();
			this->chkPreventCollision = gcnew System::Windows::Forms::CheckBox();
			this->chkPrioritizeLow = gcnew System::Windows::Forms::CheckBox();
			this->splitContainer1 = gcnew System::Windows::Forms::SplitContainer();
			this->lbCategories = gcnew System::Windows::Forms::ListBox();
			this->panel3 = gcnew System::Windows::Forms::Panel();
			this->btnCategoryDown = gcnew System::Windows::Forms::Button();
			this->btnCategoryUp = gcnew System::Windows::Forms::Button();
			this->btnSubtract = gcnew System::Windows::Forms::Button();
			this->btnAdd = gcnew System::Windows::Forms::Button();
			this->panel2 = gcnew System::Windows::Forms::Panel();
			this->lblSymbolGroups = gcnew System::Windows::Forms::Label();
			this->tabs = gcnew System::Windows::Forms::TabControl();
			this->tabExpression = gcnew System::Windows::Forms::TabPage();
			this->sqlExpression = gcnew TopoGraphicxGIS::Components->SQLQueryControl();
			this->tabBasic = gcnew System::Windows::Forms::TabPage();
			this->lblPriorityField = gcnew System::Windows::Forms::Label();
			this->gpbBorderColor = gcnew System::Windows::Forms::GroupBox();
			this->chkBorder = gcnew System::Windows::Forms::CheckBox();
			this->sldBorderOpacity = gcnew TopoGraphicxGIS::Components->RampSlider();
			this->cbBorderColor = gcnew TopoGraphicxGIS::Components->ColorButton();
			this->gpbFont = gcnew System::Windows::Forms::GroupBox();
			this->lblFontColor = gcnew System::Windows::Forms::Label();
			this->sldFontOpacity = gcnew TopoGraphicxGIS::Components->RampSlider();
			this->cbFontColor = gcnew TopoGraphicxGIS::Components->ColorButton();
			this->cmbStyle = gcnew System::Windows::Forms::ComboBox();
			this->lblFamily = gcnew System::Windows::Forms::Label();
			this->label2 = gcnew System::Windows::Forms::Label();
			this->cmbSize = gcnew System::Windows::Forms::ComboBox();
			this->label1 = gcnew System::Windows::Forms::Label();
			this->ffcFamilyName = gcnew TopoGraphicxGIS::Components->FontFamilyControl();
			this->lblPreview = gcnew System::Windows::Forms::Label();
			this->gpbBackgroundColor = gcnew System::Windows::Forms::GroupBox();
			this->sldBackgroundOpacity = gcnew TopoGraphicxGIS::Components->RampSlider();
			this->cbBackgroundColor = gcnew TopoGraphicxGIS::Components->ColorButton();
			this->chkBackgroundColor = gcnew System::Windows::Forms::CheckBox();
			this->tabAdvanced = gcnew System::Windows::Forms::TabPage();
			this->labelAlignmentControl1 = gcnew TopoGraphicxGIS::Components->LabelAlignmentControl();
			this->grpOffset = gcnew System::Windows::Forms::GroupBox();
			this->nudYOffset = gcnew System::Windows::Forms::NumericUpDown();
			this->label11 = gcnew System::Windows::Forms::Label();
			this->label12 = gcnew System::Windows::Forms::Label();
			this->nudXOffset = gcnew System::Windows::Forms::NumericUpDown();
			this->label10 = gcnew System::Windows::Forms::Label();
			this->chkHalo = gcnew System::Windows::Forms::CheckBox();
			this->chkShadow = gcnew System::Windows::Forms::CheckBox();
			this->label5 = gcnew System::Windows::Forms::Label();
			this->label4 = gcnew System::Windows::Forms::Label();
			this->label3 = gcnew System::Windows::Forms::Label();
			this->cmbAlignment = gcnew System::Windows::Forms::ComboBox();
			this->cmbLabelingMethod = gcnew System::Windows::Forms::ComboBox();
			this->cmbLabelParts = gcnew System::Windows::Forms::ComboBox();
			this->groupBox1 = gcnew System::Windows::Forms::GroupBox();
			this->clrHalo = gcnew TopoGraphicxGIS::Components->ColorBox();
			this->gpbUseLabelShadow = gcnew System::Windows::Forms::GroupBox();
			this->UpDownShadowOffsetY = gcnew System::Windows::Forms::NumericUpDown();
			this->label9 = gcnew System::Windows::Forms::Label();
			this->label8 = gcnew System::Windows::Forms::Label();
			this->label7 = gcnew System::Windows::Forms::Label();
			this->UpDownShadowOffsetX = gcnew System::Windows::Forms::NumericUpDown();
			this->sliderOpacityShadow = gcnew TopoGraphicxGIS::Components->RampSlider();
			this->label6 = gcnew System::Windows::Forms::Label();
			this->colorButtonShadow = gcnew TopoGraphicxGIS::Components->ColorButton();
			this->tabMembers = gcnew System::Windows::Forms::TabPage();
			this->sqlMembers = gcnew TopoGraphicxGIS::Components->SQLQueryControl();
			this->panel1->SuspendLayout();
			this->splitContainer1->Panel1->SuspendLayout();
			this->splitContainer1->Panel2->SuspendLayout();
			this->splitContainer1->SuspendLayout();
			this->panel3->SuspendLayout();
			this->panel2->SuspendLayout();
			this->tabs->SuspendLayout();
			this->tabExpression->SuspendLayout();
			this->tabBasic->SuspendLayout();
			this->gpbBorderColor->SuspendLayout();
			this->gpbFont->SuspendLayout();
			this->gpbBackgroundColor->SuspendLayout();
			this->tabAdvanced->SuspendLayout();
			this->grpOffset->SuspendLayout();
			(safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudYOffset))->BeginInit();
			(safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudXOffset))->BeginInit();
			this->groupBox1->SuspendLayout();
			this->gpbUseLabelShadow->SuspendLayout();
			(safe_cast<System::ComponentModel::ISupportInitialize^>(this->UpDownShadowOffsetY))->BeginInit();
			(safe_cast<System::ComponentModel::ISupportInitialize^>(this->UpDownShadowOffsetX))->BeginInit();
			this->tabMembers->SuspendLayout();
			this->SuspendLayout();
			// 
			// cmdOK
			// 
			this->cmdOK->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->cmdOK->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->cmdOK->Location = System::Drawing::Point(271, 51);
			this->cmdOK->Name = "cmdOK";
			this->cmdOK->Size = System::Drawing::Size(75, 23);
			this->cmdOK->TabIndex = 1;
			this->cmdOK->Text = "OK";
			this->cmdOK->UseVisualStyleBackColor = true;
			this->cmdOK->Click += gcnew System::EventHandler(this, &LabelSetup::cmdOK_Click);
			// 
			// cmdCancel
			// 
			this->cmdCancel->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->cmdCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->cmdCancel->Location = System::Drawing::Point(352, 51);
			this->cmdCancel->Name = "cmdCancel";
			this->cmdCancel->Size = System::Drawing::Size(75, 23);
			this->cmdCancel->TabIndex = 2;
			this->cmdCancel->Text = "Cancel";
			this->cmdCancel->UseVisualStyleBackColor = true;
			this->cmdCancel->Click += gcnew System::EventHandler(this, &LabelSetup::cmdCancel_Click);
			// 
			// cmdApply
			// 
			this->cmdApply->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->cmdApply->Location = System::Drawing::Point(433, 51);
			this->cmdApply->Name = "cmdApply";
			this->cmdApply->Size = System::Drawing::Size(75, 23);
			this->cmdApply->TabIndex = 3;
			this->cmdApply->Text = "Apply";
			this->cmdApply->UseVisualStyleBackColor = true;
			this->cmdApply->Click += gcnew System::EventHandler(this, &LabelSetup::cmdApply_Click);
			// 
			// lblHelp
			// 
			this->lblHelp->Location = System::Drawing::Point(0, 3);
			this->lblHelp->Name = "lblHelp";
			this->lblHelp->Size = System::Drawing::Size(265, 80);
			this->lblHelp->TabIndex = 0;
			this->lblHelp->Text = resources->GetString("lblHelp.Text");
			this->lblHelp->TextAlign = System::Drawing::ContentAlignment::MiddleLeft;
			// 
			// panel1
			// 
			this->panel1->Controls->Add(this->cmdCancel);
			this->panel1->Controls->Add(this->cmdOK);
			this->panel1->Controls->Add(this->cmdApply);
			this->panel1->Controls->Add(this->lblHelp);
			this->panel1->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->panel1->Location = System::Drawing::Point(0, 380);
			this->panel1->Name = "panel1";
			this->panel1->Size = System::Drawing::Size(520, 92);
			this->panel1->TabIndex = 1;
			// 
			// cmbPriorityField
			// 
			this->cmbPriorityField->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbPriorityField->FormattingEnabled = true;
			this->cmbPriorityField->Location = System::Drawing::Point(81, 246);
			this->cmbPriorityField->Name = "cmbPriorityField";
			this->cmbPriorityField->Size = System::Drawing::Size(141, 21);
			this->cmbPriorityField->TabIndex = 4;
			this->ttLabelSetup->SetToolTip(this->cmbPriorityField, "By default, the FID is used to prioritize labels.  This allows values from a fiel" + "d to be used instead.");
			this->cmbPriorityField->SelectedIndexChanged += gcnew System::EventHandler(this, &LabelSetup::cmbPriorityField_SelectedIndexChanged);
			// 
			// chkPreventCollision
			// 
			this->chkPreventCollision->AutoSize = true;
			this->chkPreventCollision->Checked = true;
			this->chkPreventCollision->CheckState = System::Windows::Forms::CheckState::Checked;
			this->chkPreventCollision->Location = System::Drawing::Point(15, 282);
			this->chkPreventCollision->Name = "chkPreventCollision";
			this->chkPreventCollision->Size = System::Drawing::Size(109, 17);
			this->chkPreventCollision->TabIndex = 6;
			this->chkPreventCollision->Text = "Prevent Collisions";
			this->ttLabelSetup->SetToolTip(this->chkPreventCollision, "If this is not checked, high priority labels will be drawn over low priority labe" + "ls.  If it is checked only the higher priority label of two overlapping labels w" + "ill be placed.");
			this->chkPreventCollision->UseVisualStyleBackColor = true;
			this->chkPreventCollision->CheckedChanged += gcnew System::EventHandler(this, &LabelSetup::chkPreventCollision_CheckedChanged);
			// 
			// chkPrioritizeLow
			// 
			this->chkPrioritizeLow->AutoSize = true;
			this->chkPrioritizeLow->Location = System::Drawing::Point(235, 250);
			this->chkPrioritizeLow->Name = "chkPrioritizeLow";
			this->chkPrioritizeLow->Size = System::Drawing::Size(123, 17);
			this->chkPrioritizeLow->TabIndex = 7;
			this->chkPrioritizeLow->Text = "Prioritize Low Values";
			this->ttLabelSetup->SetToolTip(this->chkPrioritizeLow, "If this is checked, low values will be placed first with collision prevention, or" + " on top otherwise.");
			this->chkPrioritizeLow->UseVisualStyleBackColor = true;
			this->chkPrioritizeLow->CheckedChanged += gcnew System::EventHandler(this, &LabelSetup::chkPrioritizeLow_CheckedChanged);
			// 
			// splitContainer1
			// 
			this->splitContainer1->Dock = System::Windows::Forms::DockStyle::Fill;
			this->splitContainer1->Location = System::Drawing::Point(0, 0);
			this->splitContainer1->Name = "splitContainer1";
			// 
			// splitContainer1.Panel1
			// 
			this->splitContainer1->Panel1->Controls->Add(this->lbCategories);
			this->splitContainer1->Panel1->Controls->Add(this->panel3);
			this->splitContainer1->Panel1->Controls->Add(this->panel2);
			// 
			// splitContainer1.Panel2
			// 
			this->splitContainer1->Panel2->Controls->Add(this->tabs);
			this->splitContainer1->Size = System::Drawing::Size(520, 380);
			this->splitContainer1->SplitterDistance = 142;
			this->splitContainer1->TabIndex = 0;
			// 
			// lbCategories
			// 
			this->lbCategories->Dock = System::Windows::Forms::DockStyle::Fill;
			this->lbCategories->FormattingEnabled = true;
			this->lbCategories->Location = System::Drawing::Point(0, 31);
			this->lbCategories->Name = "lbCategories";
			this->lbCategories->Size = System::Drawing::Size(142, 316);
			this->lbCategories->TabIndex = 1;
			this->lbCategories->SelectedIndexChanged += gcnew System::EventHandler(this, &LabelSetup::lbCategories_SelectedIndexChanged);
			// 
			// panel3
			// 
			this->panel3->Controls->Add(this->btnCategoryDown);
			this->panel3->Controls->Add(this->btnCategoryUp);
			this->panel3->Controls->Add(this->btnSubtract);
			this->panel3->Controls->Add(this->btnAdd);
			this->panel3->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->panel3->Location = System::Drawing::Point(0, 349);
			this->panel3->Name = "panel3";
			this->panel3->Size = System::Drawing::Size(142, 31);
			this->panel3->TabIndex = 2;
			// 
			// btnCategoryDown
			// 
			this->btnCategoryDown->Image = TopoGraphicxGIS::Images->down;
			this->btnCategoryDown->Location = System::Drawing::Point(103, 4);
			this->btnCategoryDown->Name = "btnCategoryDown";
			this->btnCategoryDown->Size = System::Drawing::Size(30, 23);
			this->btnCategoryDown->TabIndex = 3;
			this->btnCategoryDown->UseVisualStyleBackColor = true;
			this->btnCategoryDown->Click += gcnew System::EventHandler(this, &LabelSetup::btnCategoryDown_Click);
			// 
			// btnCategoryUp
			// 
			this->btnCategoryUp->Image = TopoGraphicxGIS::Images->up;
			this->btnCategoryUp->Location = System::Drawing::Point(68, 3);
			this->btnCategoryUp->Name = "btnCategoryUp";
			this->btnCategoryUp->Size = System::Drawing::Size(29, 24);
			this->btnCategoryUp->TabIndex = 2;
			this->btnCategoryUp->UseVisualStyleBackColor = true;
			this->btnCategoryUp->Click += gcnew System::EventHandler(this, &LabelSetup::btnCategoryUp_Click);
			// 
			// btnSubtract
			// 
			this->btnSubtract->Image = TopoGraphicxGIS::Images->mnuLayerClear;
			this->btnSubtract->Location = System::Drawing::Point(35, 4);
			this->btnSubtract->Name = "btnSubtract";
			this->btnSubtract->Size = System::Drawing::Size(27, 23);
			this->btnSubtract->TabIndex = 1;
			this->btnSubtract->UseVisualStyleBackColor = true;
			this->btnSubtract->Click += gcnew System::EventHandler(this, &LabelSetup::btnSubtract_Click);
			// 
			// btnAdd
			// 
			this->btnAdd->Image = TopoGraphicxGIS::Images->mnuLayerAdd;
			this->btnAdd->Location = System::Drawing::Point(3, 3);
			this->btnAdd->Name = "btnAdd";
			this->btnAdd->Size = System::Drawing::Size(26, 23);
			this->btnAdd->TabIndex = 0;
			this->btnAdd->UseVisualStyleBackColor = true;
			this->btnAdd->Click += gcnew System::EventHandler(this, &LabelSetup::btnAdd_Click);
			// 
			// panel2
			// 
			this->panel2->Controls->Add(this->lblSymbolGroups);
			this->panel2->Dock = System::Windows::Forms::DockStyle::Top;
			this->panel2->Location = System::Drawing::Point(0, 0);
			this->panel2->Name = "panel2";
			this->panel2->Size = System::Drawing::Size(142, 31);
			this->panel2->TabIndex = 0;
			// 
			// lblSymbolGroups
			// 
			this->lblSymbolGroups->AutoSize = true;
			this->lblSymbolGroups->Font = gcnew System::Drawing::Font("Tahoma", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->lblSymbolGroups->Location = System::Drawing::Point(3, 9);
			this->lblSymbolGroups->Name = "lblSymbolGroups";
			this->lblSymbolGroups->Size = System::Drawing::Size(63, 13);
			this->lblSymbolGroups->TabIndex = 0;
			this->lblSymbolGroups->Text = "&Categories:";
			// 
			// tabs
			// 
			this->tabs->Controls->Add(this->tabExpression);
			this->tabs->Controls->Add(this->tabBasic);
			this->tabs->Controls->Add(this->tabAdvanced);
			this->tabs->Controls->Add(this->tabMembers);
			this->tabs->Dock = System::Windows::Forms::DockStyle::Fill;
			this->tabs->Location = System::Drawing::Point(0, 0);
			this->tabs->Name = "tabs";
			this->tabs->SelectedIndex = 0;
			this->tabs->Size = System::Drawing::Size(374, 380);
			this->tabs->TabIndex = 0;
			// 
			// tabExpression
			// 
			this->tabExpression->Controls->Add(this->sqlExpression);
			this->tabExpression->Location = System::Drawing::Point(4, 22);
			this->tabExpression->Name = "tabExpression";
			this->tabExpression->Padding = System::Windows::Forms::Padding(3);
			this->tabExpression->Size = System::Drawing::Size(366, 354);
			this->tabExpression->TabIndex = 0;
			this->tabExpression->Text = "Expression";
			this->tabExpression->UseVisualStyleBackColor = true;
			// 
			// sqlExpression
			// 
			this->sqlExpression->Dock = System::Windows::Forms::DockStyle::Fill;
			this->sqlExpression->ExpressionText = "";
			this->sqlExpression->Location = System::Drawing::Point(3, 3);
			this->sqlExpression->Margin = System::Windows::Forms::Padding(4);
			this->sqlExpression->Name = "sqlExpression";
			this->sqlExpression->Size = System::Drawing::Size(360, 348);
			this->sqlExpression->TabIndex = 0;
			this->sqlExpression->Table = nullptr;
			this->sqlExpression->ExpressionTextChanged += gcnew System::EventHandler(this, &LabelSetup::sqlExpression_ExpressionTextChanged);
			// 
			// tabBasic
			// 
			this->tabBasic->Controls->Add(this->chkPrioritizeLow);
			this->tabBasic->Controls->Add(this->chkPreventCollision);
			this->tabBasic->Controls->Add(this->lblPriorityField);
			this->tabBasic->Controls->Add(this->cmbPriorityField);
			this->tabBasic->Controls->Add(this->gpbBorderColor);
			this->tabBasic->Controls->Add(this->gpbFont);
			this->tabBasic->Controls->Add(this->lblPreview);
			this->tabBasic->Controls->Add(this->gpbBackgroundColor);
			this->tabBasic->Location = System::Drawing::Point(4, 22);
			this->tabBasic->Name = "tabBasic";
			this->tabBasic->Padding = System::Windows::Forms::Padding(3);
			this->tabBasic->Size = System::Drawing::Size(366, 354);
			this->tabBasic->TabIndex = 1;
			this->tabBasic->Text = "Basic Properties";
			this->tabBasic->UseVisualStyleBackColor = true;
			// 
			// lblPriorityField
			// 
			this->lblPriorityField->AutoSize = true;
			this->lblPriorityField->Location = System::Drawing::Point(12, 249);
			this->lblPriorityField->Name = "lblPriorityField";
			this->lblPriorityField->Size = System::Drawing::Size(63, 13);
			this->lblPriorityField->TabIndex = 5;
			this->lblPriorityField->Text = "Priority Field";
			// 
			// gpbBorderColor
			// 
			this->gpbBorderColor->Controls->Add(this->chkBorder);
			this->gpbBorderColor->Controls->Add(this->sldBorderOpacity);
			this->gpbBorderColor->Controls->Add(this->cbBorderColor);
			this->gpbBorderColor->Location = System::Drawing::Point(197, 169);
			this->gpbBorderColor->Name = "gpbBorderColor";
			this->gpbBorderColor->Size = System::Drawing::Size(161, 71);
			this->gpbBorderColor->TabIndex = 3;
			this->gpbBorderColor->TabStop = false;
			this->gpbBorderColor->Text = "                                                 ";
			// 
			// chkBorder
			// 
			this->chkBorder->AutoSize = true;
			this->chkBorder->Checked = true;
			this->chkBorder->CheckState = System::Windows::Forms::CheckState::Checked;
			this->chkBorder->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
			this->chkBorder->Location = System::Drawing::Point(20, 0);
			this->chkBorder->Name = "chkBorder";
			this->chkBorder->Size = System::Drawing::Size(60, 17);
			this->chkBorder->TabIndex = 0;
			this->chkBorder->Text = "B&order:";
			this->chkBorder->UseVisualStyleBackColor = true;
			this->chkBorder->CheckedChanged += gcnew System::EventHandler(this, &LabelSetup::chkBorder_CheckedChanged);
			// 
			// sldBorderOpacity
			// 
			this->sldBorderOpacity->ColorButton = this->cbBorderColor;
			this->sldBorderOpacity->FlipRamp = false;
			this->sldBorderOpacity->FlipText = false;
			this->sldBorderOpacity->InvertRamp = false;
			this->sldBorderOpacity->Location = System::Drawing::Point(48, 19);
			this->sldBorderOpacity->Maximum = 1;
			this->sldBorderOpacity->MaximumColor = System::Drawing::Color::Green;
			this->sldBorderOpacity->Minimum = 0;
			this->sldBorderOpacity->MinimumColor = System::Drawing::Color::FromArgb((safe_cast<int>((safe_cast<System::Byte>(0)))), (safe_cast<int>((safe_cast<System::Byte>(0)))), (safe_cast<int>((safe_cast<System::Byte>(128)))), (safe_cast<int>((safe_cast<System::Byte>(0)))));
			this->sldBorderOpacity->Name = "sldBorderOpacity";
			this->sldBorderOpacity->NumberFormat = nullptr;
			this->sldBorderOpacity->Orientation = System::Windows::Forms::Orientation::Horizontal;
			this->sldBorderOpacity->RampRadius = 10.0F;
			this->sldBorderOpacity->RampText = "Opacity";
			this->sldBorderOpacity->RampTextAlignment = System::Drawing::ContentAlignment::MiddleCenter;
			this->sldBorderOpacity->RampTextBehindRamp = true;
			this->sldBorderOpacity->RampTextColor = System::Drawing::Color::Black;
			this->sldBorderOpacity->RampTextFont = gcnew System::Drawing::Font("Microsoft Sans Serif", 9.75F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->sldBorderOpacity->ShowMaximum = true;
			this->sldBorderOpacity->ShowMinimum = true;
			this->sldBorderOpacity->ShowTicks = false;
			this->sldBorderOpacity->ShowValue = false;
			this->sldBorderOpacity->Size = System::Drawing::Size(88, 42);
			this->sldBorderOpacity->SliderColor = System::Drawing::Color::Blue;
			this->sldBorderOpacity->SliderRadius = 4.0F;
			this->sldBorderOpacity->TabIndex = 4;
			this->sldBorderOpacity->Text = "rampSlider1";
			this->sldBorderOpacity->TickColor = System::Drawing::Color::DarkGray;
			this->sldBorderOpacity->TickSpacing = 5.0F;
			this->sldBorderOpacity->Value = 1;
			// 
			// cbBorderColor
			// 
			this->cbBorderColor->BevelRadius = 2;
			this->cbBorderColor->Color = System::Drawing::Color::Blue;
			this->cbBorderColor->LaunchDialogOnClick = true;
			this->cbBorderColor->Location = System::Drawing::Point(6, 23);
			this->cbBorderColor->Name = "cbBorderColor";
			this->cbBorderColor->RoundingRadius = 4;
			this->cbBorderColor->Size = System::Drawing::Size(36, 26);
			this->cbBorderColor->TabIndex = 2;
			this->cbBorderColor->Text = "colorButton1";
			this->cbBorderColor->ColorChanged += gcnew System::EventHandler(this, &LabelSetup::cbBorderColor_ColorChanged);
			// 
			// gpbFont
			// 
			this->gpbFont->Controls->Add(this->lblFontColor);
			this->gpbFont->Controls->Add(this->sldFontOpacity);
			this->gpbFont->Controls->Add(this->cbFontColor);
			this->gpbFont->Controls->Add(this->cmbStyle);
			this->gpbFont->Controls->Add(this->lblFamily);
			this->gpbFont->Controls->Add(this->label2);
			this->gpbFont->Controls->Add(this->cmbSize);
			this->gpbFont->Controls->Add(this->label1);
			this->gpbFont->Controls->Add(this->ffcFamilyName);
			this->gpbFont->Location = System::Drawing::Point(6, 51);
			this->gpbFont->Name = "gpbFont";
			this->gpbFont->Size = System::Drawing::Size(360, 110);
			this->gpbFont->TabIndex = 1;
			this->gpbFont->TabStop = false;
			this->gpbFont->Text = "Font:";
			// 
			// lblFontColor
			// 
			this->lblFontColor->AutoSize = true;
			this->lblFontColor->Location = System::Drawing::Point(194, 42);
			this->lblFontColor->Name = "lblFontColor";
			this->lblFontColor->Size = System::Drawing::Size(58, 13);
			this->lblFontColor->TabIndex = 6;
			this->lblFontColor->Text = "Font Color:";
			// 
			// sldFontOpacity
			// 
			this->sldFontOpacity->ColorButton = this->cbFontColor;
			this->sldFontOpacity->FlipRamp = false;
			this->sldFontOpacity->FlipText = false;
			this->sldFontOpacity->InvertRamp = false;
			this->sldFontOpacity->Location = System::Drawing::Point(264, 46);
			this->sldFontOpacity->Maximum = 1;
			this->sldFontOpacity->MaximumColor = System::Drawing::Color::Green;
			this->sldFontOpacity->Minimum = 0;
			this->sldFontOpacity->MinimumColor = System::Drawing::Color::FromArgb((safe_cast<int>((safe_cast<System::Byte>(0)))), (safe_cast<int>((safe_cast<System::Byte>(0)))), (safe_cast<int>((safe_cast<System::Byte>(128)))), (safe_cast<int>((safe_cast<System::Byte>(0)))));
			this->sldFontOpacity->Name = "sldFontOpacity";
			this->sldFontOpacity->NumberFormat = nullptr;
			this->sldFontOpacity->Orientation = System::Windows::Forms::Orientation::Horizontal;
			this->sldFontOpacity->RampRadius = 10.0F;
			this->sldFontOpacity->RampText = "Opacity";
			this->sldFontOpacity->RampTextAlignment = System::Drawing::ContentAlignment::MiddleCenter;
			this->sldFontOpacity->RampTextBehindRamp = true;
			this->sldFontOpacity->RampTextColor = System::Drawing::Color::Black;
			this->sldFontOpacity->RampTextFont = gcnew System::Drawing::Font("Microsoft Sans Serif", 9.75F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->sldFontOpacity->ShowMaximum = true;
			this->sldFontOpacity->ShowMinimum = true;
			this->sldFontOpacity->ShowTicks = false;
			this->sldFontOpacity->ShowValue = false;
			this->sldFontOpacity->Size = System::Drawing::Size(88, 48);
			this->sldFontOpacity->SliderColor = System::Drawing::Color::Blue;
			this->sldFontOpacity->SliderRadius = 4.0F;
			this->sldFontOpacity->TabIndex = 3;
			this->sldFontOpacity->Text = "rampSlider1";
			this->sldFontOpacity->TickColor = System::Drawing::Color::DarkGray;
			this->sldFontOpacity->TickSpacing = 5.0F;
			this->sldFontOpacity->Value = 1;
			// 
			// cbFontColor
			// 
			this->cbFontColor->BevelRadius = 2;
			this->cbFontColor->Color = System::Drawing::Color::Blue;
			this->cbFontColor->LaunchDialogOnClick = true;
			this->cbFontColor->Location = System::Drawing::Point(211, 63);
			this->cbFontColor->Name = "cbFontColor";
			this->cbFontColor->RoundingRadius = 4;
			this->cbFontColor->Size = System::Drawing::Size(36, 26);
			this->cbFontColor->TabIndex = 3;
			this->cbFontColor->Text = "colorButton1";
			this->cbFontColor->ColorChanged += gcnew System::EventHandler(this, &LabelSetup::cbFontColor_ColorChanged);
			// 
			// cmbStyle
			// 
			this->cmbStyle->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbStyle->FormattingEnabled = true;
			this->cmbStyle->Location = System::Drawing::Point(69, 73);
			this->cmbStyle->Name = "cmbStyle";
			this->cmbStyle->Size = System::Drawing::Size(115, 21);
			this->cmbStyle->TabIndex = 5;
			this->cmbStyle->SelectedIndexChanged += gcnew System::EventHandler(this, &LabelSetup::cmbStyle_SelectedIndexChanged);
			// 
			// lblFamily
			// 
			this->lblFamily->AutoSize = true;
			this->lblFamily->Location = System::Drawing::Point(9, 16);
			this->lblFamily->Name = "lblFamily";
			this->lblFamily->Size = System::Drawing::Size(39, 13);
			this->lblFamily->TabIndex = 0;
			this->lblFamily->Text = "Family:";
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Location = System::Drawing::Point(6, 76);
			this->label2->Name = "label2";
			this->label2->Size = System::Drawing::Size(33, 13);
			this->label2->TabIndex = 4;
			this->label2->Text = "Style:";
			// 
			// cmbSize
			// 
			this->cmbSize->FormattingEnabled = true;
			this->cmbSize->Items->AddRange(gcnew array<System::Object^>(17) {"8", "9", "10", "11", "12", "14", "16", "18", "20", "22", "24", "26", "28", "30", "36", "48", "72"});
			this->cmbSize->Location = System::Drawing::Point(69, 42);
			this->cmbSize->Name = "cmbSize";
			this->cmbSize->Size = System::Drawing::Size(115, 21);
			this->cmbSize->TabIndex = 3;
			this->cmbSize->SelectedIndexChanged += gcnew System::EventHandler(this, &LabelSetup::cmbSize_SelectedIndexChanged);
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Location = System::Drawing::Point(6, 45);
			this->label1->Name = "label1";
			this->label1->Size = System::Drawing::Size(30, 13);
			this->label1->TabIndex = 2;
			this->label1->Text = "Size:";
			// 
			// ffcFamilyName
			// 
			this->ffcFamilyName->Location = System::Drawing::Point(69, 12);
			this->ffcFamilyName->Margin = System::Windows::Forms::Padding(4);
			this->ffcFamilyName->Name = "ffcFamilyName";
			this->ffcFamilyName->Size = System::Drawing::Size(284, 27);
			this->ffcFamilyName->TabIndex = 1;
			this->ffcFamilyName->SelectedItemChanged += gcnew System::EventHandler(this, &LabelSetup::fontFamilyControl1_SelectedItemChanged);
			// 
			// lblPreview
			// 
			this->lblPreview->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;
			this->lblPreview->Location = System::Drawing::Point(3, 3);
			this->lblPreview->Name = "lblPreview";
			this->lblPreview->Size = System::Drawing::Size(360, 45);
			this->lblPreview->TabIndex = 0;
			this->lblPreview->Text = "Font Preview";
			// 
			// gpbBackgroundColor
			// 
			this->gpbBackgroundColor->Controls->Add(this->sldBackgroundOpacity);
			this->gpbBackgroundColor->Controls->Add(this->cbBackgroundColor);
			this->gpbBackgroundColor->Controls->Add(this->chkBackgroundColor);
			this->gpbBackgroundColor->Location = System::Drawing::Point(6, 168);
			this->gpbBackgroundColor->Name = "gpbBackgroundColor";
			this->gpbBackgroundColor->Size = System::Drawing::Size(153, 72);
			this->gpbBackgroundColor->TabIndex = 2;
			this->gpbBackgroundColor->TabStop = false;
			this->gpbBackgroundColor->Text = "                                                 ";
			this->gpbBackgroundColor->Enter += gcnew System::EventHandler(this, &LabelSetup::gpbBackgroundColor_Enter);
			// 
			// sldBackgroundOpacity
			// 
			this->sldBackgroundOpacity->ColorButton = this->cbBackgroundColor;
			this->sldBackgroundOpacity->FlipRamp = false;
			this->sldBackgroundOpacity->FlipText = false;
			this->sldBackgroundOpacity->InvertRamp = false;
			this->sldBackgroundOpacity->Location = System::Drawing::Point(50, 24);
			this->sldBackgroundOpacity->Maximum = 1;
			this->sldBackgroundOpacity->MaximumColor = System::Drawing::Color::Green;
			this->sldBackgroundOpacity->Minimum = 0;
			this->sldBackgroundOpacity->MinimumColor = System::Drawing::Color::FromArgb((safe_cast<int>((safe_cast<System::Byte>(0)))), (safe_cast<int>((safe_cast<System::Byte>(0)))), (safe_cast<int>((safe_cast<System::Byte>(128)))), (safe_cast<int>((safe_cast<System::Byte>(0)))));
			this->sldBackgroundOpacity->Name = "sldBackgroundOpacity";
			this->sldBackgroundOpacity->NumberFormat = nullptr;
			this->sldBackgroundOpacity->Orientation = System::Windows::Forms::Orientation::Horizontal;
			this->sldBackgroundOpacity->RampRadius = 10.0F;
			this->sldBackgroundOpacity->RampText = "Opacity";
			this->sldBackgroundOpacity->RampTextAlignment = System::Drawing::ContentAlignment::MiddleCenter;
			this->sldBackgroundOpacity->RampTextBehindRamp = true;
			this->sldBackgroundOpacity->RampTextColor = System::Drawing::Color::Black;
			this->sldBackgroundOpacity->RampTextFont = gcnew System::Drawing::Font("Microsoft Sans Serif", 9.75F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->sldBackgroundOpacity->ShowMaximum = true;
			this->sldBackgroundOpacity->ShowMinimum = true;
			this->sldBackgroundOpacity->ShowTicks = false;
			this->sldBackgroundOpacity->ShowValue = false;
			this->sldBackgroundOpacity->Size = System::Drawing::Size(88, 42);
			this->sldBackgroundOpacity->SliderColor = System::Drawing::Color::Blue;
			this->sldBackgroundOpacity->SliderRadius = 4.0F;
			this->sldBackgroundOpacity->TabIndex = 2;
			this->sldBackgroundOpacity->Text = "rampSlider1";
			this->sldBackgroundOpacity->TickColor = System::Drawing::Color::DarkGray;
			this->sldBackgroundOpacity->TickSpacing = 5.0F;
			this->sldBackgroundOpacity->Value = 1;
			this->sldBackgroundOpacity->ValueChanged += gcnew System::EventHandler(this, &LabelSetup::rampSlider1_ValueChanged);
			// 
			// cbBackgroundColor
			// 
			this->cbBackgroundColor->BevelRadius = 2;
			this->cbBackgroundColor->Color = System::Drawing::Color::Blue;
			this->cbBackgroundColor->LaunchDialogOnClick = true;
			this->cbBackgroundColor->Location = System::Drawing::Point(6, 24);
			this->cbBackgroundColor->Name = "cbBackgroundColor";
			this->cbBackgroundColor->RoundingRadius = 4;
			this->cbBackgroundColor->Size = System::Drawing::Size(36, 26);
			this->cbBackgroundColor->TabIndex = 1;
			this->cbBackgroundColor->Text = "colorButton1";
			this->cbBackgroundColor->ColorChanged += gcnew System::EventHandler(this, &LabelSetup::cbBackgroundColor_ColorChanged);
			// 
			// chkBackgroundColor
			// 
			this->chkBackgroundColor->AutoSize = true;
			this->chkBackgroundColor->Checked = true;
			this->chkBackgroundColor->CheckState = System::Windows::Forms::CheckState::Checked;
			this->chkBackgroundColor->ImageAlign = System::Drawing::ContentAlignment::MiddleLeft;
			this->chkBackgroundColor->Location = System::Drawing::Point(15, 0);
			this->chkBackgroundColor->Name = "chkBackgroundColor";
			this->chkBackgroundColor->Size = System::Drawing::Size(114, 17);
			this->chkBackgroundColor->TabIndex = 0;
			this->chkBackgroundColor->Text = "&Background Color:";
			this->chkBackgroundColor->UseVisualStyleBackColor = true;
			this->chkBackgroundColor->CheckedChanged += gcnew System::EventHandler(this, &LabelSetup::chkBackgroundColor_CheckedChanged);
			// 
			// tabAdvanced
			// 
			this->tabAdvanced->Controls->Add(this->labelAlignmentControl1);
			this->tabAdvanced->Controls->Add(this->grpOffset);
			this->tabAdvanced->Controls->Add(this->label10);
			this->tabAdvanced->Controls->Add(this->chkHalo);
			this->tabAdvanced->Controls->Add(this->chkShadow);
			this->tabAdvanced->Controls->Add(this->label5);
			this->tabAdvanced->Controls->Add(this->label4);
			this->tabAdvanced->Controls->Add(this->label3);
			this->tabAdvanced->Controls->Add(this->cmbAlignment);
			this->tabAdvanced->Controls->Add(this->cmbLabelingMethod);
			this->tabAdvanced->Controls->Add(this->cmbLabelParts);
			this->tabAdvanced->Controls->Add(this->groupBox1);
			this->tabAdvanced->Controls->Add(this->gpbUseLabelShadow);
			this->tabAdvanced->Location = System::Drawing::Point(4, 22);
			this->tabAdvanced->Name = "tabAdvanced";
			this->tabAdvanced->Size = System::Drawing::Size(366, 354);
			this->tabAdvanced->TabIndex = 2;
			this->tabAdvanced->Text = "Advanced Properties";
			this->tabAdvanced->UseVisualStyleBackColor = true;
			// 
			// labelAlignmentControl1
			// 
			this->labelAlignmentControl1->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->labelAlignmentControl1->Location = System::Drawing::Point(9, 190);
			this->labelAlignmentControl1->Name = "labelAlignmentControl1";
			this->labelAlignmentControl1->Size = System::Drawing::Size(168, 31);
			this->labelAlignmentControl1->TabIndex = 12;
			this->labelAlignmentControl1->Value = System::Drawing::ContentAlignment::MiddleCenter;
			this->labelAlignmentControl1->ValueChanged += gcnew System::EventHandler(this, &LabelSetup::labelAlignmentControl1_ValueChanged);
			// 
			// grpOffset
			// 
			this->grpOffset->Controls->Add(this->nudYOffset);
			this->grpOffset->Controls->Add(this->label11);
			this->grpOffset->Controls->Add(this->label12);
			this->grpOffset->Controls->Add(this->nudXOffset);
			this->grpOffset->Location = System::Drawing::Point(183, 169);
			this->grpOffset->Name = "grpOffset";
			this->grpOffset->Size = System::Drawing::Size(165, 73);
			this->grpOffset->TabIndex = 5;
			this->grpOffset->TabStop = false;
			this->grpOffset->Text = "Offset";
			// 
			// nudYOffset
			// 
			this->nudYOffset->DecimalPlaces = 2;
			this->nudYOffset->Location = System::Drawing::Point(63, 19);
			this->nudYOffset->Maximum = System::Decimal(gcnew array<int>(4) {256, 0, 0, 0});
			this->nudYOffset->Minimum = System::Decimal(gcnew array<int>(4) {256, 0, 0, -2147483648});
			this->nudYOffset->Name = "nudYOffset";
			this->nudYOffset->Size = System::Drawing::Size(78, 20);
			this->nudYOffset->TabIndex = 1;
			this->nudYOffset->ValueChanged += gcnew System::EventHandler(this, &LabelSetup::nudYOffset_ValueChanged);
			// 
			// label11
			// 
			this->label11->AutoSize = true;
			this->label11->Location = System::Drawing::Point(40, 21);
			this->label11->Name = "label11";
			this->label11->Size = System::Drawing::Size(17, 13);
			this->label11->TabIndex = 0;
			this->label11->Text = "&Y:";
			// 
			// label12
			// 
			this->label12->AutoSize = true;
			this->label12->Location = System::Drawing::Point(40, 49);
			this->label12->Name = "label12";
			this->label12->Size = System::Drawing::Size(17, 13);
			this->label12->TabIndex = 2;
			this->label12->Text = "&X:";
			// 
			// nudXOffset
			// 
			this->nudXOffset->DecimalPlaces = 2;
			this->nudXOffset->Location = System::Drawing::Point(63, 45);
			this->nudXOffset->Maximum = System::Decimal(gcnew array<int>(4) {256, 0, 0, 0});
			this->nudXOffset->Minimum = System::Decimal(gcnew array<int>(4) {256, 0, 0, -2147483648});
			this->nudXOffset->Name = "nudXOffset";
			this->nudXOffset->Size = System::Drawing::Size(78, 20);
			this->nudXOffset->TabIndex = 3;
			this->nudXOffset->ValueChanged += gcnew System::EventHandler(this, &LabelSetup::nudXOffset_ValueChanged);
			// 
			// label10
			// 
			this->label10->AutoSize = true;
			this->label10->Location = System::Drawing::Point(11, 171);
			this->label10->Name = "label10";
			this->label10->Size = System::Drawing::Size(90, 13);
			this->label10->TabIndex = 4;
			this->label10->Text = "Label Orientation:";
			// 
			// chkHalo
			// 
			this->chkHalo->AutoSize = true;
			this->chkHalo->Checked = true;
			this->chkHalo->CheckState = System::Windows::Forms::CheckState::Checked;
			this->chkHalo->Location = System::Drawing::Point(14, 106);
			this->chkHalo->Name = "chkHalo";
			this->chkHalo->Size = System::Drawing::Size(73, 17);
			this->chkHalo->TabIndex = 3;
			this->chkHalo->Text = "Use &Halo:";
			this->chkHalo->UseVisualStyleBackColor = true;
			this->chkHalo->CheckedChanged += gcnew System::EventHandler(this, &LabelSetup::chkHalo_CheckedChanged);
			// 
			// chkShadow
			// 
			this->chkShadow->AutoSize = true;
			this->chkShadow->Checked = true;
			this->chkShadow->CheckState = System::Windows::Forms::CheckState::Checked;
			this->chkShadow->Location = System::Drawing::Point(14, 2);
			this->chkShadow->Name = "chkShadow";
			this->chkShadow->Size = System::Drawing::Size(119, 17);
			this->chkShadow->TabIndex = 0;
			this->chkShadow->Text = "Use Label &Shadow:";
			this->chkShadow->UseVisualStyleBackColor = true;
			this->chkShadow->CheckedChanged += gcnew System::EventHandler(this, &LabelSetup::chkShadow_CheckedChanged);
			// 
			// label5
			// 
			this->label5->AutoSize = true;
			this->label5->Location = System::Drawing::Point(6, 315);
			this->label5->Name = "label5";
			this->label5->Size = System::Drawing::Size(126, 13);
			this->label5->TabIndex = 10;
			this->label5->Text = "Label Multi-part &Features:";
			// 
			// label4
			// 
			this->label4->AutoSize = true;
			this->label4->Location = System::Drawing::Point(6, 286);
			this->label4->Name = "label4";
			this->label4->Size = System::Drawing::Size(128, 13);
			this->label4->TabIndex = 8;
			this->label4->Text = "Label Placement &Method:";
			// 
			// label3
			// 
			this->label3->AutoSize = true;
			this->label3->Location = System::Drawing::Point(6, 257);
			this->label3->Name = "label3";
			this->label3->Size = System::Drawing::Size(128, 13);
			this->label3->TabIndex = 6;
			this->label3->Text = "Multi Line Text &Alignment:";
			// 
			// cmbAlignment
			// 
			this->cmbAlignment->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbAlignment->FormattingEnabled = true;
			this->cmbAlignment->Items->AddRange(gcnew array<System::Object^>(3) {"Left", "Center", "Right"});
			this->cmbAlignment->Location = System::Drawing::Point(145, 254);
			this->cmbAlignment->Name = "cmbAlignment";
			this->cmbAlignment->Size = System::Drawing::Size(204, 21);
			this->cmbAlignment->TabIndex = 7;
			this->cmbAlignment->SelectedIndexChanged += gcnew System::EventHandler(this, &LabelSetup::cmbAlignment_SelectedIndexChanged);
			// 
			// cmbLabelingMethod
			// 
			this->cmbLabelingMethod->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbLabelingMethod->FormattingEnabled = true;
			this->cmbLabelingMethod->Location = System::Drawing::Point(145, 283);
			this->cmbLabelingMethod->Name = "cmbLabelingMethod";
			this->cmbLabelingMethod->Size = System::Drawing::Size(204, 21);
			this->cmbLabelingMethod->TabIndex = 9;
			this->cmbLabelingMethod->SelectedIndexChanged += gcnew System::EventHandler(this, &LabelSetup::cmbLabelingMethod_SelectedIndexChanged);
			// 
			// cmbLabelParts
			// 
			this->cmbLabelParts->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbLabelParts->FormattingEnabled = true;
			this->cmbLabelParts->Location = System::Drawing::Point(145, 312);
			this->cmbLabelParts->Name = "cmbLabelParts";
			this->cmbLabelParts->Size = System::Drawing::Size(204, 21);
			this->cmbLabelParts->TabIndex = 11;
			this->cmbLabelParts->SelectedIndexChanged += gcnew System::EventHandler(this, &LabelSetup::cmbLabelParts_SelectedIndexChanged);
			// 
			// groupBox1
			// 
			this->groupBox1->Controls->Add(this->clrHalo);
			this->groupBox1->Location = System::Drawing::Point(3, 106);
			this->groupBox1->Name = "groupBox1";
			this->groupBox1->Size = System::Drawing::Size(360, 53);
			this->groupBox1->TabIndex = 2;
			this->groupBox1->TabStop = false;
			this->groupBox1->Text = " ";
			// 
			// clrHalo
			// 
			this->clrHalo->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->clrHalo->Enabled = false;
			this->clrHalo->LabelText = "Halo Color:";
			this->clrHalo->Location = System::Drawing::Point(6, 19);
			this->clrHalo->Name = "clrHalo";
			this->clrHalo->Size = System::Drawing::Size(312, 21);
			this->clrHalo->TabIndex = 0;
			this->clrHalo->Value = System::Drawing::Color::Empty;
			this->clrHalo->SelectedItemChanged += gcnew System::EventHandler(this, &LabelSetup::clrHalo_SelectedItemChanged);
			// 
			// gpbUseLabelShadow
			// 
			this->gpbUseLabelShadow->Controls->Add(this->UpDownShadowOffsetY);
			this->gpbUseLabelShadow->Controls->Add(this->label9);
			this->gpbUseLabelShadow->Controls->Add(this->label8);
			this->gpbUseLabelShadow->Controls->Add(this->label7);
			this->gpbUseLabelShadow->Controls->Add(this->UpDownShadowOffsetX);
			this->gpbUseLabelShadow->Controls->Add(this->sliderOpacityShadow);
			this->gpbUseLabelShadow->Controls->Add(this->label6);
			this->gpbUseLabelShadow->Controls->Add(this->colorButtonShadow);
			this->gpbUseLabelShadow->Location = System::Drawing::Point(3, 3);
			this->gpbUseLabelShadow->Name = "gpbUseLabelShadow";
			this->gpbUseLabelShadow->Size = System::Drawing::Size(360, 97);
			this->gpbUseLabelShadow->TabIndex = 1;
			this->gpbUseLabelShadow->TabStop = false;
			this->gpbUseLabelShadow->Text = " ";
			// 
			// UpDownShadowOffsetY
			// 
			this->UpDownShadowOffsetY->DecimalPlaces = 2;
			this->UpDownShadowOffsetY->Increment = System::Decimal(gcnew array<int>(4) {25, 0, 0, 131072});
			this->UpDownShadowOffsetY->Location = System::Drawing::Point(270, 35);
			this->UpDownShadowOffsetY->Maximum = System::Decimal(gcnew array<int>(4) {256, 0, 0, 0});
			this->UpDownShadowOffsetY->Minimum = System::Decimal(gcnew array<int>(4) {256, 0, 0, -2147483648});
			this->UpDownShadowOffsetY->Name = "UpDownShadowOffsetY";
			this->UpDownShadowOffsetY->Size = System::Drawing::Size(78, 20);
			this->UpDownShadowOffsetY->TabIndex = 3;
			this->UpDownShadowOffsetY->ValueChanged += gcnew System::EventHandler(this, &LabelSetup::UpDownShadowOffsetY_ValueChanged);
			// 
			// label9
			// 
			this->label9->AutoSize = true;
			this->label9->Location = System::Drawing::Point(247, 39);
			this->label9->Name = "label9";
			this->label9->Size = System::Drawing::Size(17, 13);
			this->label9->TabIndex = 2;
			this->label9->Text = "&Y:";
			// 
			// label8
			// 
			this->label8->AutoSize = true;
			this->label8->Location = System::Drawing::Point(247, 65);
			this->label8->Name = "label8";
			this->label8->Size = System::Drawing::Size(17, 13);
			this->label8->TabIndex = 6;
			this->label8->Text = "&X:";
			// 
			// label7
			// 
			this->label7->AutoSize = true;
			this->label7->Location = System::Drawing::Point(247, 16);
			this->label7->Name = "label7";
			this->label7->Size = System::Drawing::Size(80, 13);
			this->label7->TabIndex = 1;
			this->label7->Text = "Shadow &Offset:";
			// 
			// UpDownShadowOffsetX
			// 
			this->UpDownShadowOffsetX->DecimalPlaces = 2;
			this->UpDownShadowOffsetX->Increment = System::Decimal(gcnew array<int>(4) {25, 0, 0, 131072});
			this->UpDownShadowOffsetX->Location = System::Drawing::Point(270, 61);
			this->UpDownShadowOffsetX->Maximum = System::Decimal(gcnew array<int>(4) {256, 0, 0, 0});
			this->UpDownShadowOffsetX->Minimum = System::Decimal(gcnew array<int>(4) {256, 0, 0, -2147483648});
			this->UpDownShadowOffsetX->Name = "UpDownShadowOffsetX";
			this->UpDownShadowOffsetX->Size = System::Drawing::Size(78, 20);
			this->UpDownShadowOffsetX->TabIndex = 7;
			this->UpDownShadowOffsetX->ValueChanged += gcnew System::EventHandler(this, &LabelSetup::UpDownShadowOffsetX_ValueChanged);
			// 
			// sliderOpacityShadow
			// 
			this->sliderOpacityShadow->ColorButton = nullptr;
			this->sliderOpacityShadow->FlipRamp = false;
			this->sliderOpacityShadow->FlipText = false;
			this->sliderOpacityShadow->InvertRamp = false;
			this->sliderOpacityShadow->Location = System::Drawing::Point(75, 39);
			this->sliderOpacityShadow->Maximum = 1;
			this->sliderOpacityShadow->MaximumColor = System::Drawing::Color::CornflowerBlue;
			this->sliderOpacityShadow->Minimum = 0;
			this->sliderOpacityShadow->MinimumColor = System::Drawing::Color::FromArgb((safe_cast<int>((safe_cast<System::Byte>(0)))), (safe_cast<int>((safe_cast<System::Byte>(0)))), (safe_cast<int>((safe_cast<System::Byte>(128)))), (safe_cast<int>((safe_cast<System::Byte>(0)))));
			this->sliderOpacityShadow->Name = "sliderOpacityShadow";
			this->sliderOpacityShadow->NumberFormat = nullptr;
			this->sliderOpacityShadow->Orientation = System::Windows::Forms::Orientation::Horizontal;
			this->sliderOpacityShadow->RampRadius = 8.0F;
			this->sliderOpacityShadow->RampText = "Opacity";
			this->sliderOpacityShadow->RampTextAlignment = System::Drawing::ContentAlignment::BottomCenter;
			this->sliderOpacityShadow->RampTextBehindRamp = true;
			this->sliderOpacityShadow->RampTextColor = System::Drawing::Color::Black;
			this->sliderOpacityShadow->RampTextFont = gcnew System::Drawing::Font("Microsoft Sans Serif", 12.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->sliderOpacityShadow->ShowMaximum = true;
			this->sliderOpacityShadow->ShowMinimum = true;
			this->sliderOpacityShadow->ShowTicks = true;
			this->sliderOpacityShadow->ShowValue = false;
			this->sliderOpacityShadow->Size = System::Drawing::Size(133, 42);
			this->sliderOpacityShadow->SliderColor = System::Drawing::Color::Tan;
			this->sliderOpacityShadow->SliderRadius = 4.0F;
			this->sliderOpacityShadow->TabIndex = 5;
			this->sliderOpacityShadow->Text = "rampSlider1";
			this->sliderOpacityShadow->TickColor = System::Drawing::Color::DarkGray;
			this->sliderOpacityShadow->TickSpacing = 5.0F;
			this->sliderOpacityShadow->Value = 0;
			this->sliderOpacityShadow->ValueChanged += gcnew System::EventHandler(this, &LabelSetup::sliderOpacityShadow_ValueChanged);
			// 
			// label6
			// 
			this->label6->AutoSize = true;
			this->label6->Location = System::Drawing::Point(10, 16);
			this->label6->Name = "label6";
			this->label6->Size = System::Drawing::Size(76, 13);
			this->label6->TabIndex = 0;
			this->label6->Text = "Shadow &Color:";
			// 
			// colorButtonShadow
			// 
			this->colorButtonShadow->BevelRadius = 4;
			this->colorButtonShadow->Color = System::Drawing::Color::Blue;
			this->colorButtonShadow->LaunchDialogOnClick = true;
			this->colorButtonShadow->Location = System::Drawing::Point(13, 39);
			this->colorButtonShadow->Name = "colorButtonShadow";
			this->colorButtonShadow->RoundingRadius = 10;
			this->colorButtonShadow->Size = System::Drawing::Size(47, 36);
			this->colorButtonShadow->TabIndex = 4;
			this->colorButtonShadow->Text = "colorButton1";
			this->colorButtonShadow->ColorChanged += gcnew System::EventHandler(this, &LabelSetup::colorButtonShadow_ColorChanged);
			// 
			// tabMembers
			// 
			this->tabMembers->Controls->Add(this->sqlMembers);
			this->tabMembers->Location = System::Drawing::Point(4, 22);
			this->tabMembers->Name = "tabMembers";
			this->tabMembers->Padding = System::Windows::Forms::Padding(3);
			this->tabMembers->Size = System::Drawing::Size(366, 354);
			this->tabMembers->TabIndex = 3;
			this->tabMembers->Text = "Members";
			this->tabMembers->UseVisualStyleBackColor = true;
			// 
			// sqlMembers
			// 
			this->sqlMembers->Dock = System::Windows::Forms::DockStyle::Fill;
			this->sqlMembers->ExpressionText = "";
			this->sqlMembers->Location = System::Drawing::Point(3, 3);
			this->sqlMembers->Margin = System::Windows::Forms::Padding(4);
			this->sqlMembers->Name = "sqlMembers";
			this->sqlMembers->Size = System::Drawing::Size(360, 348);
			this->sqlMembers->TabIndex = 0;
			this->sqlMembers->Table = nullptr;
			this->sqlMembers->ExpressionTextChanged += gcnew System::EventHandler(this, &LabelSetup::sqlMembers_ExpressionTextChanged);
			// 
			// LabelSetup
			// 
			this->AcceptButton = this->cmdOK;
			this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->CancelButton = this->cmdCancel;
			this->ClientSize = System::Drawing::Size(520, 472);
			this->Controls->Add(this->splitContainer1);
			this->Controls->Add(this->panel1);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->HelpButton = true;
			this->Icon = (safe_cast<System::Drawing::Icon^>(resources->GetObject("$this.Icon")));
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->MinimumSize = System::Drawing::Size(300, 298);
			this->Name = "LabelSetup";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = "Feature Labeler";
			this->TopMost = true;
			this->panel1->ResumeLayout(false);
			this->splitContainer1->Panel1->ResumeLayout(false);
			this->splitContainer1->Panel2->ResumeLayout(false);
			this->splitContainer1->ResumeLayout(false);
			this->panel3->ResumeLayout(false);
			this->panel2->ResumeLayout(false);
			this->panel2->PerformLayout();
			this->tabs->ResumeLayout(false);
			this->tabExpression->ResumeLayout(false);
			this->tabBasic->ResumeLayout(false);
			this->tabBasic->PerformLayout();
			this->gpbBorderColor->ResumeLayout(false);
			this->gpbBorderColor->PerformLayout();
			this->gpbFont->ResumeLayout(false);
			this->gpbFont->PerformLayout();
			this->gpbBackgroundColor->ResumeLayout(false);
			this->gpbBackgroundColor->PerformLayout();
			this->tabAdvanced->ResumeLayout(false);
			this->tabAdvanced->PerformLayout();
			this->grpOffset->ResumeLayout(false);
			this->grpOffset->PerformLayout();
			(safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudYOffset))->EndInit();
			(safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudXOffset))->EndInit();
			this->groupBox1->ResumeLayout(false);
			this->gpbUseLabelShadow->ResumeLayout(false);
			this->gpbUseLabelShadow->PerformLayout();
			(safe_cast<System::ComponentModel::ISupportInitialize^>(this->UpDownShadowOffsetY))->EndInit();
			(safe_cast<System::ComponentModel::ISupportInitialize^>(this->UpDownShadowOffsetX))->EndInit();
			this->tabMembers->ResumeLayout(false);
			this->ResumeLayout(false);

		}

		void LabelSetup::chkShadow_CheckedChanged(Object ^sender, EventArgs ^e)
		{
			_activeCategory->Symbolizer->DropShadowEnabled = chkShadow->Checked;
			gpbUseLabelShadow->Enabled = chkShadow->Checked;
		}

		void LabelSetup::chkHalo_CheckedChanged(Object ^sender, EventArgs ^e)
		{
			_activeCategory->Symbolizer->HaloEnabled = chkHalo->Checked;
			clrHalo->Enabled = chkHalo->Checked;
		}

		void LabelSetup::clrHalo_SelectedItemChanged(Object ^sender, EventArgs ^e)
		{
			_activeCategory->Symbolizer->HaloColor = clrHalo->Value;
		}

		void LabelSetup::chkBorder_CheckedChanged(Object ^sender, EventArgs ^e)
		{
			_activeCategory->Symbolizer->BorderVisible = chkBorder->Checked;
		}

		void LabelSetup::cmbAlignment_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
			if (_activeCategory == nullptr)
			{
				return;
			}
			_activeCategory->Symbolizer->Alignment = safe_cast<StringAlignment>(cmbAlignment->SelectedIndex);
		}

		void LabelSetup::sqlMembers_ExpressionTextChanged(Object ^sender, EventArgs ^e)
		{
			_activeCategory->FilterExpression = sqlMembers->ExpressionText;
		}

		void LabelSetup::sqlExpression_ExpressionTextChanged(Object ^sender, EventArgs ^e)
		{
			_activeCategory->Expression = sqlExpression->ExpressionText;
		}

		void LabelSetup::fontFamilyControl1_SelectedItemChanged(Object ^sender, EventArgs ^e)
		{

			UpdateFontStyles();
			UpdatePreview();


		}

		void LabelSetup::UpdateFontStyles()
		{
			FontFamily ^ff = ffcFamilyName->GetSelectedFamily();
			cmbStyle->Items->Clear();
			for (int i = 0; i < 15; i++)
			{
				FontStyle fs = safe_cast<FontStyle>(i);
				if (ff->IsStyleAvailable(fs))
				{
					cmbStyle->Items->Add(fs);
				}
			}
			if (cmbStyle->Items->Contains(FontStyle::Regular))
			{
				cmbStyle->SelectedItem = FontStyle::Regular;
			}
			else
			{
				cmbStyle->SelectedItem = cmbStyle->Items[0];
			}


		}

		LabelSetup::LabelSetup()
		{
			InitializeComponent();
			UpdateFontStyles();

			//Populate the label method drop downs
			for each (Object ^method in Enum::GetValues(LabelMethod::typeid))
			{
				cmbLabelingMethod->Items->Add(method);
			}
			for each (Object ^partMethod in Enum::GetValues(LabelParts::typeid))
			{
				cmbLabelParts->Items->Add(partMethod);
			}

			tabs->Selecting += gcnew System::Windows::Forms::TabControlCancelEventHandler(this, &LabelSetup::TabsSelecting);
			lblHelp->Text = "Each symbol group can define a separate string expression that includes attribute values.  Double click fields to add it to the expression.";
			cmbSize->SelectedIndex = 4;
			cmbStyle->SelectedIndex = 0;
			cmbAlignment->SelectedIndex = 0;
			UpdatePreview();
		}

		void LabelSetup::TabsSelecting(Object ^sender, TabControlCancelEventArgs ^e)
		{
			if (e->TabPage == tabMembers)
			{
				lblHelp->Visible = true;
				lblHelp->Text = "Use the Members tab to design a filter expression that restricts which features will be assigned to a specific label.";
			}
			else if (e->TabPage == tabExpression)
			{
				lblHelp->Visible = true;
				lblHelp->Text = "Use the Expression Tab to design the text that should appear in a label.  Fields indicated with brackets will be substituted with real values.";
			}
			else if (e->TabPage == tabBasic)
			{
				lblHelp->Visible = true;
				lblHelp->Text = "Each group can specify its own basic design characteristics.";
			}
			else if (e->TabPage == tabAdvanced)
			{
				lblHelp->Visible = true;
				lblHelp->Text = "Each group can specify its advanced characteristics.";
			}
			else
			{
				lblHelp->Visible = false;
			}
		}

		ILabelLayer ^LabelSetup::Layer::get()
		{
			return _layer;
		}

		void LabelSetup::Layer::set(ILabelLayer ^value)
		{
			_layer = value;
			UpdateLayer();
		}

		void LabelSetup::OnClosing(CancelEventArgs ^e)
		{
			e->Cancel = true;
			Hide();
			System::Windows::Forms::Form::OnClosing(e);
		}

		void LabelSetup::OnChangesApplied()
		{
			ChangesApplied(this, gcnew EventArgs());
		}

		void LabelSetup::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void LabelSetup::cmdCancel_Click(Object ^sender, EventArgs ^e)
		{
			Close();
		}

		void LabelSetup::cmdOK_Click(Object ^sender, EventArgs ^e)
		{
			OnChangesApplied();
			Close();
		}

		void LabelSetup::cmdApply_Click(Object ^sender, EventArgs ^e)
		{

			OnChangesApplied();
		}

		void LabelSetup::cmbStyle_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
			UpdatePreview();
		}

		void LabelSetup::UpdatePreview()
		{
			if (cmbSize->SelectedItem == nullptr)
			{
				return;
			}
			float size = float::Parse(cmbSize->SelectedItem->ToString());
			FontStyle style = safe_cast<FontStyle>(cmbStyle->SelectedIndex);

			try
			{
				lblPreview->Font = gcnew Font(ffcFamilyName->SelectedFamily, size, style);
				if (chkBackgroundColor->Checked)
				{
					lblPreview->BackColor = cbBackgroundColor->Color;
				}
				else
				{
					lblPreview->BackColor = SystemColors::Control;
				}
				lblPreview->ForeColor = cbFontColor->Color;
				lblPreview->Text = "Preview";
				//lblPreview.TextAlign = _activeCategory.Symbolizer.Orientation;
				lblPreview->Invalidate();
				ttLabelSetup->SetToolTip(lblPreview, "This shows a preview of the font");
				if (_activeCategory != nullptr)
				{
					_activeCategory->Symbolizer->FontFamily = ffcFamilyName->SelectedFamily;
					_activeCategory->Symbolizer->FontSize = size;
					_activeCategory->Symbolizer->FontStyle = style;
					_activeCategory->Symbolizer->FontColor = cbFontColor->Color;
				}
			}
			catch (...)
			{
				lblPreview->Font = gcnew Font("Arial", 20.0F, FontStyle::Bold);
				lblPreview->Text = "Unsupported!";
				ttLabelSetup->SetToolTip(lblPreview, "The specified combination of font family, style, or size is unsupported");
			}

		}

		void LabelSetup::cmbSize_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
			UpdatePreview();
		}

		void LabelSetup::UpdateLayer()
		{
			UpdateCategories();
			lbCategories->SelectedIndex = 0;
			cmbPriorityField->Items->Clear();
			cmbPriorityField->Items->Add("FID");
			if (_layer == nullptr)
			{
				return;
			}
			if (_layer->FeatureLayer == nullptr)
			{
				return;
			}
			if (_layer->FeatureLayer->DataSet == nullptr)
			{
				return;
			}
			if (_layer->FeatureLayer.DataSet->DataTable == nullptr)
			{
				return;
			}
			sqlExpression->Table = _layer->FeatureLayer.DataSet->DataTable;
			sqlMembers->Table = _layer->FeatureLayer.DataSet->DataTable;
			for each (DataColumn ^column in _layer->FeatureLayer.DataSet->DataTable->Columns)
			{
				cmbPriorityField->Items->Add(column->ColumnName);
			}
			UpdateControls();
		}

		void LabelSetup::lbCategories_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
			_activeCategory = dynamic_cast<ILabelCategory^>(lbCategories->SelectedItem);
			UpdateControls();
		}

		void LabelSetup::UpdateControls()
		{
			if (_ignoreUpdates)
			{
				return;
			}
			_ignoreUpdates = true;
			cmbPriorityField->SelectedItem = _activeCategory->Symbolizer.PriorityField;
			chkPreventCollision->Checked = _activeCategory->Symbolizer.PreventCollisions;
			chkPrioritizeLow->Checked = _activeCategory->Symbolizer.PrioritizeLowValues;
			cbFontColor->Color = _activeCategory->Symbolizer.FontColor;
			cbBackgroundColor->Color = _activeCategory->Symbolizer->BackColor;
			chkBackgroundColor->Checked = _activeCategory->Symbolizer.BackColorEnabled;
			cmbSize->SelectedItem = _activeCategory->Symbolizer.FontSize.ToString();
			cmbAlignment->SelectedIndex = safe_cast<int>(_activeCategory->Symbolizer.Alignment);
			ffcFamilyName->SelectedFamily = _activeCategory->Symbolizer.FontFamily;
			cmbStyle->SelectedIndex = safe_cast<int>(_activeCategory->Symbolizer.FontStyle);
			sqlExpression->ExpressionText = _activeCategory->Expression;
			sqlMembers->ExpressionText = _activeCategory->FilterExpression;
			chkBorder->Checked = _activeCategory->Symbolizer.BorderVisible;
			chkShadow->Checked = _activeCategory->Symbolizer.DropShadowEnabled;
			if (_activeCategory->Symbolizer->Orientation == 0)
			{
				_activeCategory->Symbolizer->Orientation = ContentAlignment::MiddleCenter;
			}
			labelAlignmentControl1->Value = _activeCategory->Symbolizer.Orientation;
			//Shadow color
			sliderOpacityShadow->Value = _activeCategory->Symbolizer.DropShadowColor.GetOpacity();
			colorButtonShadow->Color = _activeCategory->Symbolizer.DropShadowColor;
			Decimal offsetX = safe_cast<Decimal>(_activeCategory->Symbolizer.DropShadowPixelOffset.X);
			Decimal offsetY = safe_cast<Decimal>(_activeCategory->Symbolizer.DropShadowPixelOffset.Y);
			UpDownShadowOffsetX->Value = offsetX;
			UpDownShadowOffsetY->Value = offsetY;
			nudYOffset->Value = safe_cast<Decimal>(_activeCategory->Symbolizer.OffsetY);
			nudXOffset->Value = safe_cast<Decimal>(_activeCategory->Symbolizer.OffsetX);
			clrHalo->Value = _activeCategory->Symbolizer.HaloColor;
			chkHalo->Checked = _activeCategory->Symbolizer.HaloEnabled;
			cmbLabelingMethod->SelectedItem = _activeCategory->Symbolizer.LabelMethod;
			cmbLabelParts->SelectedItem = _activeCategory->Symbolizer.LabelParts;
			cbBorderColor->Color = _activeCategory->Symbolizer.BorderColor;
			_ignoreUpdates = false;
		}

		void LabelSetup::btnCategoryUp_Click(Object ^sender, EventArgs ^e)
		{
			ILabelCategory ^cat = dynamic_cast<ILabelCategory^>(lbCategories->SelectedItem);
			_layer->Symbology.Promote(cat);
			UpdateCategories();
			lbCategories->SelectedItem = cat;
		}

		void LabelSetup::btnCategoryDown_Click(Object ^sender, EventArgs ^e)
		{
			ILabelCategory ^cat = dynamic_cast<ILabelCategory^>(lbCategories->SelectedItem);
			_layer->Symbology.Demote(cat);
			UpdateCategories();
			lbCategories->SelectedItem = cat;
		}

		void LabelSetup::btnAdd_Click(Object ^sender, EventArgs ^e)
		{
			lbCategories->Items->Insert(0, _layer->Symbology.AddCategory());
		}

		void LabelSetup::btnSubtract_Click(Object ^sender, EventArgs ^e)
		{
			ILabelCategory ^cat = dynamic_cast<ILabelCategory^>(lbCategories->SelectedItem);
			if (cat != nullptr)
			{
				_layer->Symbology.Categories->Remove(cat);
			}
		}

		void LabelSetup::UpdateCategories()
		{
			lbCategories->SuspendLayout();
			lbCategories->Items->Clear();
			for each (ILabelCategory ^cat in _layer->Symbology.Categories)
			{
				lbCategories->Items->Insert(0, cat);
			}
			lbCategories->ResumeLayout();
		}

		void LabelSetup::chkBackgroundColor_CheckedChanged(Object ^sender, EventArgs ^e)
		{
			_activeCategory->Symbolizer->BackColorEnabled = chkBackgroundColor->Checked;
			UpdateControls();
		}

		void LabelSetup::cmbLabelingMethod_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
			_activeCategory->Symbolizer->LabelMethod = safe_cast<LabelMethod^>(cmbLabelingMethod->SelectedItem);
		}

		void LabelSetup::cmbLabelParts_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
			_activeCategory->Symbolizer->LabelParts = safe_cast<LabelParts^>(cmbLabelParts->SelectedItem);
		}

		void LabelSetup::colorButtonShadow_ColorChanged(Object ^sender, EventArgs ^e)
		{
			if (colorButtonShadow->Color != colorButtonShadow->Color.ToTransparent(safe_cast<float>(sliderOpacityShadow->Value)))
			{
				colorButtonShadow->Color = colorButtonShadow->Color.ToTransparent(safe_cast<float>(sliderOpacityShadow->Value));
				_activeCategory->Symbolizer->DropShadowColor = colorButtonShadow->Color;
			}
		}

		void LabelSetup::sliderOpacityShadow_ValueChanged(Object ^sender, EventArgs ^e)
		{
			colorButtonShadow->Color = colorButtonShadow->Color.ToTransparent(safe_cast<float>(sliderOpacityShadow->Value));
			_activeCategory->Symbolizer->DropShadowColor = colorButtonShadow->Color;
		}

		void LabelSetup::UpDownShadowOffsetY_ValueChanged(Object ^sender, EventArgs ^e)
		{
			_activeCategory->Symbolizer->DropShadowPixelOffset = PointF(safe_cast<float>(UpDownShadowOffsetX->Value), safe_cast<float>(UpDownShadowOffsetY->Value));
		}

		void LabelSetup::UpDownShadowOffsetX_ValueChanged(Object ^sender, EventArgs ^e)
		{
			_activeCategory->Symbolizer->DropShadowPixelOffset = PointF(safe_cast<float>(UpDownShadowOffsetX->Value), safe_cast<float>(UpDownShadowOffsetY->Value));
		}

		void LabelSetup::nudYOffset_ValueChanged(Object ^sender, EventArgs ^e)
		{
			_activeCategory->Symbolizer->OffsetY = safe_cast<float>(nudYOffset->Value);
		}

		void LabelSetup::nudXOffset_ValueChanged(Object ^sender, EventArgs ^e)
		{
			_activeCategory->Symbolizer->OffsetX = safe_cast<float>(nudXOffset->Value);
		}

		void LabelSetup::labelAlignmentControl1_ValueChanged(Object ^sender, EventArgs ^e)
		{
			_activeCategory->Symbolizer->Orientation = labelAlignmentControl1->Value;
		}

		void LabelSetup::rampSlider1_ValueChanged(Object ^sender, EventArgs ^e)
		{

		}

		void LabelSetup::gpbBackgroundColor_Enter(Object ^sender, EventArgs ^e)
		{

		}

		void LabelSetup::cbBackgroundColor_ColorChanged(Object ^sender, EventArgs ^e)
		{
			_activeCategory->Symbolizer->BackColor = cbBackgroundColor->Color;
			if (!_ignoreUpdates)
			{
				chkBackgroundColor->Checked = true;
			}
			UpdatePreview();
		}

		void LabelSetup::cbBorderColor_ColorChanged(Object ^sender, EventArgs ^e)
		{
			_activeCategory->Symbolizer->BorderColor = cbBorderColor->Color;
			if (!_ignoreUpdates)
			{
				_activeCategory->Symbolizer->BorderVisible = true;
				chkBorder->Checked = true;
			}
			UpdatePreview();
		}

		void LabelSetup::cbFontColor_ColorChanged(Object ^sender, EventArgs ^e)
		{
			_activeCategory->Symbolizer->FontColor = cbFontColor->Color;
			UpdatePreview();
		}

		void LabelSetup::cmbPriorityField_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
			_activeCategory->Symbolizer->PriorityField = safe_cast<String^>(cmbPriorityField->SelectedItem);
		}

		void LabelSetup::chkPrioritizeLow_CheckedChanged(Object ^sender, EventArgs ^e)
		{
			_activeCategory->Symbolizer->PrioritizeLowValues = chkPrioritizeLow->Checked;
		}

		void LabelSetup::chkPreventCollision_CheckedChanged(Object ^sender, EventArgs ^e)
		{
			_activeCategory->Symbolizer->PreventCollisions = chkPreventCollision->Checked;
		}
	}
}
