#include "DetailedPolygonSymbolControl.h"
#include "../ColorControls/ColorButton.h"
#include "../RampSlider.h"
#include "../DoubleBox.h"
#include "../Angles/AngleControl.h"
#include "../GradientControls/GradientControl.h"
#include "../OutlineControl.h"
#include "../CollectionControls/PatternCollectionControl.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Components;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		void DetailedPolygonSymbolControl::InitializeComponent()
		{
			this->btnAddToCustom = gcnew System::Windows::Forms::Button();
			this->groupBox1 = gcnew System::Windows::Forms::GroupBox();
			this->cmbUnits = gcnew System::Windows::Forms::ComboBox();
			this->lblUnits = gcnew System::Windows::Forms::Label();
			this->label3 = gcnew System::Windows::Forms::Label();
			this->lblPreview = gcnew System::Windows::Forms::Label();
			this->lblScaleMode = gcnew System::Windows::Forms::Label();
			this->cmbScaleMode = gcnew System::Windows::Forms::ComboBox();
			this->chkSmoothing = gcnew System::Windows::Forms::CheckBox();
			this->lblPatternType = gcnew System::Windows::Forms::Label();
			this->cmbPatternType = gcnew System::Windows::Forms::ComboBox();
			this->tabPatternProperties = gcnew System::Windows::Forms::TabControl();
			this->tabSimple = gcnew System::Windows::Forms::TabPage();
			this->lblColorSimple = gcnew System::Windows::Forms::Label();
			this->cbColorSimple = gcnew TopoGraphicxGIS::Components::ColorButton();
			this->sldOpacitySimple = gcnew TopoGraphicxGIS::Components::RampSlider();
			this->tabPicture = gcnew System::Windows::Forms::TabPage();
			this->dbxScaleY = gcnew TopoGraphicxGIS::Components::DoubleBox();
			this->dbxScaleX = gcnew TopoGraphicxGIS::Components::DoubleBox();
			this->angTileAngle = gcnew TopoGraphicxGIS::Components::AngleControl();
			this->lblTileMode = gcnew System::Windows::Forms::Label();
			this->cmbTileMode = gcnew System::Windows::Forms::ComboBox();
			this->btnLoadImage = gcnew System::Windows::Forms::Button();
			this->txtImage = gcnew System::Windows::Forms::TextBox();
			this->label4 = gcnew System::Windows::Forms::Label();
			this->tabGradient = gcnew System::Windows::Forms::TabPage();
			this->sliderGradient = gcnew TopoGraphicxGIS::Components::GradientControl();
			this->cmbGradientType = gcnew System::Windows::Forms::ComboBox();
			this->lblEndColor = gcnew System::Windows::Forms::Label();
			this->lblStartColor = gcnew System::Windows::Forms::Label();
			this->angGradientAngle = gcnew TopoGraphicxGIS::Components::AngleControl();
			this->tabHatch = gcnew System::Windows::Forms::TabPage();
			this->lblHatchStyle = gcnew System::Windows::Forms::Label();
			this->cmbHatchStyle = gcnew System::Windows::Forms::ComboBox();
			this->label2 = gcnew System::Windows::Forms::Label();
			this->hatchBackOpacity = gcnew TopoGraphicxGIS::Components::RampSlider();
			this->hatchBackColor = gcnew TopoGraphicxGIS::Components::ColorButton();
			this->label1 = gcnew System::Windows::Forms::Label();
			this->hatchForeOpacity = gcnew TopoGraphicxGIS::Components::RampSlider();
			this->hatchForeColor = gcnew TopoGraphicxGIS::Components::ColorButton();
			this->modeler1 = gcnew TopoGraphicxGIS::Tools::Modeler();
			this->ocOutline = gcnew TopoGraphicxGIS::Components::OutlineControl();
			this->ccPatterns = gcnew TopoGraphicxGIS::Components::PatternCollectionControl();
			this->helpProvider1 = gcnew System::Windows::Forms::HelpProvider();
			this->groupBox1->SuspendLayout();
			this->tabPatternProperties->SuspendLayout();
			this->tabSimple->SuspendLayout();
			this->tabPicture->SuspendLayout();
			this->tabGradient->SuspendLayout();
			this->tabHatch->SuspendLayout();
			this->SuspendLayout();
			// 
			// btnAddToCustom
			// 
			this->btnAddToCustom->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles^>(((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->btnAddToCustom->Location = gcnew System::Drawing::Point(372, 364);
			this->btnAddToCustom->Name = "btnAddToCustom";
			this->btnAddToCustom->Size = gcnew System::Drawing::Size(209, 23);
			this->btnAddToCustom->TabIndex = 7;
			this->btnAddToCustom->Text = "&Add to Custom Symbols";
			this->btnAddToCustom->UseVisualStyleBackColor = true;
			this->btnAddToCustom->Click += gcnew System::EventHandler(this, &DetailedPolygonSymbolControl::btnAddToCustom_Click);
			// 
			// groupBox1
			// 
			this->groupBox1->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles^>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->groupBox1->Controls->Add(this->cmbUnits);
			this->groupBox1->Controls->Add(this->lblUnits);
			this->groupBox1->Controls->Add(this->label3);
			this->groupBox1->Controls->Add(this->lblPreview);
			this->groupBox1->Controls->Add(this->lblScaleMode);
			this->groupBox1->Controls->Add(this->cmbScaleMode);
			this->groupBox1->Controls->Add(this->chkSmoothing);
			this->groupBox1->Location = gcnew System::Drawing::Point(112, 6);
			this->groupBox1->Name = "groupBox1";
			this->groupBox1->Size = gcnew System::Drawing::Size(469, 81);
			this->groupBox1->TabIndex = 1;
			this->groupBox1->TabStop = false;
			this->groupBox1->Text = "Symbolizer Characteristics";
			// 
			// cmbUnits
			// 
			this->cmbUnits->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbUnits->FormattingEnabled = true;
			this->cmbUnits->Items->AddRange(gcnew array<System::Object^>(7) {"Display", "Document", "Inch", "Millimeter", "Pixel", "Point", "World"});
			this->cmbUnits->Location = gcnew System::Drawing::Point(153, 53);
			this->cmbUnits->Name = "cmbUnits";
			this->cmbUnits->Size = gcnew System::Drawing::Size(76, 21);
			this->cmbUnits->TabIndex = 6;
			this->cmbUnits->SelectedIndexChanged += gcnew System::EventHandler(this, &DetailedPolygonSymbolControl::cmbUnits_SelectedIndexChanged);
			// 
			// lblUnits
			// 
			this->lblUnits->AutoSize = true;
			this->lblUnits->Location = gcnew System::Drawing::Point(113, 56);
			this->lblUnits->Name = "lblUnits";
			this->lblUnits->Size = gcnew System::Drawing::Size(34, 13);
			this->lblUnits->TabIndex = 5;
			this->lblUnits->Text = "&Units:";
			// 
			// label3
			// 
			this->label3->AutoSize = true;
			this->label3->Location = gcnew System::Drawing::Point(257, 16);
			this->label3->Name = "label3";
			this->label3->Size = gcnew System::Drawing::Size(48, 13);
			this->label3->TabIndex = 0;
			this->label3->Text = "Preview:";
			// 
			// lblPreview
			// 
			this->lblPreview->BackColor = System::Drawing::Color::White;
			this->lblPreview->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;
			this->lblPreview->Location = gcnew System::Drawing::Point(312, 16);
			this->lblPreview->Name = "lblPreview";
			this->lblPreview->Size = gcnew System::Drawing::Size(96, 54);
			this->lblPreview->TabIndex = 3;
			// 
			// lblScaleMode
			// 
			this->lblScaleMode->AutoSize = true;
			this->lblScaleMode->Location = gcnew System::Drawing::Point(14, 28);
			this->lblScaleMode->Name = "lblScaleMode";
			this->lblScaleMode->Size = gcnew System::Drawing::Size(67, 13);
			this->lblScaleMode->TabIndex = 1;
			this->lblScaleMode->Text = "&Scale Mode:";
			// 
			// cmbScaleMode
			// 
			this->cmbScaleMode->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbScaleMode->FormattingEnabled = true;
			this->cmbScaleMode->Items->AddRange(gcnew array<System::Object^>(3) {"Simple", "Symbolic", "Geographic"});
			this->cmbScaleMode->Location = gcnew System::Drawing::Point(87, 24);
			this->cmbScaleMode->Name = "cmbScaleMode";
			this->cmbScaleMode->Size = gcnew System::Drawing::Size(142, 21);
			this->cmbScaleMode->TabIndex = 2;
			this->cmbScaleMode->SelectedIndexChanged += gcnew System::EventHandler(this, &DetailedPolygonSymbolControl::cmbScaleMode_SelectedIndexChanged);
			// 
			// chkSmoothing
			// 
			this->chkSmoothing->AutoSize = true;
			this->chkSmoothing->Location = gcnew System::Drawing::Point(17, 55);
			this->chkSmoothing->Name = "chkSmoothing";
			this->chkSmoothing->Size = gcnew System::Drawing::Size(76, 17);
			this->chkSmoothing->TabIndex = 4;
			this->chkSmoothing->Text = "Sm&oothing";
			this->chkSmoothing->UseVisualStyleBackColor = true;
			this->chkSmoothing->CheckedChanged += gcnew System::EventHandler(this, &DetailedPolygonSymbolControl::chkSmoothing_CheckedChanged);
			// 
			// lblPatternType
			// 
			this->lblPatternType->AutoSize = true;
			this->lblPatternType->Location = gcnew System::Drawing::Point(113, 100);
			this->lblPatternType->Name = "lblPatternType";
			this->lblPatternType->Size = gcnew System::Drawing::Size(71, 13);
			this->lblPatternType->TabIndex = 2;
			this->lblPatternType->Text = "&Pattern Type:";
			// 
			// cmbPatternType
			// 
			this->cmbPatternType->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbPatternType->FormattingEnabled = true;
			this->cmbPatternType->Items->AddRange(gcnew array<System::Object^>(4) {"Gradient", "Picture", "Simple", "Hatch"});
			this->cmbPatternType->Location = gcnew System::Drawing::Point(186, 97);
			this->cmbPatternType->Name = "cmbPatternType";
			this->cmbPatternType->Size = gcnew System::Drawing::Size(168, 21);
			this->cmbPatternType->TabIndex = 3;
			this->cmbPatternType->SelectedIndexChanged += gcnew System::EventHandler(this, &DetailedPolygonSymbolControl::cmbPatternType_SelectedIndexChanged);
			// 
			// tabPatternProperties
			// 
			this->tabPatternProperties->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles^>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom) | System::Windows::Forms::AnchorStyles::Left)));
			this->tabPatternProperties->Controls->Add(this->tabSimple);
			this->tabPatternProperties->Controls->Add(this->tabPicture);
			this->tabPatternProperties->Controls->Add(this->tabGradient);
			this->tabPatternProperties->Controls->Add(this->tabHatch);
			this->tabPatternProperties->Location = gcnew System::Drawing::Point(112, 133);
			this->tabPatternProperties->Name = "tabPatternProperties";
			this->tabPatternProperties->SelectedIndex = 0;
			this->tabPatternProperties->Size = gcnew System::Drawing::Size(246, 258);
			this->tabPatternProperties->TabIndex = 5;
			// 
			// tabSimple
			// 
			this->tabSimple->Controls->Add(this->lblColorSimple);
			this->tabSimple->Controls->Add(this->cbColorSimple);
			this->tabSimple->Controls->Add(this->sldOpacitySimple);
			this->tabSimple->Location = gcnew System::Drawing::Point(4, 22);
			this->tabSimple->Name = "tabSimple";
			this->tabSimple->Padding = gcnew System::Windows::Forms::Padding(3);
			this->tabSimple->Size = gcnew System::Drawing::Size(238, 232);
			this->tabSimple->TabIndex = 0;
			this->tabSimple->Text = "Simple";
			this->tabSimple->UseVisualStyleBackColor = true;
			// 
			// lblColorSimple
			// 
			this->lblColorSimple->AutoSize = true;
			this->lblColorSimple->Location = gcnew System::Drawing::Point(40, 17);
			this->lblColorSimple->Name = "lblColorSimple";
			this->lblColorSimple->Size = gcnew System::Drawing::Size(34, 13);
			this->lblColorSimple->TabIndex = 0;
			this->lblColorSimple->Text = "Color:";
			// 
			// cbColorSimple
			// 
			this->cbColorSimple->BevelRadius = 4;
			this->cbColorSimple->Color = System::Drawing::Color::Blue;
			this->cbColorSimple->LaunchDialogOnClick = true;
			this->cbColorSimple->Location = gcnew System::Drawing::Point(52, 48);
			this->cbColorSimple->Name = "cbColorSimple";
			this->cbColorSimple->RoundingRadius = 10;
			this->cbColorSimple->Size = gcnew System::Drawing::Size(47, 36);
			this->cbColorSimple->TabIndex = 1;
			this->cbColorSimple->Text = "colorButton1";
			this->cbColorSimple->ColorChanged += gcnew System::EventHandler(this, &DetailedPolygonSymbolControl::cbColorSimple_ColorChanged);
			// 
			// sldOpacitySimple
			// 
			this->sldOpacitySimple->FlipRamp = false;
			this->sldOpacitySimple->FlipText = false;
			this->sldOpacitySimple->InvertRamp = false;
			this->sldOpacitySimple->Location = gcnew System::Drawing::Point(112, 48);
			this->sldOpacitySimple->Maximum = 1;
			this->sldOpacitySimple->MaximumColor = System::Drawing::Color::CornflowerBlue;
			this->sldOpacitySimple->Minimum = 0;
			this->sldOpacitySimple->MinimumColor = System::Drawing::Color::FromArgb((safe_cast<int>((safe_cast<System::Byte>(0)))), (safe_cast<int>((safe_cast<System::Byte>(0)))), (safe_cast<int>((safe_cast<System::Byte>(128)))), (safe_cast<int>((safe_cast<System::Byte>(0)))));
			this->sldOpacitySimple->Name = "sldOpacitySimple";
			this->sldOpacitySimple->NumberFormat = nullptr;
			this->sldOpacitySimple->Orientation = System::Windows::Forms::Orientation::Horizontal;
			this->sldOpacitySimple->RampRadius = 8.0F;
			this->sldOpacitySimple->RampText = "Opacity";
			this->sldOpacitySimple->RampTextAlignment = System::Drawing::ContentAlignment::BottomCenter;
			this->sldOpacitySimple->RampTextBehindRamp = true;
			this->sldOpacitySimple->RampTextColor = System::Drawing::Color::Black;
			this->sldOpacitySimple->RampTextFont = gcnew System::Drawing::Font("Microsoft Sans Serif", 12.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->sldOpacitySimple->ShowMaximum = true;
			this->sldOpacitySimple->ShowMinimum = true;
			this->sldOpacitySimple->ShowTicks = true;
			this->sldOpacitySimple->ShowValue = false;
			this->sldOpacitySimple->Size = gcnew System::Drawing::Size(81, 42);
			this->sldOpacitySimple->SliderColor = System::Drawing::Color::SteelBlue;
			this->sldOpacitySimple->SliderRadius = 4.0F;
			this->sldOpacitySimple->TabIndex = 2;
			this->sldOpacitySimple->Text = "rampSlider1";
			this->sldOpacitySimple->TickColor = System::Drawing::Color::DarkGray;
			this->sldOpacitySimple->TickSpacing = 5.0F;
			this->sldOpacitySimple->Value = 0;
			this->sldOpacitySimple->ValueChanged += gcnew System::EventHandler(this, &DetailedPolygonSymbolControl::sldOpacitySimple_ValueChanged);
			// 
			// tabPicture
			// 
			this->tabPicture->Controls->Add(this->dbxScaleY);
			this->tabPicture->Controls->Add(this->dbxScaleX);
			this->tabPicture->Controls->Add(this->angTileAngle);
			this->tabPicture->Controls->Add(this->lblTileMode);
			this->tabPicture->Controls->Add(this->cmbTileMode);
			this->tabPicture->Controls->Add(this->btnLoadImage);
			this->tabPicture->Controls->Add(this->txtImage);
			this->tabPicture->Controls->Add(this->label4);
			this->tabPicture->Location = gcnew System::Drawing::Point(4, 22);
			this->tabPicture->Name = "tabPicture";
			this->tabPicture->Size = gcnew System::Drawing::Size(238, 232);
			this->tabPicture->TabIndex = 1;
			this->tabPicture->Text = "Picture";
			this->tabPicture->UseVisualStyleBackColor = true;
			// 
			// dbxScaleY
			// 
			this->dbxScaleY->BackColorInvalid = System::Drawing::Color::Salmon;
			this->dbxScaleY->BackColorRegular = System::Drawing::Color::Empty;
			this->dbxScaleY->Caption = "Scale Y:";
			this->dbxScaleY->InvalidHelp = "The value entered could not be correctly parsed into a valid double precision flo" +
				"ating point value.";
			this->dbxScaleY->IsValid = true;
			this->dbxScaleY->Location = gcnew System::Drawing::Point(37, 181);
			this->dbxScaleY->Name = "dbxScaleY";
			this->dbxScaleY->RegularHelp = "Enter a double precision floating point value.";
			this->dbxScaleY->Size = gcnew System::Drawing::Size(169, 27);
			this->dbxScaleY->TabIndex = 7;
			this->dbxScaleY->Value = 0;
			this->dbxScaleY->TextChanged += gcnew System::EventHandler(this, &DetailedPolygonSymbolControl::dbxScaleY_TextChanged);
			// 
			// dbxScaleX
			// 
			this->dbxScaleX->BackColorInvalid = System::Drawing::Color::Salmon;
			this->dbxScaleX->BackColorRegular = System::Drawing::Color::Empty;
			this->dbxScaleX->Caption = "Scale X:";
			this->dbxScaleX->InvalidHelp = "The value entered could not be correctly parsed into a valid double precision flo" +
				"ating point value.";
			this->dbxScaleX->IsValid = true;
			this->dbxScaleX->Location = gcnew System::Drawing::Point(37, 150);
			this->dbxScaleX->Name = "dbxScaleX";
			this->dbxScaleX->RegularHelp = "Enter a double precision floating point value.";
			this->dbxScaleX->Size = gcnew System::Drawing::Size(169, 28);
			this->dbxScaleX->TabIndex = 6;
			this->dbxScaleX->Value = 0;
			this->dbxScaleX->TextChanged += gcnew System::EventHandler(this, &DetailedPolygonSymbolControl::dbxScaleX_TextChanged);
			// 
			// angTileAngle
			// 
			this->angTileAngle->Angle = 0;
			this->angTileAngle->Clockwise = false;
			this->angTileAngle->KnobColor = System::Drawing::Color::SteelBlue;
			this->angTileAngle->Location = gcnew System::Drawing::Point(32, 80);
			this->angTileAngle->Name = "angTileAngle";
			this->angTileAngle->Size = gcnew System::Drawing::Size(181, 61);
			this->angTileAngle->StartAngle = 0;
			this->angTileAngle->TabIndex = 5;
			this->angTileAngle->AngleChanged += gcnew System::EventHandler(this, &DetailedPolygonSymbolControl::angTileAngle_AngleChanged);
			// 
			// lblTileMode
			// 
			this->lblTileMode->AutoSize = true;
			this->lblTileMode->Location = gcnew System::Drawing::Point(34, 56);
			this->lblTileMode->Name = "lblTileMode";
			this->lblTileMode->Size = gcnew System::Drawing::Size(56, 13);
			this->lblTileMode->TabIndex = 3;
			this->lblTileMode->Text = "&Tile mode:";
			// 
			// cmbTileMode
			// 
			this->cmbTileMode->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbTileMode->FormattingEnabled = true;
			this->cmbTileMode->Items->AddRange(gcnew array<System::Object^>(5) {"Clamp", "Tile", "TileFlipX", "TileFlipXY", "TileFlipY"});
			this->cmbTileMode->Location = gcnew System::Drawing::Point(93, 53);
			this->cmbTileMode->Name = "cmbTileMode";
			this->cmbTileMode->Size = gcnew System::Drawing::Size(113, 21);
			this->cmbTileMode->TabIndex = 4;
			this->cmbTileMode->SelectedIndexChanged += gcnew System::EventHandler(this, &DetailedPolygonSymbolControl::cmbTileMode_SelectedIndexChanged);
			// 
			// btnLoadImage
			// 
			this->btnLoadImage->Location = gcnew System::Drawing::Point(183, 27);
			this->btnLoadImage->Name = "btnLoadImage";
			this->btnLoadImage->Size = gcnew System::Drawing::Size(26, 20);
			this->btnLoadImage->TabIndex = 2;
			this->btnLoadImage->Text = "...";
			this->btnLoadImage->UseVisualStyleBackColor = true;
			this->btnLoadImage->Click += gcnew System::EventHandler(this, &DetailedPolygonSymbolControl::btnLoadImage_Click);
			// 
			// txtImage
			// 
			this->txtImage->Enabled = false;
			this->txtImage->Location = gcnew System::Drawing::Point(32, 27);
			this->txtImage->Name = "txtImage";
			this->txtImage->Size = gcnew System::Drawing::Size(145, 20);
			this->txtImage->TabIndex = 1;
			// 
			// label4
			// 
			this->label4->AutoSize = true;
			this->label4->Location = gcnew System::Drawing::Point(29, 11);
			this->label4->Name = "label4";
			this->label4->Size = gcnew System::Drawing::Size(39, 13);
			this->label4->TabIndex = 0;
			this->label4->Text = "&Image:";
			// 
			// tabGradient
			// 
			this->tabGradient->Controls->Add(this->sliderGradient);
			this->tabGradient->Controls->Add(this->cmbGradientType);
			this->tabGradient->Controls->Add(this->lblEndColor);
			this->tabGradient->Controls->Add(this->lblStartColor);
			this->tabGradient->Controls->Add(this->angGradientAngle);
			this->tabGradient->Location = gcnew System::Drawing::Point(4, 22);
			this->tabGradient->Name = "tabGradient";
			this->tabGradient->Size = gcnew System::Drawing::Size(238, 232);
			this->tabGradient->TabIndex = 2;
			this->tabGradient->Text = "Gradient";
			this->tabGradient->UseVisualStyleBackColor = true;
			// 
			// sliderGradient
			// 
			this->sliderGradient->EndValue = 0.8F;
			this->sliderGradient->Location = gcnew System::Drawing::Point(12, 52);
			this->sliderGradient->MaximumColor = System::Drawing::Color::Blue;
			this->sliderGradient->MinimumColor = System::Drawing::Color::Lime;
			this->sliderGradient->Name = "sliderGradient";
			this->sliderGradient->Size = gcnew System::Drawing::Size(205, 103);
			this->sliderGradient->SlidersEnabled = true;
			this->sliderGradient->StartValue = 0.2F;
			this->sliderGradient->TabIndex = 3;
			this->sliderGradient->GradientChanging += gcnew System::EventHandler(this, &DetailedPolygonSymbolControl::sliderGradient_GradientChanging);
			// 
			// cmbGradientType
			// 
			this->cmbGradientType->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbGradientType->FormattingEnabled = true;
			this->cmbGradientType->Items->AddRange(gcnew array<System::Object^>(3) {"Circular", "Linear", "Rectangular"});
			this->cmbGradientType->Location = gcnew System::Drawing::Point(12, 9);
			this->cmbGradientType->Name = "cmbGradientType";
			this->cmbGradientType->Size = gcnew System::Drawing::Size(205, 21);
			this->cmbGradientType->TabIndex = 0;
			this->cmbGradientType->SelectedIndexChanged += gcnew System::EventHandler(this, &DetailedPolygonSymbolControl::cmbGradientType_SelectedIndexChanged);
			// 
			// lblEndColor
			// 
			this->lblEndColor->AutoSize = true;
			this->lblEndColor->Location = gcnew System::Drawing::Point(161, 36);
			this->lblEndColor->Name = "lblEndColor";
			this->lblEndColor->Size = gcnew System::Drawing::Size(56, 13);
			this->lblEndColor->TabIndex = 2;
			this->lblEndColor->Text = "End Color:";
			// 
			// lblStartColor
			// 
			this->lblStartColor->AutoSize = true;
			this->lblStartColor->Location = gcnew System::Drawing::Point(11, 36);
			this->lblStartColor->Name = "lblStartColor";
			this->lblStartColor->Size = gcnew System::Drawing::Size(59, 13);
			this->lblStartColor->TabIndex = 1;
			this->lblStartColor->Text = "Start Color:";
			// 
			// angGradientAngle
			// 
			this->angGradientAngle->Angle = 0;
			this->angGradientAngle->Clockwise = false;
			this->angGradientAngle->KnobColor = System::Drawing::Color::SteelBlue;
			this->angGradientAngle->Location = gcnew System::Drawing::Point(26, 161);
			this->angGradientAngle->Name = "angGradientAngle";
			this->angGradientAngle->Size = gcnew System::Drawing::Size(175, 68);
			this->angGradientAngle->StartAngle = 0;
			this->angGradientAngle->TabIndex = 4;
			this->angGradientAngle->AngleChanged += gcnew System::EventHandler(this, &DetailedPolygonSymbolControl::angGradientAngle_AngleChanged);
			// 
			// tabHatch
			// 
			this->tabHatch->Controls->Add(this->lblHatchStyle);
			this->tabHatch->Controls->Add(this->cmbHatchStyle);
			this->tabHatch->Controls->Add(this->label2);
			this->tabHatch->Controls->Add(this->hatchBackOpacity);
			this->tabHatch->Controls->Add(this->hatchBackColor);
			this->tabHatch->Controls->Add(this->label1);
			this->tabHatch->Controls->Add(this->hatchForeOpacity);
			this->tabHatch->Controls->Add(this->hatchForeColor);
			this->tabHatch->Location = gcnew System::Drawing::Point(4, 22);
			this->tabHatch->Name = "tabHatch";
			this->tabHatch->Size = gcnew System::Drawing::Size(238, 232);
			this->tabHatch->TabIndex = 3;
			this->tabHatch->Text = "Hatch";
			this->tabHatch->UseVisualStyleBackColor = true;
			// 
			// lblHatchStyle
			// 
			this->lblHatchStyle->AutoSize = true;
			this->lblHatchStyle->Location = gcnew System::Drawing::Point(16, 27);
			this->lblHatchStyle->Name = "lblHatchStyle";
			this->lblHatchStyle->Size = gcnew System::Drawing::Size(65, 13);
			this->lblHatchStyle->TabIndex = 0;
			this->lblHatchStyle->Text = "&Hatch Style:";
			// 
			// cmbHatchStyle
			// 
			this->cmbHatchStyle->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbHatchStyle->FormattingEnabled = true;
			this->cmbHatchStyle->Location = gcnew System::Drawing::Point(90, 24);
			this->cmbHatchStyle->Name = "cmbHatchStyle";
			this->cmbHatchStyle->Size = gcnew System::Drawing::Size(135, 21);
			this->cmbHatchStyle->TabIndex = 1;
			this->cmbHatchStyle->SelectedIndexChanged += gcnew System::EventHandler(this, &DetailedPolygonSymbolControl::cmbHatchStyle_SelectedIndexChanged);
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Location = gcnew System::Drawing::Point(16, 138);
			this->label2->Name = "label2";
			this->label2->Size = gcnew System::Drawing::Size(94, 13);
			this->label2->TabIndex = 5;
			this->label2->Text = "&Background color:";
			// 
			// hatchBackOpacity
			// 
			this->hatchBackOpacity->FlipRamp = false;
			this->hatchBackOpacity->FlipText = false;
			this->hatchBackOpacity->InvertRamp = false;
			this->hatchBackOpacity->Location = gcnew System::Drawing::Point(90, 163);
			this->hatchBackOpacity->Maximum = 1;
			this->hatchBackOpacity->MaximumColor = System::Drawing::Color::CornflowerBlue;
			this->hatchBackOpacity->Minimum = 0;
			this->hatchBackOpacity->MinimumColor = System::Drawing::Color::FromArgb((safe_cast<int>((safe_cast<System::Byte>(0)))), (safe_cast<int>((safe_cast<System::Byte>(0)))), (safe_cast<int>((safe_cast<System::Byte>(128)))), (safe_cast<int>((safe_cast<System::Byte>(0)))));
			this->hatchBackOpacity->Name = "hatchBackOpacity";
			this->hatchBackOpacity->NumberFormat = nullptr;
			this->hatchBackOpacity->Orientation = System::Windows::Forms::Orientation::Horizontal;
			this->hatchBackOpacity->RampRadius = 8.0F;
			this->hatchBackOpacity->RampText = "Opacity";
			this->hatchBackOpacity->RampTextAlignment = System::Drawing::ContentAlignment::BottomCenter;
			this->hatchBackOpacity->RampTextBehindRamp = true;
			this->hatchBackOpacity->RampTextColor = System::Drawing::Color::Black;
			this->hatchBackOpacity->RampTextFont = gcnew System::Drawing::Font("Microsoft Sans Serif", 12.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->hatchBackOpacity->ShowMaximum = true;
			this->hatchBackOpacity->ShowMinimum = true;
			this->hatchBackOpacity->ShowTicks = true;
			this->hatchBackOpacity->ShowValue = false;
			this->hatchBackOpacity->Size = gcnew System::Drawing::Size(135, 42);
			this->hatchBackOpacity->SliderColor = System::Drawing::Color::Tan;
			this->hatchBackOpacity->SliderRadius = 4.0F;
			this->hatchBackOpacity->TabIndex = 7;
			this->hatchBackOpacity->Text = "rampSlider2";
			this->hatchBackOpacity->TickColor = System::Drawing::Color::DarkGray;
			this->hatchBackOpacity->TickSpacing = 5.0F;
			this->hatchBackOpacity->Value = 0;
			this->hatchBackOpacity->ValueChanged += gcnew System::EventHandler(this, &DetailedPolygonSymbolControl::hatchBackOpacity_ValueChanged);
			// 
			// hatchBackColor
			// 
			this->hatchBackColor->BevelRadius = 4;
			this->hatchBackColor->Color = System::Drawing::Color::Blue;
			this->hatchBackColor->LaunchDialogOnClick = true;
			this->hatchBackColor->Location = gcnew System::Drawing::Point(19, 163);
			this->hatchBackColor->Name = "hatchBackColor";
			this->hatchBackColor->RoundingRadius = 10;
			this->hatchBackColor->Size = gcnew System::Drawing::Size(47, 36);
			this->hatchBackColor->TabIndex = 6;
			this->hatchBackColor->Text = "colorButton1";
			this->hatchBackColor->ColorChanged += gcnew System::EventHandler(this, &DetailedPolygonSymbolControl::hatchBackColor_ColorChanged);
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Location = gcnew System::Drawing::Point(16, 66);
			this->label1->Name = "label1";
			this->label1->Size = gcnew System::Drawing::Size(90, 13);
			this->label1->TabIndex = 2;
			this->label1->Text = "&Foreground color:";
			// 
			// hatchForeOpacity
			// 
			this->hatchForeOpacity->FlipRamp = false;
			this->hatchForeOpacity->FlipText = false;
			this->hatchForeOpacity->InvertRamp = false;
			this->hatchForeOpacity->Location = gcnew System::Drawing::Point(90, 91);
			this->hatchForeOpacity->Maximum = 1;
			this->hatchForeOpacity->MaximumColor = System::Drawing::Color::CornflowerBlue;
			this->hatchForeOpacity->Minimum = 0;
			this->hatchForeOpacity->MinimumColor = System::Drawing::Color::FromArgb((safe_cast<int>((safe_cast<System::Byte>(0)))), (safe_cast<int>((safe_cast<System::Byte>(0)))), (safe_cast<int>((safe_cast<System::Byte>(128)))), (safe_cast<int>((safe_cast<System::Byte>(0)))));
			this->hatchForeOpacity->Name = "hatchForeOpacity";
			this->hatchForeOpacity->NumberFormat = nullptr;
			this->hatchForeOpacity->Orientation = System::Windows::Forms::Orientation::Horizontal;
			this->hatchForeOpacity->RampRadius = 8.0F;
			this->hatchForeOpacity->RampText = "Opacity";
			this->hatchForeOpacity->RampTextAlignment = System::Drawing::ContentAlignment::BottomCenter;
			this->hatchForeOpacity->RampTextBehindRamp = true;
			this->hatchForeOpacity->RampTextColor = System::Drawing::Color::Black;
			this->hatchForeOpacity->RampTextFont = gcnew System::Drawing::Font("Microsoft Sans Serif", 12.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->hatchForeOpacity->ShowMaximum = true;
			this->hatchForeOpacity->ShowMinimum = true;
			this->hatchForeOpacity->ShowTicks = true;
			this->hatchForeOpacity->ShowValue = false;
			this->hatchForeOpacity->Size = gcnew System::Drawing::Size(135, 42);
			this->hatchForeOpacity->SliderColor = System::Drawing::Color::Tan;
			this->hatchForeOpacity->SliderRadius = 4.0F;
			this->hatchForeOpacity->TabIndex = 4;
			this->hatchForeOpacity->Text = "rampSlider1";
			this->hatchForeOpacity->TickColor = System::Drawing::Color::DarkGray;
			this->hatchForeOpacity->TickSpacing = 5.0F;
			this->hatchForeOpacity->Value = 0;
			this->hatchForeOpacity->ValueChanged += gcnew System::EventHandler(this, &DetailedPolygonSymbolControl::hatchForeOpacity_ValueChanged);
			// 
			// hatchForeColor
			// 
			this->hatchForeColor->BevelRadius = 4;
			this->hatchForeColor->Color = System::Drawing::Color::Blue;
			this->hatchForeColor->LaunchDialogOnClick = true;
			this->hatchForeColor->Location = gcnew System::Drawing::Point(19, 91);
			this->hatchForeColor->Name = "hatchForeColor";
			this->hatchForeColor->RoundingRadius = 10;
			this->hatchForeColor->Size = gcnew System::Drawing::Size(47, 36);
			this->hatchForeColor->TabIndex = 3;
			this->hatchForeColor->ColorChanged += gcnew System::EventHandler(this, &DetailedPolygonSymbolControl::hatchForeColor_ColorChanged);
			// 
			// modeler1
			// 
			this->modeler1->AllowDrop = true;
			this->modeler1->BackColor = System::Drawing::Color::FromArgb((safe_cast<int>((safe_cast<System::Byte>(192)))), (safe_cast<int>((safe_cast<System::Byte>(192)))), (safe_cast<int>((safe_cast<System::Byte>(255)))));
			this->modeler1->BackgroundImageLayout = System::Windows::Forms::ImageLayout::None;
			this->modeler1->Cursor = System::Windows::Forms::Cursors::Default;
			this->modeler1->DataColor = System::Drawing::Color::LightGreen;
			this->modeler1->DataFont = gcnew System::Drawing::Font("Tahoma", 8.0F);
			this->modeler1->DataShape = TopoGraphicxGIS::Tools::ModelShapes::Ellipse;
			this->modeler1->DefaultFileExtension = "mwm";
			this->modeler1->DrawingQuality = System::Drawing::Drawing2D::SmoothingMode::Default;
			this->modeler1->EnableLinking = false;
			this->modeler1->IsInitialized = true;
			this->modeler1->Location = gcnew System::Drawing::Point(512, 237);
			this->modeler1->MaxExecutionThreads = 2;
			this->modeler1->ModelFilename = nullptr;
			this->modeler1->Name = "modeler1";
			this->modeler1->ShowWaterMark = true;
			this->modeler1->Size = gcnew System::Drawing::Size(8, 8);
			this->modeler1->TabIndex = 6;
			this->modeler1->ToolColor = System::Drawing::Color::Khaki;
			this->modeler1->ToolFont = gcnew System::Drawing::Font("Tahoma", 8.0F);
			this->modeler1->ToolManager = nullptr;
			this->modeler1->ToolShape = TopoGraphicxGIS::Tools::ModelShapes::Rectangle;
			this->modeler1->WorkingPath = nullptr;
			this->modeler1->ZoomFactor = 1.0F;
			// 
			// ocOutline
			// 
			this->ocOutline->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles^>(((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->ocOutline->Location = gcnew System::Drawing::Point(372, 123);
			this->ocOutline->Name = "ocOutline";
			this->ocOutline->Pattern = nullptr;
			this->ocOutline->Size = gcnew System::Drawing::Size(209, 235);
			this->ocOutline->TabIndex = 4;
			this->ocOutline->OutlineChanged += gcnew System::EventHandler(this, &DetailedPolygonSymbolControl::ocOutline_OutlineChanged);
			// 
			// ccPatterns
			// 
			this->ccPatterns->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles^>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom) | System::Windows::Forms::AnchorStyles::Left)));
			this->ccPatterns->Location = gcnew System::Drawing::Point(0, 0);
			this->ccPatterns->Name = "ccPatterns";
			this->ccPatterns->Size = gcnew System::Drawing::Size(106, 391);
			this->ccPatterns->TabIndex = 0;
			this->ccPatterns->Load += gcnew System::EventHandler(this, &DetailedPolygonSymbolControl::ccPatterns_Load);
			// 
			// DetailedPolygonSymbolControl
			// 
			this->AutoScaleDimensions = gcnew System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->Controls->Add(this->groupBox1);
			this->Controls->Add(this->btnAddToCustom);
			this->Controls->Add(this->modeler1);
			this->Controls->Add(this->ocOutline);
			this->Controls->Add(this->tabPatternProperties);
			this->Controls->Add(this->lblPatternType);
			this->Controls->Add(this->cmbPatternType);
			this->Controls->Add(this->ccPatterns);
			this->Name = "DetailedPolygonSymbolControl";
			this->Size = gcnew System::Drawing::Size(584, 394);
			this->groupBox1->ResumeLayout(false);
			this->groupBox1->PerformLayout();
			this->tabPatternProperties->ResumeLayout(false);
			this->tabSimple->ResumeLayout(false);
			this->tabSimple->PerformLayout();
			this->tabPicture->ResumeLayout(false);
			this->tabPicture->PerformLayout();
			this->tabGradient->ResumeLayout(false);
			this->tabGradient->PerformLayout();
			this->tabHatch->ResumeLayout(false);
			this->tabHatch->PerformLayout();
			this->ResumeLayout(false);
			this->PerformLayout();

		}

		DetailedPolygonSymbolControl::DetailedPolygonSymbolControl()
		{
			InitializeComponent();
		}

		DetailedPolygonSymbolControl::DetailedPolygonSymbolControl(IPolygonSymbolizer ^original)
		{
			InitializeComponent();
			Configure();
			Initialize(original);
		}

		void DetailedPolygonSymbolControl::Configure()
		{
			ccPatterns->SelectedItemChanged += gcnew System::EventHandler(this, &DetailedPolygonSymbolControl::ccPatterns_SelectedItemChanged);
			ccPatterns->AddClicked += gcnew System::EventHandler(this, &DetailedPolygonSymbolControl::ccPatterns_AddClicked);
			lblPreview->Paint += lblPreview_Paint;
			ocOutline->ChangesApplied += gcnew System::EventHandler(this, &DetailedPolygonSymbolControl::ocOutline_ChangesApplied);


		}

		void DetailedPolygonSymbolControl::ocOutline_ChangesApplied(Object ^sender, EventArgs ^e)
		{
			_original->CopyProperties(_symbolizer);
		}

		void DetailedPolygonSymbolControl::lblPreview_Paint(Object ^sender, PaintEventArgs ^e)
		{
			UpdatePreview(e->Graphics);
		}

		void DetailedPolygonSymbolControl::Initialize(IPolygonSymbolizer ^original)
		{
			_symbolizer = original->Copy();
			_original = original;
			ccPatterns->Patterns = _symbolizer->Patterns;
			ccPatterns->RefreshList();
			if (_symbolizer->Patterns->Count > 0)
			{
				ccPatterns->SelectedPattern = _symbolizer->Patterns[0];
			}
			ocOutline->Pattern = ccPatterns->SelectedPattern;
			UpdatePreview();
			UpdatePatternControls();

		}

		void DetailedPolygonSymbolControl::ApplyChanges()
		{
			OnApplyChanges();
		}

		void DetailedPolygonSymbolControl::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void DetailedPolygonSymbolControl::OnApplyChanges()
		{
			_original->CopyProperties(_symbolizer);
			ChangesApplied(this, gcnew EventArgs());
		}

		void DetailedPolygonSymbolControl::OnAddToCustomSymbols()
		{
			AddToCustomSymbols(this, gcnew PolygonSymbolizerEventArgs(_symbolizer));
		}

		void DetailedPolygonSymbolControl::UpdatePatternControls()
		{
			_ignoreChanges = true;
			cmbScaleMode->SelectedItem = _symbolizer->ScaleMode.ToString();
			chkSmoothing->Checked = _symbolizer->Smoothing;
			_disableUnitWarning = true;
			cmbUnits->SelectedItem = _symbolizer->Units.ToString();
			_disableUnitWarning = false;
			ocOutline->Pattern = ccPatterns->SelectedPattern;
			ISimplePattern ^sp = dynamic_cast<ISimplePattern^>(ccPatterns->SelectedPattern);
			if (sp != nullptr)
			{
				UpdateSimplePatternControls(sp);
			}
			IPicturePattern ^pp = dynamic_cast<IPicturePattern^>(ccPatterns->SelectedPattern);
			if (pp != nullptr)
			{
				UpdatePicturePatternControls(pp);
			}
			IGradientPattern ^gp = dynamic_cast<IGradientPattern^>(ccPatterns->SelectedPattern);
			if (gp != nullptr)
			{
				UpdateGradientPatternControls(gp);
			}
			IHatchPattern ^hp = dynamic_cast<IHatchPattern^>(ccPatterns->SelectedPattern);
			if (hp != nullptr)
			{
				UpdateHatchPatternControls(hp);
			}
			_ignoreChanges = false;
			UpdatePreview();
		}

		void DetailedPolygonSymbolControl::UpdateGradientPatternControls(IGradientPattern ^pattern)
		{
			cmbPatternType->SelectedItem = "Gradient";
			cmbGradientType->SelectedItem = pattern->GradientType.ToString();
			sliderGradient->MinimumColor = pattern->Colors[0];
			sliderGradient->MaximumColor = pattern->Colors[pattern->Colors->Length - 1];
			angGradientAngle->Angle = safe_cast<int>(pattern->Angle);
		}

		void DetailedPolygonSymbolControl::UpdatePicturePatternControls(IPicturePattern ^pattern)
		{
			cmbPatternType->SelectedItem = "Picture";
			txtImage->Text = System::IO::Path::GetFileName(pattern->PictureFilename);
			cmbTileMode->SelectedItem = pattern->WrapMode.ToString();
			angTileAngle->Angle = safe_cast<int>(pattern->Angle);
			dbxScaleX->Value = pattern->Scale.X;
			dbxScaleY->Value = pattern->Scale.Y;

		}

		void DetailedPolygonSymbolControl::UpdateSimplePatternControls(ISimplePattern ^pattern)
		{
			cmbPatternType->SelectedItem = "Simple";
			cbColorSimple->Color = pattern->FillColor;
			sldOpacitySimple->Value = pattern->Opacity;
			sldOpacitySimple->MaximumColor = pattern->FillColor.ToOpaque();
		}

		void DetailedPolygonSymbolControl::UpdateHatchPatternControls(IHatchPattern ^pattern)
		{
			cmbPatternType->SelectedItem = "Hatch";
			cmbHatchStyle->SelectedItem = pattern->HatchStyle;
			hatchForeColor->Color = pattern->ForeColor;
			hatchForeOpacity->Value = pattern->ForeColorOpacity;
			hatchBackColor->Color = pattern->BackColor;
			hatchBackOpacity->Value = pattern->BackColorOpacity;
		}

		void DetailedPolygonSymbolControl::UpdatePreview(Graphics ^g)
		{
			g->Clear(Color::White);

			_symbolizer->Draw(g, gcnew Rectangle(5, 5, lblPreview->Width - 10, lblPreview->Height - 10));
		}

		void DetailedPolygonSymbolControl::UpdatePreview()
		{
			ccPatterns->Refresh();
			Graphics ^g = lblPreview->CreateGraphics();
			UpdatePreview(g);
			delete g;
		}

		void DetailedPolygonSymbolControl::ccPatterns_AddClicked(Object ^sender, EventArgs ^e)
		{
			String ^patternType = safe_cast<String^>(cmbPatternType->SelectedItem);
//C# TO C++ CONVERTER NOTE: The following 'switch' operated on a string variable and was converted to C++ 'if-else' logic:
//			switch (patternType)
//ORIGINAL LINE: case "Simple":
			if (patternType == "Simple")
			{
					ccPatterns->Patterns->Insert(0, gcnew SimplePattern());
			}
//ORIGINAL LINE: case "Picture":
			else if (patternType == "Picture")
			{
					ccPatterns->Patterns->Insert(0, gcnew PicturePattern());
			}
//ORIGINAL LINE: case "Gradient":
			else if (patternType == "Gradient")
			{
					ccPatterns->Patterns->Insert(0, gcnew GradientPattern());
			}
			ccPatterns->RefreshList();
			ccPatterns->SelectedPattern = ccPatterns->Patterns[0];
			UpdatePreview();
		}

		void DetailedPolygonSymbolControl::ccPatterns_SelectedItemChanged(Object ^sender, EventArgs ^e)
		{
			if (ccPatterns->SelectedPattern != nullptr)
			{
				UpdatePatternControls();
			}
			UpdatePreview();
		}

		void DetailedPolygonSymbolControl::cmbScaleMode_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			_symbolizer->ScaleMode = Global::ParseEnum<ScaleModes^>(cmbScaleMode->SelectedItem.ToString());
		}

		void DetailedPolygonSymbolControl::chkSmoothing_CheckedChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			_symbolizer->Smoothing = chkSmoothing->Checked;
			UpdatePreview();
		}

		void DetailedPolygonSymbolControl::cmbUnits_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			if (_disableUnitWarning)
			{
				return;
			}
			if (cmbUnits->SelectedItem.ToString() == "World" && _symbolizer->ScaleMode != ScaleModes::Geographic)
			{
				if (MessageBox::Show("Chosing this option will force the drawing to use a Geographic ScaleMode.  Do you wish to continue?", "Change Scale Mode?", MessageBoxButtons::YesNo) == DialogResult::No)
				{
					cmbUnits->SelectedItem = _symbolizer->Units.ToString();
					return;
				}
				_symbolizer->ScaleMode = ScaleModes::Geographic;
			}
			if (cmbUnits->SelectedItem.ToString() != "World" && _symbolizer->ScaleMode == ScaleModes::Geographic)
			{
				if (MessageBox::Show("Chosing this option will force the drawing to use a Symbolic scalemode.  Do you wish to continue?", "Change Scale Mode?", MessageBoxButtons::YesNo) == DialogResult::No)
				{
					cmbUnits->SelectedItem = _symbolizer->Units.ToString();
					return;
				}
				_symbolizer->ScaleMode = ScaleModes::Symbolic;
			}
			GraphicsUnit ^destination = safe_cast<GraphicsUnit^>(Enum::Parse(GraphicsUnit::typeid, cmbUnits->SelectedItem.ToString()));

			GraphicsUnit ^source = _symbolizer->Units;
			if (source == GraphicsUnit::Inch && destination == GraphicsUnit::Millimeter)
			{
			}
			if (source == GraphicsUnit::Millimeter && destination == GraphicsUnit::Inch)
			{
			}

			UpdatePatternControls();
		}

		void DetailedPolygonSymbolControl::cbColorSimple_ColorChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			ISimplePattern ^sp = dynamic_cast<ISimplePattern^>(ccPatterns->SelectedPattern);
			if (sp != nullptr)
			{
				sp->FillColor = cbColorSimple->Color;
			}
			sldOpacitySimple->MaximumColor = cbColorSimple->Color->ToOpaque();
			UpdatePreview();
		}

		void DetailedPolygonSymbolControl::sldOpacitySimple_ValueChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			ISimplePattern ^sp = dynamic_cast<ISimplePattern^>(ccPatterns->SelectedPattern);
			if (sp != nullptr)
			{
				sp->Opacity = safe_cast<float>(sldOpacitySimple->Value);
				_ignoreChanges = true;
				cbColorSimple->Color = sp->FillColor;
				_ignoreChanges = false;
			}
			UpdatePreview();
		}

		void DetailedPolygonSymbolControl::btnAddToCustom_Click(Object ^sender, EventArgs ^e)
		{
			OnAddToCustomSymbols();
		}

		void DetailedPolygonSymbolControl::cmbPatternType_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
			if (safe_cast<String^>(cmbPatternType->SelectedItem) == "Simple")
			{
				if (tabPatternProperties->TabPages->Contains(tabPicture))
				{
					tabPatternProperties->TabPages->Remove(tabPicture);
				}
				if (tabPatternProperties->TabPages->Contains(tabGradient))
				{
					tabPatternProperties->TabPages->Remove(tabGradient);
				}
				if (tabPatternProperties->TabPages->Contains(tabHatch))
				{
					tabPatternProperties->TabPages->Remove(tabHatch);
				}
				if (tabPatternProperties->TabPages->Contains(tabSimple) == false)
				{
					tabPatternProperties->TabPages->Add(tabSimple);
					tabPatternProperties->SelectedTab = tabSimple;
				}
			}
			if (safe_cast<String^>(cmbPatternType->SelectedItem) == "Picture")
			{
				if (tabPatternProperties->TabPages->Contains(tabSimple))
				{
					tabPatternProperties->TabPages->Remove(tabSimple);
				}
				if (tabPatternProperties->TabPages->Contains(tabGradient))
				{
					tabPatternProperties->TabPages->Remove(tabGradient);
				}
				if (tabPatternProperties->TabPages->Contains(tabHatch))
				{
					tabPatternProperties->TabPages->Remove(tabHatch);
				}
				if (tabPatternProperties->TabPages->Contains(tabPicture) == false)
				{
					tabPatternProperties->TabPages->Add(tabPicture);
					tabPatternProperties->SelectedTab = tabPicture;
				}
			}
			if (safe_cast<String^>(cmbPatternType->SelectedItem) == "Gradient")
			{
				if (tabPatternProperties->TabPages->Contains(tabSimple))
				{
					tabPatternProperties->TabPages->Remove(tabSimple);
				}
				if (tabPatternProperties->TabPages->Contains(tabPicture))
				{
					tabPatternProperties->TabPages->Remove(tabPicture);
				}
				if (tabPatternProperties->TabPages->Contains(tabHatch))
				{
					tabPatternProperties->TabPages->Remove(tabHatch);
				}
				if (tabPatternProperties->TabPages->Contains(tabGradient) == false)
				{
					tabPatternProperties->TabPages->Add(tabGradient);
					tabPatternProperties->SelectedTab = tabGradient;
				}
			}
			if (safe_cast<String^>(cmbPatternType->SelectedItem) == "Hatch")
			{
				if (tabPatternProperties->TabPages->Contains(tabSimple))
				{
					tabPatternProperties->TabPages->Remove(tabSimple);
				}
				if (tabPatternProperties->TabPages->Contains(tabPicture))
				{
					tabPatternProperties->TabPages->Remove(tabPicture);
				}
				if (tabPatternProperties->TabPages->Contains(tabGradient))
				{
					tabPatternProperties->TabPages->Remove(tabGradient);
				}
				if (tabPatternProperties->TabPages->Contains(tabHatch) == false)
				{
					tabPatternProperties->TabPages->Add(tabHatch);
					tabPatternProperties->SelectedTab = tabHatch;
				}
			}
			if (_ignoreChanges)
			{
				return;
			}
			int index = ccPatterns->Patterns->IndexOf(ccPatterns->SelectedPattern);
			if (index == -1)
			{
				return;
			}
			IPattern ^oldPattern = ccPatterns->SelectedPattern;
			if (safe_cast<String^>(cmbPatternType->SelectedItem) == "Simple")
			{
				SimplePattern ^sp = gcnew SimplePattern();
				if (oldPattern != nullptr)
				{
					sp->CopyOutline(oldPattern);
				}
				ccPatterns->Patterns[index] = sp;
				ccPatterns->RefreshList();
				ccPatterns->SelectedPattern = sp;
				UpdateSimplePatternControls(sp);
			}
			if (safe_cast<String^>(cmbPatternType->SelectedItem) == "Picture")
			{
				PicturePattern ^pp = gcnew PicturePattern();
				if (oldPattern != nullptr)
				{
					pp->CopyOutline(oldPattern);
				}
				ccPatterns->Patterns[index] = pp;
				ccPatterns->RefreshList();
				ccPatterns->SelectedPattern = pp;
				UpdatePicturePatternControls(pp);
			}
			if (safe_cast<String^>(cmbPatternType->SelectedItem) == "Gradient")
			{
				GradientPattern ^gp = gcnew GradientPattern();
				if (oldPattern != nullptr)
				{
					gp->CopyOutline(oldPattern);
				}
				ccPatterns->Patterns[index] = gp;
				ccPatterns->RefreshList();
				ccPatterns->SelectedPattern = gp;
				UpdateGradientPatternControls(gp);
			}
			if (safe_cast<String^>(cmbPatternType->SelectedItem) == "Hatch")
			{
				HatchPattern ^hp = gcnew HatchPattern();
				if (oldPattern != nullptr)
				{
					hp->CopyOutline(oldPattern);
				}
				ccPatterns->Patterns[index] = hp;
				ccPatterns->RefreshList();
				ccPatterns->SelectedPattern = hp;
			}

		}

		void DetailedPolygonSymbolControl::btnLoadImage_Click(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			IPicturePattern ^pp = dynamic_cast<IPicturePattern^>(ccPatterns->SelectedPattern);
			if (pp != nullptr)
			{
				OpenFileDialog ^ofd = gcnew OpenFileDialog();
				ofd->Filter = pp->DialogFilter;
				if (ofd->ShowDialog() != DialogResult::OK)
				{
					return;
				}
				pp->Open(ofd->FileName);
				txtImage->Text = System::IO::Path::GetFileName(ofd->FileName);
			}
			UpdatePreview();
		}

		void DetailedPolygonSymbolControl::cmbTileMode_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			IPicturePattern ^pp = dynamic_cast<IPicturePattern^>(ccPatterns->SelectedPattern);
			if (pp != nullptr)
			{
				pp->WrapMode = Global::ParseEnum<WrapMode^>(safe_cast<String^>(cmbTileMode->SelectedItem));
			}
			UpdatePreview();
		}

		void DetailedPolygonSymbolControl::angTileAngle_AngleChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			IPicturePattern ^pp = dynamic_cast<IPicturePattern^>(ccPatterns->SelectedPattern);
			if (pp != nullptr)
			{
				pp->Angle = angTileAngle->Angle;
			}
			UpdatePreview();
		}

		void DetailedPolygonSymbolControl::dbxScaleX_TextChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			IPicturePattern ^pp = dynamic_cast<IPicturePattern^>(ccPatterns->SelectedPattern);
			if (pp != nullptr)
			{
				pp->Scale->X = dbxScaleX->Value;
			}
			UpdatePreview();
		}

		void DetailedPolygonSymbolControl::dbxScaleY_TextChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			IPicturePattern ^pp = dynamic_cast<IPicturePattern^>(ccPatterns->SelectedPattern);
			if (pp != nullptr)
			{
				pp->Scale->Y = dbxScaleY->Value;
			}
			UpdatePreview();
		}

		void DetailedPolygonSymbolControl::ocOutline_OutlineChanged(Object ^sender, EventArgs ^e)
		{
			UpdatePreview();
		}

		void DetailedPolygonSymbolControl::angGradientAngle_AngleChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			IGradientPattern ^gp = dynamic_cast<IGradientPattern^>(ccPatterns->SelectedPattern);
			if (gp != nullptr)
			{
				gp->Angle = angGradientAngle->Angle;
			}
			UpdatePreview();
		}

		void DetailedPolygonSymbolControl::cmbGradientType_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			IGradientPattern ^gp = dynamic_cast<IGradientPattern^>(ccPatterns->SelectedPattern);
			if (gp != nullptr)
			{
				gp->GradientType = Global::ParseEnum<GradientTypes^>(safe_cast<String^>(cmbGradientType->SelectedItem));
				if (gp->GradientType == GradientTypes::Linear)
				{
					lblStartColor->Text = "Start Color";
					lblEndColor->Text = "End Color";
				}
				else
				{
					lblStartColor->Text = "Surround Color";
					lblEndColor->Text = "Center Color";
				}
			}

			UpdatePreview();
		}

		void DetailedPolygonSymbolControl::sliderGradient_GradientChanging(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			IGradientPattern ^gp = dynamic_cast<IGradientPattern^>(ccPatterns->SelectedPattern);
			if (gp != nullptr)
			{
				gp->Colors = gcnew array<Color^> {sliderGradient->MinimumColor, sliderGradient->MinimumColor, sliderGradient->MaximumColor, sliderGradient->MaximumColor};
				gp->Positions = gcnew array<float> {0.0F, sliderGradient->StartValue, sliderGradient->EndValue, 1.0F};
			}
			UpdatePreview();
		}

		void DetailedPolygonSymbolControl::hatchForeColor_ColorChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			IHatchPattern ^hp = dynamic_cast<IHatchPattern^>(ccPatterns->SelectedPattern);
			if (hp != nullptr)
			{
				hp->ForeColor = hatchForeColor->Color;
			}
			UpdatePreview();
		}

		void DetailedPolygonSymbolControl::hatchBackColor_ColorChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			IHatchPattern ^hp = dynamic_cast<IHatchPattern^>(ccPatterns->SelectedPattern);
			if (hp != nullptr)
			{
				hp->BackColor = hatchBackColor->Color;
			}
			UpdatePreview();
		}

		void DetailedPolygonSymbolControl::hatchForeOpacity_ValueChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			IHatchPattern ^hp = dynamic_cast<IHatchPattern^>(ccPatterns->SelectedPattern);
			if (hp != nullptr)
			{
				hp->ForeColorOpacity = safe_cast<float>(hatchForeOpacity->Value);
			}
			UpdatePreview();
		}

		void DetailedPolygonSymbolControl::hatchBackOpacity_ValueChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			IHatchPattern ^hp = dynamic_cast<IHatchPattern^>(ccPatterns->SelectedPattern);
			if (hp != nullptr)
			{
				hp->BackColorOpacity = safe_cast<float>(hatchBackOpacity->Value);
			}
			UpdatePreview();
		}

		void DetailedPolygonSymbolControl::ccPatterns_Load(Object ^sender, EventArgs ^e)
		{
			Array ^hatchs = Enum::GetValues(HatchStyle::typeid);
			for each (Object ^style in hatchs)
			{
				cmbHatchStyle->Items->Add(style);
			}
		}

		void DetailedPolygonSymbolControl::cmbHatchStyle_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			IHatchPattern ^hp = dynamic_cast<IHatchPattern^>(ccPatterns->SelectedPattern);
			if (hp != nullptr)
			{
				hp->HatchStyle = safe_cast<HatchStyle^>(cmbHatchStyle->SelectedItem);
			}
			UpdatePreview();
		}
	}
}
