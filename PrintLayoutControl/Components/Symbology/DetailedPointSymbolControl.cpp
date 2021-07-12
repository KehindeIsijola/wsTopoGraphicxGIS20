#include "DetailedPointSymbolControl.h"
#include "../DoubleBox.h"
#include "../CollectionControls/SymbolCollectionControl.h"
#include "../ColorControls/ColorButton.h"
#include "../RampSlider.h"
#include "../CharacterControl.h"
#include "../TopoGraphicxGIS.Components.FontFamilyControl.h"
#include "../Angles/AngleControl.h"
#include "../SymbolSizeChooser/TopoGraphicxGIS.Components.SizeControl.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Components;
using namespace System::Drawing::Drawing2D;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		void DetailedPointSymbolControl::InitializeComponent()
		{
			this->btnAddToCustom = gcnew System::Windows::Forms::Button();
			this->groupBox1 = gcnew System::Windows::Forms::GroupBox();
			this->cmbUnits = gcnew System::Windows::Forms::ComboBox();
			this->lblUnits = gcnew System::Windows::Forms::Label();
			this->lblScaleMode = gcnew System::Windows::Forms::Label();
			this->cmbScaleMode = gcnew System::Windows::Forms::ComboBox();
			this->chkSmoothing = gcnew System::Windows::Forms::CheckBox();
			this->label3 = gcnew System::Windows::Forms::Label();
			this->lblPreview = gcnew System::Windows::Forms::Label();
			this->lblSymbolType = gcnew System::Windows::Forms::Label();
			this->cmbSymbolType = gcnew System::Windows::Forms::ComboBox();
			this->label10 = gcnew System::Windows::Forms::Label();
			this->groupBox6 = gcnew System::Windows::Forms::GroupBox();
			this->doubleBox7 = gcnew TopoGraphicxGIS::Components::DoubleBox();
			this->doubleBox8 = gcnew TopoGraphicxGIS::Components::DoubleBox();
			this->groupBox7 = gcnew System::Windows::Forms::GroupBox();
			this->doubleBox10 = gcnew TopoGraphicxGIS::Components::DoubleBox();
			this->doubleBox11 = gcnew TopoGraphicxGIS::Components::DoubleBox();
			this->ccSymbols = gcnew TopoGraphicxGIS::Components::SymbolCollectionControl();
			this->doubleBox9 = gcnew TopoGraphicxGIS::Components::DoubleBox();
			this->tabPicture = gcnew System::Windows::Forms::TabPage();
			this->lblImageOpacity = gcnew System::Windows::Forms::Label();
			this->grpOutlinePicture = gcnew System::Windows::Forms::GroupBox();
			this->cbOutlineColorPicture = gcnew TopoGraphicxGIS::Components::ColorButton();
			this->sldOutlineOpacityPicture = gcnew TopoGraphicxGIS::Components::RampSlider();
			this->lblOutlineColorPicture = gcnew System::Windows::Forms::Label();
			this->dbxOutlineWidthPicture = gcnew TopoGraphicxGIS::Components::DoubleBox();
			this->chkUseOutlinePicture = gcnew System::Windows::Forms::CheckBox();
			this->btnBrowseImage = gcnew System::Windows::Forms::Button();
			this->txtImageFilename = gcnew System::Windows::Forms::TextBox();
			this->lblImage = gcnew System::Windows::Forms::Label();
			this->sldImageOpacity = gcnew TopoGraphicxGIS::Components::RampSlider();
			this->tabCharacter = gcnew System::Windows::Forms::TabPage();
			this->lblColorCharacter = gcnew System::Windows::Forms::Label();
			this->txtUnicode = gcnew System::Windows::Forms::TextBox();
			this->lblUnicode = gcnew System::Windows::Forms::Label();
			this->lblFontFamily = gcnew System::Windows::Forms::Label();
			this->cbColorCharacter = gcnew TopoGraphicxGIS::Components::ColorButton();
			this->sldOpacityCharacter = gcnew TopoGraphicxGIS::Components::RampSlider();
			this->charCharacter = gcnew TopoGraphicxGIS::Components::CharacterControl();
			this->cmbFontFamilly = gcnew TopoGraphicxGIS::Components::FontFamilyControl();
			this->tabSimple = gcnew System::Windows::Forms::TabPage();
			this->groupBox2 = gcnew System::Windows::Forms::GroupBox();
			this->cbOutlineColor = gcnew TopoGraphicxGIS::Components::ColorButton();
			this->sldOutlineOpacity = gcnew TopoGraphicxGIS::Components::RampSlider();
			this->lblOutlineColor = gcnew System::Windows::Forms::Label();
			this->dbxOutlineWidth = gcnew TopoGraphicxGIS::Components::DoubleBox();
			this->chkUseOutline = gcnew System::Windows::Forms::CheckBox();
			this->cmbPointShape = gcnew System::Windows::Forms::ComboBox();
			this->label2 = gcnew System::Windows::Forms::Label();
			this->lblColorSimple = gcnew System::Windows::Forms::Label();
			this->cbColorSimple = gcnew TopoGraphicxGIS::Components::ColorButton();
			this->sldOpacitySimple = gcnew TopoGraphicxGIS::Components::RampSlider();
			this->grpPlacement = gcnew System::Windows::Forms::GroupBox();
			this->grpOffset = gcnew System::Windows::Forms::GroupBox();
			this->dbxOffsetX = gcnew TopoGraphicxGIS::Components::DoubleBox();
			this->dbxOffsetY = gcnew TopoGraphicxGIS::Components::DoubleBox();
			this->angleControl = gcnew TopoGraphicxGIS::Components::AngleControl();
			this->sizeControl = gcnew TopoGraphicxGIS::Components::SizeControl();
			this->tabSymbolProperties = gcnew System::Windows::Forms::TabControl();
			this->groupBox1->SuspendLayout();
			this->groupBox6->SuspendLayout();
			this->groupBox7->SuspendLayout();
			this->tabPicture->SuspendLayout();
			this->grpOutlinePicture->SuspendLayout();
			this->tabCharacter->SuspendLayout();
			this->tabSimple->SuspendLayout();
			this->groupBox2->SuspendLayout();
			this->grpPlacement->SuspendLayout();
			this->grpOffset->SuspendLayout();
			this->tabSymbolProperties->SuspendLayout();
			this->SuspendLayout();
			// 
			// btnAddToCustom
			// 
			this->btnAddToCustom->Location = gcnew System::Drawing::Point(417, 130);
			this->btnAddToCustom->Name = "btnAddToCustom";
			this->btnAddToCustom->Size = gcnew System::Drawing::Size(157, 23);
			this->btnAddToCustom->TabIndex = 7;
			this->btnAddToCustom->Text = "&Add to Custom Symbols";
			this->btnAddToCustom->UseVisualStyleBackColor = true;
			this->btnAddToCustom->Click += gcnew System::EventHandler(this, &DetailedPointSymbolControl::btnAddToCustom_Click);
			// 
			// groupBox1
			// 
			this->groupBox1->Controls->Add(this->cmbUnits);
			this->groupBox1->Controls->Add(this->lblUnits);
			this->groupBox1->Controls->Add(this->lblScaleMode);
			this->groupBox1->Controls->Add(this->cmbScaleMode);
			this->groupBox1->Controls->Add(this->chkSmoothing);
			this->groupBox1->Location = gcnew System::Drawing::Point(111, 3);
			this->groupBox1->Name = "groupBox1";
			this->groupBox1->Size = gcnew System::Drawing::Size(255, 86);
			this->groupBox1->TabIndex = 1;
			this->groupBox1->TabStop = false;
			this->groupBox1->Text = "Symbolizer Characteristics";
			// 
			// cmbUnits
			// 
			this->cmbUnits->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles^>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->cmbUnits->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbUnits->FormattingEnabled = true;
			this->cmbUnits->Items->AddRange(gcnew array<System::Object^>(7) {"Display", "Document", "Inch", "Millimeter", "Pixel", "Point", "World"});
			this->cmbUnits->Location = gcnew System::Drawing::Point(152, 51);
			this->cmbUnits->Name = "cmbUnits";
			this->cmbUnits->Size = gcnew System::Drawing::Size(97, 21);
			this->cmbUnits->TabIndex = 4;
			this->cmbUnits->SelectedIndexChanged += gcnew System::EventHandler(this, &DetailedPointSymbolControl::cmbUnits_SelectedIndexChanged);
			// 
			// lblUnits
			// 
			this->lblUnits->AutoSize = true;
			this->lblUnits->Location = gcnew System::Drawing::Point(112, 54);
			this->lblUnits->Name = "lblUnits";
			this->lblUnits->Size = gcnew System::Drawing::Size(34, 13);
			this->lblUnits->TabIndex = 3;
			this->lblUnits->Text = "&Units:";
			// 
			// lblScaleMode
			// 
			this->lblScaleMode->AutoSize = true;
			this->lblScaleMode->Location = gcnew System::Drawing::Point(14, 28);
			this->lblScaleMode->Name = "lblScaleMode";
			this->lblScaleMode->Size = gcnew System::Drawing::Size(67, 13);
			this->lblScaleMode->TabIndex = 0;
			this->lblScaleMode->Text = "&Scale Mode:";
			// 
			// cmbScaleMode
			// 
			this->cmbScaleMode->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles^>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->cmbScaleMode->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbScaleMode->FormattingEnabled = true;
			this->cmbScaleMode->Items->AddRange(gcnew array<System::Object^>(3) {"Simple", "Symbolic", "Geographic"});
			this->cmbScaleMode->Location = gcnew System::Drawing::Point(87, 24);
			this->cmbScaleMode->Name = "cmbScaleMode";
			this->cmbScaleMode->Size = gcnew System::Drawing::Size(162, 21);
			this->cmbScaleMode->TabIndex = 1;
			this->cmbScaleMode->SelectedIndexChanged += gcnew System::EventHandler(this, &DetailedPointSymbolControl::cmbScaleMode_SelectedIndexChanged);
			// 
			// chkSmoothing
			// 
			this->chkSmoothing->AutoSize = true;
			this->chkSmoothing->Location = gcnew System::Drawing::Point(16, 53);
			this->chkSmoothing->Name = "chkSmoothing";
			this->chkSmoothing->Size = gcnew System::Drawing::Size(76, 17);
			this->chkSmoothing->TabIndex = 2;
			this->chkSmoothing->Text = "Sm&oothing";
			this->chkSmoothing->UseVisualStyleBackColor = true;
			this->chkSmoothing->CheckedChanged += gcnew System::EventHandler(this, &DetailedPointSymbolControl::chkSmoothing_CheckedChanged);
			// 
			// label3
			// 
			this->label3->AutoSize = true;
			this->label3->Location = gcnew System::Drawing::Point(389, 3);
			this->label3->Name = "label3";
			this->label3->Size = gcnew System::Drawing::Size(48, 13);
			this->label3->TabIndex = 2;
			this->label3->Text = "Preview:";
			// 
			// lblPreview
			// 
			this->lblPreview->BackColor = System::Drawing::Color::White;
			this->lblPreview->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;
			this->lblPreview->Location = gcnew System::Drawing::Point(417, 26);
			this->lblPreview->Name = "lblPreview";
			this->lblPreview->Size = gcnew System::Drawing::Size(156, 95);
			this->lblPreview->TabIndex = 4;
			// 
			// lblSymbolType
			// 
			this->lblSymbolType->AutoSize = true;
			this->lblSymbolType->Location = gcnew System::Drawing::Point(111, 106);
			this->lblSymbolType->Name = "lblSymbolType";
			this->lblSymbolType->Size = gcnew System::Drawing::Size(71, 13);
			this->lblSymbolType->TabIndex = 3;
			this->lblSymbolType->Text = "Symbol &Type:";
			// 
			// cmbSymbolType
			// 
			this->cmbSymbolType->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbSymbolType->FormattingEnabled = true;
			this->cmbSymbolType->Items->AddRange(gcnew array<System::Object^>(3) {"Simple", "Character", "Picture"});
			this->cmbSymbolType->Location = gcnew System::Drawing::Point(198, 103);
			this->cmbSymbolType->Name = "cmbSymbolType";
			this->cmbSymbolType->Size = gcnew System::Drawing::Size(162, 21);
			this->cmbSymbolType->TabIndex = 5;
			this->cmbSymbolType->SelectedIndexChanged += gcnew System::EventHandler(this, &DetailedPointSymbolControl::cmbSymbolType_SelectedIndexChanged);
			// 
			// label10
			// 
			this->label10->AutoSize = true;
			this->label10->Location = gcnew System::Drawing::Point(146, 209);
			this->label10->Name = "label10";
			this->label10->Size = gcnew System::Drawing::Size(47, 13);
			this->label10->TabIndex = 39;
			this->label10->Text = "Degrees";
			// 
			// groupBox6
			// 
			this->groupBox6->Controls->Add(this->doubleBox7);
			this->groupBox6->Controls->Add(this->doubleBox8);
			this->groupBox6->Location = gcnew System::Drawing::Point(11, 19);
			this->groupBox6->Name = "groupBox6";
			this->groupBox6->Size = gcnew System::Drawing::Size(187, 89);
			this->groupBox6->TabIndex = 38;
			this->groupBox6->TabStop = false;
			this->groupBox6->Text = "Size";
			// 
			// doubleBox7
			// 
			this->doubleBox7->BackColorInvalid = System::Drawing::Color::Salmon;
			this->doubleBox7->BackColorRegular = System::Drawing::Color::Empty;
			this->doubleBox7->Caption = "Width:";
			this->doubleBox7->InvalidHelp = "The value entered could not be correctly parsed into a valid double precision flo" +
				"ating point value.";
			this->doubleBox7->IsValid = true;
			this->doubleBox7->Location = gcnew System::Drawing::Point(6, 14);
			this->doubleBox7->Name = "doubleBox7";
			this->doubleBox7->NumberFormat = nullptr;
			this->doubleBox7->RegularHelp = "Enter a double precision floating point value.";
			this->doubleBox7->Size = gcnew System::Drawing::Size(175, 27);
			this->doubleBox7->TabIndex = 4;
			this->doubleBox7->Value = 0;
			// 
			// doubleBox8
			// 
			this->doubleBox8->BackColorInvalid = System::Drawing::Color::Salmon;
			this->doubleBox8->BackColorRegular = System::Drawing::Color::Empty;
			this->doubleBox8->Caption = "Height:";
			this->doubleBox8->InvalidHelp = "The value entered could not be correctly parsed into a valid double precision flo" +
				"ating point value.";
			this->doubleBox8->IsValid = true;
			this->doubleBox8->Location = gcnew System::Drawing::Point(6, 47);
			this->doubleBox8->Name = "doubleBox8";
			this->doubleBox8->NumberFormat = nullptr;
			this->doubleBox8->RegularHelp = "Enter a double precision floating point value.";
			this->doubleBox8->Size = gcnew System::Drawing::Size(175, 27);
			this->doubleBox8->TabIndex = 3;
			this->doubleBox8->Value = 0;
			// 
			// groupBox7
			// 
			this->groupBox7->Controls->Add(this->doubleBox10);
			this->groupBox7->Controls->Add(this->doubleBox11);
			this->groupBox7->Location = gcnew System::Drawing::Point(11, 114);
			this->groupBox7->Name = "groupBox7";
			this->groupBox7->Size = gcnew System::Drawing::Size(187, 86);
			this->groupBox7->TabIndex = 37;
			this->groupBox7->TabStop = false;
			this->groupBox7->Text = "Offset";
			// 
			// doubleBox10
			// 
			this->doubleBox10->BackColorInvalid = System::Drawing::Color::Salmon;
			this->doubleBox10->BackColorRegular = System::Drawing::Color::Empty;
			this->doubleBox10->Caption = "X:";
			this->doubleBox10->InvalidHelp = "The value entered could not be correctly parsed into a valid double precision flo" +
				"ating point value.";
			this->doubleBox10->IsValid = true;
			this->doubleBox10->Location = gcnew System::Drawing::Point(6, 19);
			this->doubleBox10->Name = "doubleBox10";
			this->doubleBox10->NumberFormat = nullptr;
			this->doubleBox10->RegularHelp = "Enter a double precision floating point value.";
			this->doubleBox10->Size = gcnew System::Drawing::Size(175, 27);
			this->doubleBox10->TabIndex = 2;
			this->doubleBox10->Value = 0;
			// 
			// doubleBox11
			// 
			this->doubleBox11->BackColorInvalid = System::Drawing::Color::Salmon;
			this->doubleBox11->BackColorRegular = System::Drawing::Color::Empty;
			this->doubleBox11->Caption = "Y:";
			this->doubleBox11->InvalidHelp = "The value entered could not be correctly parsed into a valid double precision flo" +
				"ating point value.";
			this->doubleBox11->IsValid = true;
			this->doubleBox11->Location = gcnew System::Drawing::Point(6, 53);
			this->doubleBox11->Name = "doubleBox11";
			this->doubleBox11->NumberFormat = nullptr;
			this->doubleBox11->RegularHelp = "Enter a double precision floating point value.";
			this->doubleBox11->Size = gcnew System::Drawing::Size(175, 27);
			this->doubleBox11->TabIndex = 1;
			this->doubleBox11->Value = 0;
			// 
			// ccSymbols
			// 
			this->ccSymbols->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles^>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom) | System::Windows::Forms::AnchorStyles::Left)));
			this->ccSymbols->ItemHeight = 40;
			this->ccSymbols->Location = gcnew System::Drawing::Point(3, 3);
			this->ccSymbols->Name = "ccSymbols";
			this->ccSymbols->ScaleMode = TopoGraphicxGIS::Drawing::ScaleModes::Simple;
			this->ccSymbols->Size = gcnew System::Drawing::Size(102, 438);
			this->ccSymbols->TabIndex = 0;
			// 
			// doubleBox9
			// 
			this->doubleBox9->BackColorInvalid = System::Drawing::Color::Salmon;
			this->doubleBox9->BackColorRegular = System::Drawing::Color::Empty;
			this->doubleBox9->Caption = "Angle:";
			this->doubleBox9->InvalidHelp = "The value entered could not be correctly parsed into a valid double precision flo" +
				"ating point value.";
			this->doubleBox9->IsValid = true;
			this->doubleBox9->Location = gcnew System::Drawing::Point(11, 209);
			this->doubleBox9->Name = "doubleBox9";
			this->doubleBox9->NumberFormat = nullptr;
			this->doubleBox9->RegularHelp = "Enter a double precision floating point value.";
			this->doubleBox9->Size = gcnew System::Drawing::Size(127, 27);
			this->doubleBox9->TabIndex = 36;
			this->doubleBox9->Value = 0;
			// 
			// tabPicture
			// 
			this->tabPicture->Controls->Add(this->lblImageOpacity);
			this->tabPicture->Controls->Add(this->grpOutlinePicture);
			this->tabPicture->Controls->Add(this->btnBrowseImage);
			this->tabPicture->Controls->Add(this->txtImageFilename);
			this->tabPicture->Controls->Add(this->lblImage);
			this->tabPicture->Controls->Add(this->sldImageOpacity);
			this->tabPicture->Location = gcnew System::Drawing::Point(4, 22);
			this->tabPicture->Name = "tabPicture";
			this->tabPicture->Padding = gcnew System::Windows::Forms::Padding(3);
			this->tabPicture->Size = gcnew System::Drawing::Size(247, 285);
			this->tabPicture->TabIndex = 2;
			this->tabPicture->Text = "Picture";
			this->tabPicture->UseVisualStyleBackColor = true;
			// 
			// lblImageOpacity
			// 
			this->lblImageOpacity->AutoSize = true;
			this->lblImageOpacity->Location = gcnew System::Drawing::Point(34, 69);
			this->lblImageOpacity->Name = "lblImageOpacity";
			this->lblImageOpacity->Size = gcnew System::Drawing::Size(78, 13);
			this->lblImageOpacity->TabIndex = 3;
			this->lblImageOpacity->Text = "Image &Opacity:";
			// 
			// grpOutlinePicture
			// 
			this->grpOutlinePicture->Controls->Add(this->cbOutlineColorPicture);
			this->grpOutlinePicture->Controls->Add(this->sldOutlineOpacityPicture);
			this->grpOutlinePicture->Controls->Add(this->lblOutlineColorPicture);
			this->grpOutlinePicture->Controls->Add(this->dbxOutlineWidthPicture);
			this->grpOutlinePicture->Controls->Add(this->chkUseOutlinePicture);
			this->grpOutlinePicture->Location = gcnew System::Drawing::Point(19, 125);
			this->grpOutlinePicture->Name = "grpOutlinePicture";
			this->grpOutlinePicture->Size = gcnew System::Drawing::Size(202, 145);
			this->grpOutlinePicture->TabIndex = 5;
			this->grpOutlinePicture->TabStop = false;
			this->grpOutlinePicture->Text = "Outline";
			// 
			// cbOutlineColorPicture
			// 
			this->cbOutlineColorPicture->BevelRadius = 4;
			this->cbOutlineColorPicture->Color = System::Drawing::Color::Blue;
			this->cbOutlineColorPicture->LaunchDialogOnClick = true;
			this->cbOutlineColorPicture->Location = gcnew System::Drawing::Point(32, 100);
			this->cbOutlineColorPicture->Name = "cbOutlineColorPicture";
			this->cbOutlineColorPicture->RoundingRadius = 10;
			this->cbOutlineColorPicture->Size = gcnew System::Drawing::Size(47, 36);
			this->cbOutlineColorPicture->TabIndex = 3;
			this->cbOutlineColorPicture->Text = "colorButton1";
			this->cbOutlineColorPicture->ColorChanged += gcnew System::EventHandler(this, &DetailedPointSymbolControl::cbOutlineColorPicture_ColorChanged);
			// 
			// sldOutlineOpacityPicture
			// 
			this->sldOutlineOpacityPicture->ColorButton = nullptr;
			this->sldOutlineOpacityPicture->FlipRamp = false;
			this->sldOutlineOpacityPicture->FlipText = false;
			this->sldOutlineOpacityPicture->InvertRamp = false;
			this->sldOutlineOpacityPicture->Location = gcnew System::Drawing::Point(93, 91);
			this->sldOutlineOpacityPicture->Maximum = 1;
			this->sldOutlineOpacityPicture->MaximumColor = System::Drawing::Color::CornflowerBlue;
			this->sldOutlineOpacityPicture->Minimum = 0;
			this->sldOutlineOpacityPicture->MinimumColor = System::Drawing::Color::FromArgb((safe_cast<int>((safe_cast<System::Byte>(0)))), (safe_cast<int>((safe_cast<System::Byte>(0)))), (safe_cast<int>((safe_cast<System::Byte>(128)))), (safe_cast<int>((safe_cast<System::Byte>(0)))));
			this->sldOutlineOpacityPicture->Name = "sldOutlineOpacityPicture";
			this->sldOutlineOpacityPicture->NumberFormat = nullptr;
			this->sldOutlineOpacityPicture->Orientation = System::Windows::Forms::Orientation::Horizontal;
			this->sldOutlineOpacityPicture->RampRadius = 8.0F;
			this->sldOutlineOpacityPicture->RampText = "Opacity";
			this->sldOutlineOpacityPicture->RampTextAlignment = System::Drawing::ContentAlignment::BottomCenter;
			this->sldOutlineOpacityPicture->RampTextBehindRamp = true;
			this->sldOutlineOpacityPicture->RampTextColor = System::Drawing::Color::Black;
			this->sldOutlineOpacityPicture->RampTextFont = gcnew System::Drawing::Font("Microsoft Sans Serif", 12.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->sldOutlineOpacityPicture->ShowMaximum = true;
			this->sldOutlineOpacityPicture->ShowMinimum = true;
			this->sldOutlineOpacityPicture->ShowTicks = true;
			this->sldOutlineOpacityPicture->ShowValue = false;
			this->sldOutlineOpacityPicture->Size = gcnew System::Drawing::Size(81, 45);
			this->sldOutlineOpacityPicture->SliderColor = System::Drawing::Color::Blue;
			this->sldOutlineOpacityPicture->SliderRadius = 4.0F;
			this->sldOutlineOpacityPicture->TabIndex = 4;
			this->sldOutlineOpacityPicture->Text = "rampSlider1";
			this->sldOutlineOpacityPicture->TickColor = System::Drawing::Color::DarkGray;
			this->sldOutlineOpacityPicture->TickSpacing = 5.0F;
			this->sldOutlineOpacityPicture->Value = 0;
			this->sldOutlineOpacityPicture->ValueChanged += gcnew System::EventHandler(this, &DetailedPointSymbolControl::sldOutlineOpacityPicture_ValueChanged);
			// 
			// lblOutlineColorPicture
			// 
			this->lblOutlineColorPicture->AutoSize = true;
			this->lblOutlineColorPicture->Location = gcnew System::Drawing::Point(9, 72);
			this->lblOutlineColorPicture->Name = "lblOutlineColorPicture";
			this->lblOutlineColorPicture->Size = gcnew System::Drawing::Size(70, 13);
			this->lblOutlineColorPicture->TabIndex = 2;
			this->lblOutlineColorPicture->Text = "Outline Color:";
			// 
			// dbxOutlineWidthPicture
			// 
			this->dbxOutlineWidthPicture->BackColorInvalid = System::Drawing::Color::Salmon;
			this->dbxOutlineWidthPicture->BackColorRegular = System::Drawing::Color::Empty;
			this->dbxOutlineWidthPicture->Caption = "Outline &Width:";
			this->dbxOutlineWidthPicture->InvalidHelp = "The value entered could not be correctly parsed into a valid double precision flo" +
				"ating point value.";
			this->dbxOutlineWidthPicture->IsValid = true;
			this->dbxOutlineWidthPicture->Location = gcnew System::Drawing::Point(6, 42);
			this->dbxOutlineWidthPicture->Name = "dbxOutlineWidthPicture";
			this->dbxOutlineWidthPicture->NumberFormat = nullptr;
			this->dbxOutlineWidthPicture->RegularHelp = "Enter a double precision floating point value.";
			this->dbxOutlineWidthPicture->Size = gcnew System::Drawing::Size(177, 27);
			this->dbxOutlineWidthPicture->TabIndex = 1;
			this->dbxOutlineWidthPicture->Value = 0;
			this->dbxOutlineWidthPicture->TextChanged += gcnew System::EventHandler(this, &DetailedPointSymbolControl::dbxOutlineWidthPicture_TextChanged);
			// 
			// chkUseOutlinePicture
			// 
			this->chkUseOutlinePicture->AutoSize = true;
			this->chkUseOutlinePicture->Location = gcnew System::Drawing::Point(9, 19);
			this->chkUseOutlinePicture->Name = "chkUseOutlinePicture";
			this->chkUseOutlinePicture->Size = gcnew System::Drawing::Size(81, 17);
			this->chkUseOutlinePicture->TabIndex = 0;
			this->chkUseOutlinePicture->Text = "&Use Outline";
			this->chkUseOutlinePicture->UseVisualStyleBackColor = true;
			this->chkUseOutlinePicture->CheckedChanged += gcnew System::EventHandler(this, &DetailedPointSymbolControl::chkUseOutlinePicture_CheckedChanged);
			// 
			// btnBrowseImage
			// 
			this->btnBrowseImage->Location = gcnew System::Drawing::Point(199, 22);
			this->btnBrowseImage->Name = "btnBrowseImage";
			this->btnBrowseImage->Size = gcnew System::Drawing::Size(32, 25);
			this->btnBrowseImage->TabIndex = 2;
			this->btnBrowseImage->Text = "...";
			this->btnBrowseImage->UseVisualStyleBackColor = true;
			this->btnBrowseImage->Click += gcnew System::EventHandler(this, &DetailedPointSymbolControl::btnBrowseImage_Click);
			// 
			// txtImageFilename
			// 
			this->txtImageFilename->Location = gcnew System::Drawing::Point(16, 25);
			this->txtImageFilename->Name = "txtImageFilename";
			this->txtImageFilename->Size = gcnew System::Drawing::Size(181, 20);
			this->txtImageFilename->TabIndex = 1;
			// 
			// lblImage
			// 
			this->lblImage->AutoSize = true;
			this->lblImage->Location = gcnew System::Drawing::Point(16, 9);
			this->lblImage->Name = "lblImage";
			this->lblImage->Size = gcnew System::Drawing::Size(39, 13);
			this->lblImage->TabIndex = 0;
			this->lblImage->Text = "&Image:";
			// 
			// sldImageOpacity
			// 
			this->sldImageOpacity->ColorButton = nullptr;
			this->sldImageOpacity->FlipRamp = false;
			this->sldImageOpacity->FlipText = false;
			this->sldImageOpacity->InvertRamp = false;
			this->sldImageOpacity->Location = gcnew System::Drawing::Point(121, 62);
			this->sldImageOpacity->Maximum = 1;
			this->sldImageOpacity->MaximumColor = System::Drawing::Color::CornflowerBlue;
			this->sldImageOpacity->Minimum = 0;
			this->sldImageOpacity->MinimumColor = System::Drawing::Color::FromArgb((safe_cast<int>((safe_cast<System::Byte>(0)))), (safe_cast<int>((safe_cast<System::Byte>(0)))), (safe_cast<int>((safe_cast<System::Byte>(128)))), (safe_cast<int>((safe_cast<System::Byte>(0)))));
			this->sldImageOpacity->Name = "sldImageOpacity";
			this->sldImageOpacity->NumberFormat = nullptr;
			this->sldImageOpacity->Orientation = System::Windows::Forms::Orientation::Horizontal;
			this->sldImageOpacity->RampRadius = 8.0F;
			this->sldImageOpacity->RampText = "Opacity";
			this->sldImageOpacity->RampTextAlignment = System::Drawing::ContentAlignment::BottomCenter;
			this->sldImageOpacity->RampTextBehindRamp = true;
			this->sldImageOpacity->RampTextColor = System::Drawing::Color::Black;
			this->sldImageOpacity->RampTextFont = gcnew System::Drawing::Font("Microsoft Sans Serif", 12.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->sldImageOpacity->ShowMaximum = true;
			this->sldImageOpacity->ShowMinimum = true;
			this->sldImageOpacity->ShowTicks = true;
			this->sldImageOpacity->ShowValue = false;
			this->sldImageOpacity->Size = gcnew System::Drawing::Size(81, 45);
			this->sldImageOpacity->SliderColor = System::Drawing::Color::Blue;
			this->sldImageOpacity->SliderRadius = 4.0F;
			this->sldImageOpacity->TabIndex = 4;
			this->sldImageOpacity->Text = "rampSlider1";
			this->sldImageOpacity->TickColor = System::Drawing::Color::DarkGray;
			this->sldImageOpacity->TickSpacing = 5.0F;
			this->sldImageOpacity->Value = 0;
			this->sldImageOpacity->ValueChanged += gcnew System::EventHandler(this, &DetailedPointSymbolControl::sldImageOpacity_ValueChanged);
			// 
			// tabCharacter
			// 
			this->tabCharacter->Controls->Add(this->lblColorCharacter);
			this->tabCharacter->Controls->Add(this->txtUnicode);
			this->tabCharacter->Controls->Add(this->lblUnicode);
			this->tabCharacter->Controls->Add(this->lblFontFamily);
			this->tabCharacter->Controls->Add(this->cbColorCharacter);
			this->tabCharacter->Controls->Add(this->sldOpacityCharacter);
			this->tabCharacter->Controls->Add(this->charCharacter);
			this->tabCharacter->Controls->Add(this->cmbFontFamilly);
			this->tabCharacter->Location = gcnew System::Drawing::Point(4, 22);
			this->tabCharacter->Name = "tabCharacter";
			this->tabCharacter->Padding = gcnew System::Windows::Forms::Padding(3);
			this->tabCharacter->Size = gcnew System::Drawing::Size(247, 285);
			this->tabCharacter->TabIndex = 1;
			this->tabCharacter->Text = "Character";
			this->tabCharacter->UseVisualStyleBackColor = true;
			// 
			// lblColorCharacter
			// 
			this->lblColorCharacter->AutoSize = true;
			this->lblColorCharacter->Location = gcnew System::Drawing::Point(14, 15);
			this->lblColorCharacter->Name = "lblColorCharacter";
			this->lblColorCharacter->Size = gcnew System::Drawing::Size(34, 13);
			this->lblColorCharacter->TabIndex = 0;
			this->lblColorCharacter->Text = "Color:";
			// 
			// txtUnicode
			// 
			this->txtUnicode->Location = gcnew System::Drawing::Point(107, 262);
			this->txtUnicode->Name = "txtUnicode";
			this->txtUnicode->Size = gcnew System::Drawing::Size(105, 20);
			this->txtUnicode->TabIndex = 7;
			// 
			// lblUnicode
			// 
			this->lblUnicode->AutoSize = true;
			this->lblUnicode->Location = gcnew System::Drawing::Point(25, 265);
			this->lblUnicode->Name = "lblUnicode";
			this->lblUnicode->Size = gcnew System::Drawing::Size(50, 13);
			this->lblUnicode->TabIndex = 6;
			this->lblUnicode->Text = "&Unicode:";
			// 
			// lblFontFamily
			// 
			this->lblFontFamily->AutoSize = true;
			this->lblFontFamily->Location = gcnew System::Drawing::Point(14, 38);
			this->lblFontFamily->Name = "lblFontFamily";
			this->lblFontFamily->Size = gcnew System::Drawing::Size(63, 13);
			this->lblFontFamily->TabIndex = 3;
			this->lblFontFamily->Text = "&Font Family:";
			// 
			// cbColorCharacter
			// 
			this->cbColorCharacter->BevelRadius = 4;
			this->cbColorCharacter->Color = System::Drawing::Color::Blue;
			this->cbColorCharacter->LaunchDialogOnClick = true;
			this->cbColorCharacter->Location = gcnew System::Drawing::Point(54, 6);
			this->cbColorCharacter->Name = "cbColorCharacter";
			this->cbColorCharacter->RoundingRadius = 10;
			this->cbColorCharacter->Size = gcnew System::Drawing::Size(41, 29);
			this->cbColorCharacter->TabIndex = 1;
			this->cbColorCharacter->Text = "colorButton1";
			this->cbColorCharacter->ColorChanged += gcnew System::EventHandler(this, &DetailedPointSymbolControl::cbColorCharacter_ColorChanged);
			// 
			// sldOpacityCharacter
			// 
			this->sldOpacityCharacter->ColorButton = nullptr;
			this->sldOpacityCharacter->FlipRamp = false;
			this->sldOpacityCharacter->FlipText = false;
			this->sldOpacityCharacter->InvertRamp = false;
			this->sldOpacityCharacter->Location = gcnew System::Drawing::Point(111, 6);
			this->sldOpacityCharacter->Maximum = 1;
			this->sldOpacityCharacter->MaximumColor = System::Drawing::Color::CornflowerBlue;
			this->sldOpacityCharacter->Minimum = 0;
			this->sldOpacityCharacter->MinimumColor = System::Drawing::Color::FromArgb((safe_cast<int>((safe_cast<System::Byte>(0)))), (safe_cast<int>((safe_cast<System::Byte>(0)))), (safe_cast<int>((safe_cast<System::Byte>(128)))), (safe_cast<int>((safe_cast<System::Byte>(0)))));
			this->sldOpacityCharacter->Name = "sldOpacityCharacter";
			this->sldOpacityCharacter->NumberFormat = nullptr;
			this->sldOpacityCharacter->Orientation = System::Windows::Forms::Orientation::Horizontal;
			this->sldOpacityCharacter->RampRadius = 12.0F;
			this->sldOpacityCharacter->RampText = "Opacity";
			this->sldOpacityCharacter->RampTextAlignment = System::Drawing::ContentAlignment::BottomCenter;
			this->sldOpacityCharacter->RampTextBehindRamp = true;
			this->sldOpacityCharacter->RampTextColor = System::Drawing::Color::Black;
			this->sldOpacityCharacter->RampTextFont = gcnew System::Drawing::Font("Microsoft Sans Serif", 12.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->sldOpacityCharacter->ShowMaximum = false;
			this->sldOpacityCharacter->ShowMinimum = false;
			this->sldOpacityCharacter->ShowTicks = false;
			this->sldOpacityCharacter->ShowValue = false;
			this->sldOpacityCharacter->Size = gcnew System::Drawing::Size(101, 29);
			this->sldOpacityCharacter->SliderColor = System::Drawing::Color::Blue;
			this->sldOpacityCharacter->SliderRadius = 4.0F;
			this->sldOpacityCharacter->TabIndex = 2;
			this->sldOpacityCharacter->Text = "rampSlider1";
			this->sldOpacityCharacter->TickColor = System::Drawing::Color::DarkGray;
			this->sldOpacityCharacter->TickSpacing = 5.0F;
			this->sldOpacityCharacter->Value = 0;
			this->sldOpacityCharacter->ValueChanged += gcnew System::EventHandler(this, &DetailedPointSymbolControl::sldOpacityCharacter_ValueChanged);
			// 
			// charCharacter
			// 
			this->charCharacter->CellSize = gcnew System::Drawing::Size(22, 22);
			this->charCharacter->ControlRectangle = gcnew System::Drawing::Rectangle(0, 0, 235, 149);
			this->charCharacter->DynamicColumns = true;
			this->charCharacter->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 18.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Pixel);
			this->charCharacter->IsInitialized = false;
			this->charCharacter->IsSelected = false;
			this->charCharacter->Location = gcnew System::Drawing::Point(6, 107);
			this->charCharacter->Name = "charCharacter";
			this->charCharacter->NumColumns = 9;
			this->charCharacter->SelectedChar = (safe_cast<System::Byte>(0));
			this->charCharacter->SelectionBackColor = System::Drawing::Color::CornflowerBlue;
			this->charCharacter->SelectionForeColor = System::Drawing::Color::White;
			this->charCharacter->Size = gcnew System::Drawing::Size(235, 149);
			this->charCharacter->TabIndex = 5;
			this->charCharacter->Text = "characterControl1";
			this->charCharacter->TypeSet = (safe_cast<System::Byte>(0));
			this->charCharacter->VerticalScrollEnabled = true;
			this->charCharacter->PopupClicked += gcnew System::EventHandler(this, &DetailedPointSymbolControl::charCharacter_PopupClicked);
			// 
			// cmbFontFamilly
			// 
			this->cmbFontFamilly->Location = gcnew System::Drawing::Point(17, 55);
			this->cmbFontFamilly->Name = "cmbFontFamilly";
			this->cmbFontFamilly->Size = gcnew System::Drawing::Size(195, 20);
			this->cmbFontFamilly->TabIndex = 4;
			this->cmbFontFamilly->SelectedItemChanged += gcnew System::EventHandler(this, &DetailedPointSymbolControl::cmbFontFamilly_SelectedItemChanged);
			// 
			// tabSimple
			// 
			this->tabSimple->Controls->Add(this->groupBox2);
			this->tabSimple->Controls->Add(this->cmbPointShape);
			this->tabSimple->Controls->Add(this->label2);
			this->tabSimple->Controls->Add(this->lblColorSimple);
			this->tabSimple->Controls->Add(this->cbColorSimple);
			this->tabSimple->Controls->Add(this->sldOpacitySimple);
			this->tabSimple->Location = gcnew System::Drawing::Point(4, 22);
			this->tabSimple->Name = "tabSimple";
			this->tabSimple->Padding = gcnew System::Windows::Forms::Padding(3);
			this->tabSimple->Size = gcnew System::Drawing::Size(247, 285);
			this->tabSimple->TabIndex = 0;
			this->tabSimple->Text = "Simple";
			this->tabSimple->UseVisualStyleBackColor = true;
			// 
			// groupBox2
			// 
			this->groupBox2->Controls->Add(this->cbOutlineColor);
			this->groupBox2->Controls->Add(this->sldOutlineOpacity);
			this->groupBox2->Controls->Add(this->lblOutlineColor);
			this->groupBox2->Controls->Add(this->dbxOutlineWidth);
			this->groupBox2->Controls->Add(this->chkUseOutline);
			this->groupBox2->Location = gcnew System::Drawing::Point(19, 133);
			this->groupBox2->Name = "groupBox2";
			this->groupBox2->Size = gcnew System::Drawing::Size(206, 147);
			this->groupBox2->TabIndex = 5;
			this->groupBox2->TabStop = false;
			this->groupBox2->Text = "Outline";
			// 
			// cbOutlineColor
			// 
			this->cbOutlineColor->BevelRadius = 4;
			this->cbOutlineColor->Color = System::Drawing::Color::Blue;
			this->cbOutlineColor->LaunchDialogOnClick = true;
			this->cbOutlineColor->Location = gcnew System::Drawing::Point(29, 89);
			this->cbOutlineColor->Name = "cbOutlineColor";
			this->cbOutlineColor->RoundingRadius = 10;
			this->cbOutlineColor->Size = gcnew System::Drawing::Size(47, 36);
			this->cbOutlineColor->TabIndex = 3;
			this->cbOutlineColor->Text = "colorButton1";
			this->cbOutlineColor->ColorChanged += gcnew System::EventHandler(this, &DetailedPointSymbolControl::cbOutlineColor_ColorChanged);
			// 
			// sldOutlineOpacity
			// 
			this->sldOutlineOpacity->ColorButton = nullptr;
			this->sldOutlineOpacity->FlipRamp = false;
			this->sldOutlineOpacity->FlipText = false;
			this->sldOutlineOpacity->InvertRamp = false;
			this->sldOutlineOpacity->Location = gcnew System::Drawing::Point(93, 80);
			this->sldOutlineOpacity->Maximum = 1;
			this->sldOutlineOpacity->MaximumColor = System::Drawing::Color::CornflowerBlue;
			this->sldOutlineOpacity->Minimum = 0;
			this->sldOutlineOpacity->MinimumColor = System::Drawing::Color::FromArgb((safe_cast<int>((safe_cast<System::Byte>(0)))), (safe_cast<int>((safe_cast<System::Byte>(0)))), (safe_cast<int>((safe_cast<System::Byte>(128)))), (safe_cast<int>((safe_cast<System::Byte>(0)))));
			this->sldOutlineOpacity->Name = "sldOutlineOpacity";
			this->sldOutlineOpacity->NumberFormat = nullptr;
			this->sldOutlineOpacity->Orientation = System::Windows::Forms::Orientation::Horizontal;
			this->sldOutlineOpacity->RampRadius = 8.0F;
			this->sldOutlineOpacity->RampText = "Opacity";
			this->sldOutlineOpacity->RampTextAlignment = System::Drawing::ContentAlignment::BottomCenter;
			this->sldOutlineOpacity->RampTextBehindRamp = true;
			this->sldOutlineOpacity->RampTextColor = System::Drawing::Color::Black;
			this->sldOutlineOpacity->RampTextFont = gcnew System::Drawing::Font("Microsoft Sans Serif", 12.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->sldOutlineOpacity->ShowMaximum = true;
			this->sldOutlineOpacity->ShowMinimum = true;
			this->sldOutlineOpacity->ShowTicks = true;
			this->sldOutlineOpacity->ShowValue = false;
			this->sldOutlineOpacity->Size = gcnew System::Drawing::Size(81, 45);
			this->sldOutlineOpacity->SliderColor = System::Drawing::Color::SteelBlue;
			this->sldOutlineOpacity->SliderRadius = 4.0F;
			this->sldOutlineOpacity->TabIndex = 4;
			this->sldOutlineOpacity->Text = "rampSlider1";
			this->sldOutlineOpacity->TickColor = System::Drawing::Color::DarkGray;
			this->sldOutlineOpacity->TickSpacing = 5.0F;
			this->sldOutlineOpacity->Value = 0;
			this->sldOutlineOpacity->ValueChanged += gcnew System::EventHandler(this, &DetailedPointSymbolControl::sldOutlineOpacity_ValueChanged);
			// 
			// lblOutlineColor
			// 
			this->lblOutlineColor->AutoSize = true;
			this->lblOutlineColor->Location = gcnew System::Drawing::Point(6, 73);
			this->lblOutlineColor->Name = "lblOutlineColor";
			this->lblOutlineColor->Size = gcnew System::Drawing::Size(70, 13);
			this->lblOutlineColor->TabIndex = 2;
			this->lblOutlineColor->Text = "Outline Color:";
			// 
			// dbxOutlineWidth
			// 
			this->dbxOutlineWidth->BackColorInvalid = System::Drawing::Color::Salmon;
			this->dbxOutlineWidth->BackColorRegular = System::Drawing::Color::Empty;
			this->dbxOutlineWidth->Caption = "Outline Width:";
			this->dbxOutlineWidth->InvalidHelp = "The value entered could not be correctly parsed into a valid double precision flo" +
				"ating point value.";
			this->dbxOutlineWidth->IsValid = true;
			this->dbxOutlineWidth->Location = gcnew System::Drawing::Point(6, 43);
			this->dbxOutlineWidth->Name = "dbxOutlineWidth";
			this->dbxOutlineWidth->NumberFormat = nullptr;
			this->dbxOutlineWidth->RegularHelp = "Enter a double precision floating point value.";
			this->dbxOutlineWidth->Size = gcnew System::Drawing::Size(177, 27);
			this->dbxOutlineWidth->TabIndex = 1;
			this->dbxOutlineWidth->Value = 0;
			this->dbxOutlineWidth->TextChanged += gcnew System::EventHandler(this, &DetailedPointSymbolControl::dbxOutlineWidth_TextChanged);
			// 
			// chkUseOutline
			// 
			this->chkUseOutline->AutoSize = true;
			this->chkUseOutline->Location = gcnew System::Drawing::Point(11, 20);
			this->chkUseOutline->Name = "chkUseOutline";
			this->chkUseOutline->Size = gcnew System::Drawing::Size(81, 17);
			this->chkUseOutline->TabIndex = 0;
			this->chkUseOutline->Text = "Use &Outline";
			this->chkUseOutline->UseVisualStyleBackColor = true;
			this->chkUseOutline->CheckedChanged += gcnew System::EventHandler(this, &DetailedPointSymbolControl::chkUseOutline_CheckedChanged);
			// 
			// cmbPointShape
			// 
			this->cmbPointShape->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbPointShape->FormattingEnabled = true;
			this->cmbPointShape->Items->AddRange(gcnew array<System::Object^>(7) {"Diamond", "Hexagon", "Ellipse", "Pentagon", "Rectangle", "Star", "Triangle"});
			this->cmbPointShape->Location = gcnew System::Drawing::Point(83, 17);
			this->cmbPointShape->Name = "cmbPointShape";
			this->cmbPointShape->Size = gcnew System::Drawing::Size(153, 21);
			this->cmbPointShape->TabIndex = 1;
			this->cmbPointShape->SelectedIndexChanged += gcnew System::EventHandler(this, &DetailedPointSymbolControl::cmbPointShape_SelectedIndexChanged);
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Location = gcnew System::Drawing::Point(16, 20);
			this->label2->Name = "label2";
			this->label2->Size = gcnew System::Drawing::Size(33, 13);
			this->label2->TabIndex = 0;
			this->label2->Text = "&Style:";
			// 
			// lblColorSimple
			// 
			this->lblColorSimple->AutoSize = true;
			this->lblColorSimple->Location = gcnew System::Drawing::Point(37, 62);
			this->lblColorSimple->Name = "lblColorSimple";
			this->lblColorSimple->Size = gcnew System::Drawing::Size(34, 13);
			this->lblColorSimple->TabIndex = 2;
			this->lblColorSimple->Text = "Color:";
			// 
			// cbColorSimple
			// 
			this->cbColorSimple->BevelRadius = 4;
			this->cbColorSimple->Color = System::Drawing::Color::Blue;
			this->cbColorSimple->LaunchDialogOnClick = true;
			this->cbColorSimple->Location = gcnew System::Drawing::Point(77, 62);
			this->cbColorSimple->Name = "cbColorSimple";
			this->cbColorSimple->RoundingRadius = 10;
			this->cbColorSimple->Size = gcnew System::Drawing::Size(47, 36);
			this->cbColorSimple->TabIndex = 3;
			this->cbColorSimple->Text = "colorButton1";
			this->cbColorSimple->ColorChanged += gcnew System::EventHandler(this, &DetailedPointSymbolControl::cbColorSimple_ColorChanged);
			// 
			// sldOpacitySimple
			// 
			this->sldOpacitySimple->ColorButton = nullptr;
			this->sldOpacitySimple->FlipRamp = false;
			this->sldOpacitySimple->FlipText = false;
			this->sldOpacitySimple->InvertRamp = false;
			this->sldOpacitySimple->Location = gcnew System::Drawing::Point(130, 62);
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
			this->sldOpacitySimple->Size = gcnew System::Drawing::Size(83, 45);
			this->sldOpacitySimple->SliderColor = System::Drawing::Color::SteelBlue;
			this->sldOpacitySimple->SliderRadius = 4.0F;
			this->sldOpacitySimple->TabIndex = 4;
			this->sldOpacitySimple->Text = "rampSlider1";
			this->sldOpacitySimple->TickColor = System::Drawing::Color::DarkGray;
			this->sldOpacitySimple->TickSpacing = 5.0F;
			this->sldOpacitySimple->Value = 0;
			this->sldOpacitySimple->ValueChanged += gcnew System::EventHandler(this, &DetailedPointSymbolControl::sldOpacitySimple_ValueChanged);
			// 
			// grpPlacement
			// 
			this->grpPlacement->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles^>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom) | System::Windows::Forms::AnchorStyles::Left)));
			this->grpPlacement->Controls->Add(this->grpOffset);
			this->grpPlacement->Controls->Add(this->angleControl);
			this->grpPlacement->Controls->Add(this->sizeControl);
			this->grpPlacement->Location = gcnew System::Drawing::Point(392, 188);
			this->grpPlacement->Name = "grpPlacement";
			this->grpPlacement->Size = gcnew System::Drawing::Size(214, 253);
			this->grpPlacement->TabIndex = 8;
			this->grpPlacement->TabStop = false;
			this->grpPlacement->Text = "Placement";
			// 
			// grpOffset
			// 
			this->grpOffset->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles^>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->grpOffset->Controls->Add(this->dbxOffsetX);
			this->grpOffset->Controls->Add(this->dbxOffsetY);
			this->grpOffset->Location = gcnew System::Drawing::Point(8, 158);
			this->grpOffset->Name = "grpOffset";
			this->grpOffset->Size = gcnew System::Drawing::Size(200, 86);
			this->grpOffset->TabIndex = 2;
			this->grpOffset->TabStop = false;
			this->grpOffset->Text = "Offset";
			// 
			// dbxOffsetX
			// 
			this->dbxOffsetX->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles^>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->dbxOffsetX->AutoSize = true;
			this->dbxOffsetX->BackColorInvalid = System::Drawing::Color::Salmon;
			this->dbxOffsetX->BackColorRegular = System::Drawing::Color::Empty;
			this->dbxOffsetX->Caption = "X:";
			this->dbxOffsetX->InvalidHelp = "The value entered could not be correctly parsed into a valid double precision flo" +
				"ating point value.";
			this->dbxOffsetX->IsValid = true;
			this->dbxOffsetX->Location = gcnew System::Drawing::Point(6, 19);
			this->dbxOffsetX->Name = "dbxOffsetX";
			this->dbxOffsetX->NumberFormat = nullptr;
			this->dbxOffsetX->RegularHelp = "Enter a double precision floating point value.";
			this->dbxOffsetX->Size = gcnew System::Drawing::Size(190, 27);
			this->dbxOffsetX->TabIndex = 0;
			this->dbxOffsetX->Value = 0;
			this->dbxOffsetX->TextChanged += gcnew System::EventHandler(this, &DetailedPointSymbolControl::dbxOffsetXSimple_TextChanged);
			// 
			// dbxOffsetY
			// 
			this->dbxOffsetY->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles^>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->dbxOffsetY->AutoSize = true;
			this->dbxOffsetY->BackColorInvalid = System::Drawing::Color::Salmon;
			this->dbxOffsetY->BackColorRegular = System::Drawing::Color::Empty;
			this->dbxOffsetY->Caption = "Y:";
			this->dbxOffsetY->InvalidHelp = "The value entered could not be correctly parsed into a valid double precision flo" +
				"ating point value.";
			this->dbxOffsetY->IsValid = true;
			this->dbxOffsetY->Location = gcnew System::Drawing::Point(6, 53);
			this->dbxOffsetY->Name = "dbxOffsetY";
			this->dbxOffsetY->NumberFormat = nullptr;
			this->dbxOffsetY->RegularHelp = "Enter a double precision floating point value.";
			this->dbxOffsetY->Size = gcnew System::Drawing::Size(190, 27);
			this->dbxOffsetY->TabIndex = 1;
			this->dbxOffsetY->Value = 0;
			this->dbxOffsetY->TextChanged += gcnew System::EventHandler(this, &DetailedPointSymbolControl::dbxOffsetYSimple_TextChanged);
			// 
			// angleControl
			// 
			this->angleControl->Angle = 0;
			this->angleControl->BackColor = System::Drawing::SystemColors::Control;
			this->angleControl->Caption = "&Angle:";
			this->angleControl->Clockwise = false;
			this->angleControl->KnobColor = System::Drawing::Color::SteelBlue;
			this->angleControl->Location = gcnew System::Drawing::Point(10, 91);
			this->angleControl->Name = "angleControl";
			this->angleControl->Size = gcnew System::Drawing::Size(198, 60);
			this->angleControl->StartAngle = 0;
			this->angleControl->TabIndex = 1;
			this->angleControl->AngleChanged += gcnew System::EventHandler(this, &DetailedPointSymbolControl::angleControlSimple_AngleChanged);
			// 
			// sizeControl
			// 
			this->sizeControl->Location = gcnew System::Drawing::Point(8, 19);
			this->sizeControl->Name = "sizeControl";
			this->sizeControl->Size = gcnew System::Drawing::Size(200, 66);
			this->sizeControl->TabIndex = 0;
			this->sizeControl->SelectedSizeChanged += gcnew System::EventHandler(this, &DetailedPointSymbolControl::sizeControlSimple_SelectedSizeChanged);
			// 
			// tabSymbolProperties
			// 
			this->tabSymbolProperties->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles^>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom) | System::Windows::Forms::AnchorStyles::Left)));
			this->tabSymbolProperties->Controls->Add(this->tabSimple);
			this->tabSymbolProperties->Controls->Add(this->tabCharacter);
			this->tabSymbolProperties->Controls->Add(this->tabPicture);
			this->tabSymbolProperties->Location = gcnew System::Drawing::Point(111, 130);
			this->tabSymbolProperties->Name = "tabSymbolProperties";
			this->tabSymbolProperties->SelectedIndex = 0;
			this->tabSymbolProperties->Size = gcnew System::Drawing::Size(255, 311);
			this->tabSymbolProperties->TabIndex = 6;
			// 
			// DetailedPointSymbolControl
			// 
			this->AutoScaleDimensions = gcnew System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->Controls->Add(this->grpPlacement);
			this->Controls->Add(this->btnAddToCustom);
			this->Controls->Add(this->label3);
			this->Controls->Add(this->tabSymbolProperties);
			this->Controls->Add(this->lblPreview);
			this->Controls->Add(this->lblSymbolType);
			this->Controls->Add(this->cmbSymbolType);
			this->Controls->Add(this->groupBox1);
			this->Controls->Add(this->ccSymbols);
			this->Name = "DetailedPointSymbolControl";
			this->Size = gcnew System::Drawing::Size(614, 445);
			this->groupBox1->ResumeLayout(false);
			this->groupBox1->PerformLayout();
			this->groupBox6->ResumeLayout(false);
			this->groupBox7->ResumeLayout(false);
			this->tabPicture->ResumeLayout(false);
			this->tabPicture->PerformLayout();
			this->grpOutlinePicture->ResumeLayout(false);
			this->grpOutlinePicture->PerformLayout();
			this->tabCharacter->ResumeLayout(false);
			this->tabCharacter->PerformLayout();
			this->tabSimple->ResumeLayout(false);
			this->tabSimple->PerformLayout();
			this->groupBox2->ResumeLayout(false);
			this->groupBox2->PerformLayout();
			this->grpPlacement->ResumeLayout(false);
			this->grpOffset->ResumeLayout(false);
			this->grpOffset->PerformLayout();
			this->tabSymbolProperties->ResumeLayout(false);
			this->ResumeLayout(false);
			this->PerformLayout();

		}

		DetailedPointSymbolControl::DetailedPointSymbolControl()
		{
			Configure();
		}

		DetailedPointSymbolControl::DetailedPointSymbolControl(IPointSymbolizer ^original)
		{

			Configure();
			Initialize(original);
		}

		void DetailedPointSymbolControl::Configure()
		{
			InitializeComponent();
			ccSymbols->AddClicked += gcnew System::EventHandler(this, &DetailedPointSymbolControl::ccSymbols_AddClicked);
			ccSymbols->SelectedItemChanged += gcnew System::EventHandler(this, &DetailedPointSymbolControl::ccSymbols_SelectedItemChanged);
			ccSymbols->ListChanged += gcnew System::EventHandler(this, &DetailedPointSymbolControl::ccSymbols_ListChanged);
			lblPreview->Paint += lblPreview_Paint;
		}

		void DetailedPointSymbolControl::Initialize(IPointSymbolizer ^original)
		{
			_original = original;
			_symbolizer = original->Copy();
			ccSymbols->Symbols = _symbolizer->Symbols;
			ccSymbols->RefreshList();
			if (_symbolizer->Symbols->Count > 0)
			{
				ccSymbols->SelectedSymbol = _symbolizer->Symbols[0];
			}
			UpdatePreview();
			UpdateSymbolControls();

		}

		void DetailedPointSymbolControl::ApplyChanges()
		{
			OnApplyChanges();
		}

		IPointSymbolizer ^DetailedPointSymbolControl::Symbolizer::get()
		{
			return _symbolizer;
		}

		void DetailedPointSymbolControl::Symbolizer::set(IPointSymbolizer ^value)
		{
			if (value != nullptr)
			{
				Initialize(value);
			}
		}

		void DetailedPointSymbolControl::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void DetailedPointSymbolControl::OnApplyChanges()
		{
			// This duplicates the content from the edit copy, but leaves the original object reference intact so that the map updates.
			_original->CopyProperties(_symbolizer);
			ChangesApplied(this, gcnew EventArgs());
		}

		void DetailedPointSymbolControl::OnAddToCustomSymbols()
		{
			AddToCustomSymbols(this, gcnew PointSymbolizerEventArgs(_symbolizer));
		}

		void DetailedPointSymbolControl::ccSymbols_AddClicked(Object ^sender, EventArgs ^e)
		{
			ISymbol ^s = nullptr;
			String ^type = cmbSymbolType->SelectedItem.ToString();
//C# TO C++ CONVERTER NOTE: The following 'switch' operated on a string variable and was converted to C++ 'if-else' logic:
//			switch (type)
//ORIGINAL LINE: case "Simple":
			if (type == "Simple")
			{
					s = gcnew SimpleSymbol();
			}
//ORIGINAL LINE: case "Character":
			else if (type == "Character")
			{
					s = gcnew CharacterSymbol();
			}
//ORIGINAL LINE: case "Picture":
			else if (type == "Picture")
			{
					s = gcnew PictureSymbol();
			}
			if (s != nullptr)
			{
				ccSymbols->Symbols->Add(s);
			}
			ccSymbols->RefreshList();
			UpdatePreview();
		}

		void DetailedPointSymbolControl::ccSymbols_SelectedItemChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			if (ccSymbols->SelectedSymbol != nullptr)
			{
				UpdateSymbolControls();
			}
			UpdatePreview();
		}

		void DetailedPointSymbolControl::ccSymbols_ListChanged(Object ^sender, EventArgs ^e)
		{
			UpdatePreview();
		}

		void DetailedPointSymbolControl::charCharacter_PopupClicked(Object ^sender, EventArgs ^e)
		{
			ICharacterSymbol ^cs = dynamic_cast<ICharacterSymbol^>(ccSymbols->SelectedSymbol);
			if (cs != nullptr)
			{
				cs->Code = charCharacter->SelectedChar;
			}
			UpdatePreview();
		}

		void DetailedPointSymbolControl::lblPreview_Paint(Object ^sender, PaintEventArgs ^e)
		{
			UpdatePreview(e->Graphics);
		}

		void DetailedPointSymbolControl::cmbUnits_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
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
			double scale = 1;
			if (source == GraphicsUnit::Inch && destination == GraphicsUnit::Millimeter)
			{
				scale = 25.4;
			}
			if (source == GraphicsUnit::Millimeter && destination == GraphicsUnit::Inch)
			{
				scale = 1 / 25.4;
			}

			_symbolizer->Scale(scale);

			UpdateSymbolControls();


		}

		void DetailedPointSymbolControl::chkSmoothing_CheckedChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			_symbolizer->Smoothing = chkSmoothing->Checked;
			UpdatePreview();
		}

		void DetailedPointSymbolControl::cmbScaleMode_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			_symbolizer->ScaleMode = Global::ParseEnum<ScaleModes^>(cmbScaleMode->SelectedItem.ToString());
		}

		void DetailedPointSymbolControl::cmbSymbolType_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{

			if (cmbSymbolType->SelectedItem.ToString() == "Simple")
			{
				if (tabSymbolProperties->TabPages->Contains(tabPicture))
				{
					tabSymbolProperties->TabPages->Remove(tabPicture);
				}
				if (tabSymbolProperties->TabPages->Contains(tabCharacter))
				{
					tabSymbolProperties->TabPages->Remove(tabCharacter);
				}
				if (tabSymbolProperties->TabPages->Contains(tabSimple) == false)
				{
					tabSymbolProperties->TabPages->Insert(0, tabSimple);
					tabSymbolProperties->SelectedTab = tabSimple;

				}
			}
			if (cmbSymbolType->SelectedItem.ToString() == "Character")
			{
				if (tabSymbolProperties->TabPages->Contains(tabPicture))
				{
					tabSymbolProperties->TabPages->Remove(tabPicture);
				}
				if (tabSymbolProperties->TabPages->Contains(tabSimple))
				{
					tabSymbolProperties->TabPages->Remove(tabSimple);
				}
				if (tabSymbolProperties->TabPages->Contains(tabCharacter) == false)
				{
					tabSymbolProperties->TabPages->Insert(0, tabCharacter);
					tabSymbolProperties->SelectedTab = tabCharacter;
				}
			}
			if (cmbSymbolType->SelectedItem.ToString() == "Picture")
			{
				if (tabSymbolProperties->TabPages->Contains(tabSimple))
				{
					tabSymbolProperties->TabPages->Remove(tabSimple);
				}
				if (tabSymbolProperties->TabPages->Contains(tabCharacter))
				{
					tabSymbolProperties->TabPages->Remove(tabCharacter);
				}
				if (tabSymbolProperties->TabPages->Contains(tabPicture) == false)
				{
					tabSymbolProperties->TabPages->Insert(0, tabPicture);
					tabSymbolProperties->SelectedTab = tabPicture;
				}
			}

			if (_ignoreChanges)
			{
				return;
			}

			int index = ccSymbols->Symbols->IndexOf(ccSymbols->SelectedSymbol);
			if (index == -1)
			{
				return;
			}
			ISymbol ^oldSymbol = ccSymbols->SelectedSymbol;

			if (cmbSymbolType->SelectedItem.ToString() == "Simple")
			{

				SimpleSymbol ^ss = gcnew SimpleSymbol();
				if (oldSymbol != nullptr)
				{
					ss->CopyPlacement(oldSymbol);
				}
				ccSymbols->Symbols[index] = ss;
				ccSymbols->RefreshList();
				ccSymbols->SelectedSymbol = ss;
			}
			if (cmbSymbolType->SelectedItem.ToString() == "Character")
			{
				CharacterSymbol ^cs = gcnew CharacterSymbol();
				if (oldSymbol != nullptr)
				{
					cs->CopyPlacement(oldSymbol);
				}
				ccSymbols->Symbols[index] = cs;
				ccSymbols->RefreshList();
				ccSymbols->SelectedSymbol = cs;
			}
			if (cmbSymbolType->SelectedItem.ToString() == "Picture")
			{
				PictureSymbol ^ps = gcnew PictureSymbol();
				if (oldSymbol != nullptr)
				{
					ps->CopyPlacement(oldSymbol);
				}
				ccSymbols->Symbols[index] = ps;
				ccSymbols->RefreshList();
				ccSymbols->SelectedSymbol = ps;
			}
		}

		void DetailedPointSymbolControl::cmbPointShape_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			ISimpleSymbol ^ss = dynamic_cast<ISimpleSymbol^>(ccSymbols->SelectedSymbol);
			if (ss == nullptr)
			{
				return;
			}
			ss->PointShape = Global::ParseEnum<PointShapes^>(cmbPointShape->SelectedItem.ToString());
			UpdatePreview();
		}

		void DetailedPointSymbolControl::cbColorSimple_ColorChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			IColorable ^c = dynamic_cast<IColorable^>(ccSymbols->SelectedSymbol);
			if (c != nullptr)
			{
				c->Color = cbColorSimple->Color;
				sldOpacitySimple->MaximumColor = Color::FromArgb(255, c->Color);
				sldOpacitySimple->Value = c->Opacity;
				sldOpacitySimple->Invalidate();
			}
			UpdatePreview();
		}

		void DetailedPointSymbolControl::sldOpacitySimple_ValueChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			IColorable ^c = dynamic_cast<IColorable^>(ccSymbols->SelectedSymbol);
			if (c != nullptr)
			{
				c->Opacity = safe_cast<float>(sldOpacitySimple->Value);
				cbColorSimple->Color = c->Color;
			}
			UpdatePreview();
		}

		void DetailedPointSymbolControl::chkUseOutline_CheckedChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			IOutlinedSymbol ^os = dynamic_cast<IOutlinedSymbol^>(ccSymbols->SelectedSymbol);
			if (os != nullptr)
			{
				os->UseOutline = chkUseOutline->Checked;
			}
			UpdatePreview();
		}

		void DetailedPointSymbolControl::sizeControlSimple_SelectedSizeChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			UpdatePreview();
		}

		void DetailedPointSymbolControl::dbxOutlineWidth_TextChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			IOutlinedSymbol ^os = dynamic_cast<IOutlinedSymbol^>(ccSymbols->SelectedSymbol);
			if (os != nullptr)
			{
				os->OutlineWidth = dbxOutlineWidth->Value;
			}
			UpdatePreview();
		}

		void DetailedPointSymbolControl::cbOutlineColor_ColorChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			IOutlinedSymbol ^os = dynamic_cast<IOutlinedSymbol^>(ccSymbols->SelectedSymbol);
			if (os != nullptr)
			{
				os->OutlineColor = cbOutlineColor->Color;
				sldOutlineOpacity->MaximumColor = Color::FromArgb(255, cbOutlineColor->Color);
				sldOutlineOpacity->Value = os->OutlineOpacity;
				sldOutlineOpacity->Refresh();
			}
			UpdatePreview();
		}

		void DetailedPointSymbolControl::sldOutlineOpacity_ValueChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			IOutlinedSymbol ^os = dynamic_cast<IOutlinedSymbol^>(ccSymbols->SelectedSymbol);
			if (os != nullptr)
			{
				os->OutlineOpacity = safe_cast<float>(sldOutlineOpacity->Value);
				cbOutlineColor->Color = os->OutlineColor;
			}
			UpdatePreview();
		}

		void DetailedPointSymbolControl::angleControlSimple_AngleChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			ISymbol ^s = ccSymbols->SelectedSymbol;
			if (s != nullptr)
			{
				s->Angle = -angleControl->Angle;
			}
			UpdatePreview();
		}

		void DetailedPointSymbolControl::cbColorCharacter_ColorChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			IColorable ^c = dynamic_cast<IColorable^>(ccSymbols->SelectedSymbol);
			if (c != nullptr)
			{
				c->Color = cbColorCharacter->Color;
				sldOpacityCharacter->MaximumColor = Color::FromArgb(255, c->Color);
				sldOpacityCharacter->Value = c->Opacity;
			}
			UpdatePreview();
		}

		void DetailedPointSymbolControl::sldOpacityCharacter_ValueChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			IColorable ^c = dynamic_cast<IColorable^>(ccSymbols->SelectedSymbol);
			if (c != nullptr)
			{
				c->Opacity = safe_cast<float>(sldOpacityCharacter->Value);
				cbColorCharacter->Color = c->Color;
			}
			UpdatePreview();
		}

		void DetailedPointSymbolControl::cmbFontFamilly_SelectedItemChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			ICharacterSymbol ^cs = dynamic_cast<ICharacterSymbol^>(ccSymbols->SelectedSymbol);
			if (cs != nullptr)
			{
				cs->FontFamilyName = cmbFontFamilly->SelectedFamily;
				charCharacter->Font = gcnew Font(cs->FontFamilyName, 10, cs->Style);
			   // charCharacter.
			}
			UpdatePreview();
		}

		void DetailedPointSymbolControl::dbxOffsetXSimple_TextChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			ISymbol ^s = ccSymbols->SelectedSymbol;
			if (s != nullptr)
			{
				s->Offset->X = dbxOffsetX->Value;
				UpdatePreview();
			}
		}

		void DetailedPointSymbolControl::dbxOffsetYSimple_TextChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			ISymbol ^s = ccSymbols->SelectedSymbol;
			if (s != nullptr)
			{
				s->Offset->Y = dbxOffsetY->Value;
				UpdatePreview();
			}
		}

		void DetailedPointSymbolControl::btnBrowseImage_Click(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			OpenFileDialog ^ofd = gcnew OpenFileDialog();
			ofd->Filter = "Image Files|*.bmp;*.jpg;*.gif;*.tif;*.png;*.ico";
			if (ofd->ShowDialog() != DialogResult::OK)
			{
				return;
			}
			IPictureSymbol ^ps = dynamic_cast<IPictureSymbol^>(ccSymbols->SelectedSymbol);
			if (ps != nullptr)
			{
				ps->ImageFilename = ofd->FileName;
				txtImageFilename->Text = System::IO::Path::GetFileName(ofd->FileName);
			}
			UpdatePreview();
		}

		void DetailedPointSymbolControl::chkUseOutlinePicture_CheckedChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			IOutlinedSymbol ^os = dynamic_cast<IOutlinedSymbol^>(ccSymbols->SelectedSymbol);
			if (os != nullptr)
			{
				os->UseOutline = chkUseOutlinePicture->Checked;
				UpdatePreview();
			}
		}

		void DetailedPointSymbolControl::dbxOutlineWidthPicture_TextChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			IOutlinedSymbol ^os = dynamic_cast<IOutlinedSymbol^>(ccSymbols->SelectedSymbol);
			if (os != nullptr)
			{
				os->OutlineWidth = dbxOutlineWidthPicture->Value;
				UpdatePreview();
			}
		}

		void DetailedPointSymbolControl::cbOutlineColorPicture_ColorChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			IOutlinedSymbol ^os = dynamic_cast<IOutlinedSymbol^>(ccSymbols->SelectedSymbol);
			if (os != nullptr)
			{
				os->OutlineColor = cbOutlineColorPicture->Color;
				sldOutlineOpacityPicture->MaximumColor = Color::FromArgb(255, os->OutlineColor);
				sldOutlineOpacityPicture->Value = os->OutlineOpacity;
				sldOutlineOpacityPicture->Invalidate();
				UpdatePreview();
			}

		}

		void DetailedPointSymbolControl::sldOutlineOpacityPicture_ValueChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			IOutlinedSymbol ^os = dynamic_cast<IOutlinedSymbol^>(ccSymbols->SelectedSymbol);
			if (os != nullptr)
			{
				os->OutlineOpacity = safe_cast<float>(sldOutlineOpacityPicture->Value);
				cbOutlineColorPicture->Color = os->OutlineColor;
				UpdatePreview();
			}
		}

		void DetailedPointSymbolControl::sldImageOpacity_ValueChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			IPictureSymbol ^ps = dynamic_cast<IPictureSymbol^>(ccSymbols->SelectedSymbol);
			if (ps != nullptr)
			{
				ps->Opacity = safe_cast<float>(sldImageOpacity->Value);
				UpdatePreview();
			}
		}

		void DetailedPointSymbolControl::btnAddToCustom_Click(Object ^sender, EventArgs ^e)
		{
			OnAddToCustomSymbols();
		}

		void DetailedPointSymbolControl::UpdateSymbolControls()
		{
			_ignoreChanges = true;
			cmbScaleMode->SelectedItem = _symbolizer->ScaleMode.ToString();
			chkSmoothing->Checked = _symbolizer->Smoothing;
			_disableUnitWarning = true;
			cmbUnits->SelectedItem = _symbolizer->Units.ToString();
			_disableUnitWarning = false;
			ICharacterSymbol ^cs = dynamic_cast<ICharacterSymbol^>(ccSymbols->SelectedSymbol);
			if (cs != nullptr)
			{
				cmbSymbolType->SelectedItem = "Character";
				UpdateCharacterSymbolControls(cs);
			}
			ISimpleSymbol ^ss = dynamic_cast<ISimpleSymbol^>(ccSymbols->SelectedSymbol);
			if (ss != nullptr)
			{
				cmbSymbolType->SelectedItem = "Simple";
				UpdateSimpleSymbolControls(ss);
			}
			IPictureSymbol ^ps = dynamic_cast<IPictureSymbol^>(ccSymbols->SelectedSymbol);
			if (ps != nullptr)
			{
				cmbSymbolType->SelectedItem = "Picture";
				UpdatePictureSymbolControls(ps);
			}
			_ignoreChanges = false;

		}

		void DetailedPointSymbolControl::UpdateCharacterSymbolControls(ICharacterSymbol ^cs)
		{
			cmbFontFamilly->SelectedFamily = cs->FontFamilyName;
			txtUnicode->Text = (safe_cast<int>(cs->Character)).ToString();
			charCharacter->TypeSet = safe_cast<Byte>(cs->Character / 256);
			charCharacter->SelectedChar = safe_cast<Byte>(cs->Character % 256);
			charCharacter->Font = gcnew Font(cs->FontFamilyName, 10, cs->Style);
			cbColorCharacter->Color = cs->Color;
			sldOpacityCharacter->Value = (safe_cast<double>(cs->Color.A) / 255);
			sldOpacityCharacter->MaximumColor = Color::FromArgb(255, cs->Color);

			angleControl->Angle = -safe_cast<int>(cs->Angle);
			dbxOffsetX->Value = cs->Offset.X;
			dbxOffsetY->Value = cs->Offset.Y;
			sizeControl->Symbol = cs;

		}

		void DetailedPointSymbolControl::UpdateSimpleSymbolControls(ISimpleSymbol ^ss)
		{
			angleControl->Angle = -safe_cast<int>(ss->Angle);
			dbxOffsetX->Value = ss->Offset.X;
			dbxOffsetY->Value = ss->Offset.Y;
			sizeControl->Symbol = ss;

			cmbPointShape->SelectedItem = ss->PointShape.ToString();
			cbColorSimple->Color = ss->Color;
			sldOpacitySimple->Value = ss->Opacity;
			sldOpacitySimple->MaximumColor = Color::FromArgb(255, ss->Color);
			chkUseOutline->Checked = ss->UseOutline;
			dbxOutlineWidth->Value = ss->OutlineWidth;
			cbOutlineColor->Color = ss->OutlineColor;
			sldOutlineOpacity->Value = ss->Opacity;
			sldOutlineOpacity->MaximumColor = Color::FromArgb(255, ss->OutlineColor);

		}

		void DetailedPointSymbolControl::UpdatePictureSymbolControls(IPictureSymbol ^ps)
		{
			angleControl->Angle = -safe_cast<int>(ps->Angle);
			dbxOffsetX->Value = ps->Offset.X;
			dbxOffsetY->Value = ps->Offset.Y;
			sizeControl->Symbol = ps;

			sldImageOpacity->Value = ps->Opacity;
			txtImageFilename->Text = System::IO::Path::GetFileName(ps->ImageFilename);

			chkUseOutlinePicture->Checked = ps->UseOutline;
			cbOutlineColorPicture->Color = ps->OutlineColor;
			sldOutlineOpacityPicture->Value = ps->OutlineOpacity;
			sldOutlineOpacityPicture->MaximumColor = Color::FromArgb(255, ps->OutlineColor);
			dbxOutlineWidth->Value = ps->OutlineWidth;

		}

		void DetailedPointSymbolControl::UpdatePreview(Graphics ^g)
		{
			if (_symbolizer == nullptr)
			{
				return;
			}
			g->Clear(Color::White);
			Matrix ^shift = g->Transform;
			shift->Translate(safe_cast<float>(lblPreview->Width) / 2, safe_cast<float>(lblPreview->Height) / 2);
			g->Transform = shift;
			double scale = 1;
			Size2D ^symbolSize = _symbolizer->GetSize();
			if (_symbolizer->ScaleMode == ScaleModes::Geographic || symbolSize->Height > (lblPreview->Height - 6))
			{
				scale = (lblPreview->Height - 6) / symbolSize->Height;
			}
			_symbolizer->Draw(g, scale);

		}

		void DetailedPointSymbolControl::UpdatePreview()
		{

			ccSymbols->Refresh();
			sizeControl->Refresh();
			Graphics ^g = lblPreview->CreateGraphics();
			UpdatePreview(g);
			delete g;


		}
	}
}
