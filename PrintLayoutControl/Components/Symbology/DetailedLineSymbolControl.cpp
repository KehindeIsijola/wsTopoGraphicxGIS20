#include "DetailedLineSymbolControl.h"
#include "../ColorControls/ColorButton.h"
#include "../RampSlider.h"
#include "../DoubleBox.h"
#include "../LineJoinControl.h"
#include "../CustomPattern/DashControl.h"
#include "../CollectionControls/DecorationCollectionControl.h"
#include "../CollectionControls/StrokeCollectionControl.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Components;
using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		void DetailedLineSymbolControl::InitializeComponent()
		{
			this->components = gcnew System::ComponentModel::Container();
			System::ComponentModel::ComponentResourceManager ^resources = gcnew System::ComponentModel::ComponentResourceManager(DetailedLineSymbolControl::typeid);
			this->cmbStrokeType = gcnew System::Windows::Forms::ComboBox();
			this->chkSmoothing = gcnew System::Windows::Forms::CheckBox();
			this->groupBox1 = gcnew System::Windows::Forms::GroupBox();
			this->label3 = gcnew System::Windows::Forms::Label();
			this->lblPreview = gcnew System::Windows::Forms::Label();
			this->lblScaleMode = gcnew System::Windows::Forms::Label();
			this->cmbScaleMode = gcnew System::Windows::Forms::ComboBox();
			this->label1 = gcnew System::Windows::Forms::Label();
			this->tabStrokeProperties = gcnew System::Windows::Forms::TabControl();
			this->tabSimple = gcnew System::Windows::Forms::TabPage();
			this->label5 = gcnew System::Windows::Forms::Label();
			this->label9 = gcnew System::Windows::Forms::Label();
			this->cbColorSimple = gcnew TopoGraphicxGIS::Components::ColorButton();
			this->sldOpacitySimple = gcnew TopoGraphicxGIS::Components::RampSlider();
			this->cmbStrokeStyle = gcnew System::Windows::Forms::ComboBox();
			this->label2 = gcnew System::Windows::Forms::Label();
			this->dblWidth = gcnew TopoGraphicxGIS::Components::DoubleBox();
			this->tabCartographic = gcnew System::Windows::Forms::TabPage();
			this->lblColorCartographic = gcnew System::Windows::Forms::Label();
			this->lblOpacityCartographic = gcnew System::Windows::Forms::Label();
			this->grpCaps = gcnew System::Windows::Forms::GroupBox();
			this->lblStartCap = gcnew System::Windows::Forms::Label();
			this->cmbEndCap = gcnew System::Windows::Forms::ComboBox();
			this->label4 = gcnew System::Windows::Forms::Label();
			this->cmbStartCap = gcnew System::Windows::Forms::ComboBox();
			this->cbColorCartographic = gcnew TopoGraphicxGIS::Components::ColorButton();
			this->sldOpacityCartographic = gcnew TopoGraphicxGIS::Components::RampSlider();
			this->dblStrokeOffset = gcnew TopoGraphicxGIS::Components::DoubleBox();
			this->radLineJoin = gcnew TopoGraphicxGIS::Components::LineJoinControl();
			this->dblWidthCartographic = gcnew TopoGraphicxGIS::Components::DoubleBox();
			this->tabDash = gcnew System::Windows::Forms::TabPage();
			this->dashControl1 = gcnew TopoGraphicxGIS::Components::DashControl();
			this->tabDecoration = gcnew System::Windows::Forms::TabPage();
			this->dblOffset = gcnew TopoGraphicxGIS::Components::DoubleBox();
			this->ccDecorations = gcnew TopoGraphicxGIS::Components::DecorationCollectionControl();
			this->btnEdit = gcnew System::Windows::Forms::Button();
			this->label6 = gcnew System::Windows::Forms::Label();
			this->lblDecorationPreview = gcnew System::Windows::Forms::Label();
			this->lblNumberOfPositions = gcnew System::Windows::Forms::Label();
			this->nudDecorationCount = gcnew System::Windows::Forms::NumericUpDown();
			this->grpRotation = gcnew System::Windows::Forms::GroupBox();
			this->radRotationFixed = gcnew System::Windows::Forms::RadioButton();
			this->radRotationWithLine = gcnew System::Windows::Forms::RadioButton();
			this->grpFlip = gcnew System::Windows::Forms::GroupBox();
			this->chkFlipFirst = gcnew System::Windows::Forms::CheckBox();
			this->chkFlipAll = gcnew System::Windows::Forms::CheckBox();
			this->ttHelp = gcnew System::Windows::Forms::ToolTip(this->components);
			this->ccStrokes = gcnew TopoGraphicxGIS::Components::StrokeCollectionControl();
			this->groupBox1->SuspendLayout();
			this->tabStrokeProperties->SuspendLayout();
			this->tabSimple->SuspendLayout();
			this->tabCartographic->SuspendLayout();
			this->grpCaps->SuspendLayout();
			this->tabDash->SuspendLayout();
			this->tabDecoration->SuspendLayout();
			(safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudDecorationCount))->BeginInit();
			this->grpRotation->SuspendLayout();
			this->grpFlip->SuspendLayout();
			this->SuspendLayout();
			// 
			// cmbStrokeType
			// 
			this->cmbStrokeType->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbStrokeType->FormattingEnabled = true;
			this->cmbStrokeType->Items->AddRange(gcnew array<System::Object^>(2) {"Simple", "Cartographic"});
			this->cmbStrokeType->Location = gcnew System::Drawing::Point(187, 101);
			this->cmbStrokeType->Name = "cmbStrokeType";
			this->cmbStrokeType->Size = gcnew System::Drawing::Size(168, 21);
			this->cmbStrokeType->TabIndex = 3;
			this->ttHelp->SetToolTip(this->cmbStrokeType, "Determine what kind of stroke is being used.");
			this->cmbStrokeType->SelectedIndexChanged += gcnew System::EventHandler(this, &DetailedLineSymbolControl::cmbStrokeType_SelectedIndexChanged);
			// 
			// chkSmoothing
			// 
			this->chkSmoothing->AutoSize = true;
			this->chkSmoothing->Location = gcnew System::Drawing::Point(17, 53);
			this->chkSmoothing->Name = "chkSmoothing";
			this->chkSmoothing->Size = gcnew System::Drawing::Size(76, 17);
			this->chkSmoothing->TabIndex = 3;
			this->chkSmoothing->Text = "Sm&oothing";
			this->ttHelp->SetToolTip(this->chkSmoothing, "Controls whether or not the line uses anti-aliasing.");
			this->chkSmoothing->UseVisualStyleBackColor = true;
			this->chkSmoothing->CheckedChanged += gcnew System::EventHandler(this, &DetailedLineSymbolControl::chkSmoothing_CheckedChanged);
			// 
			// groupBox1
			// 
			this->groupBox1->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles^>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->groupBox1->Controls->Add(this->label3);
			this->groupBox1->Controls->Add(this->lblPreview);
			this->groupBox1->Controls->Add(this->lblScaleMode);
			this->groupBox1->Controls->Add(this->cmbScaleMode);
			this->groupBox1->Controls->Add(this->chkSmoothing);
			this->groupBox1->Location = gcnew System::Drawing::Point(114, 9);
			this->groupBox1->Name = "groupBox1";
			this->groupBox1->Size = gcnew System::Drawing::Size(482, 77);
			this->groupBox1->TabIndex = 1;
			this->groupBox1->TabStop = false;
			this->groupBox1->Text = "Symbolizer Characteristics";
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
			this->lblPreview->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles^>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->lblPreview->BackColor = System::Drawing::Color::White;
			this->lblPreview->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;
			this->lblPreview->Location = gcnew System::Drawing::Point(312, 16);
			this->lblPreview->Name = "lblPreview";
			this->lblPreview->Size = gcnew System::Drawing::Size(164, 54);
			this->lblPreview->TabIndex = 4;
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
			this->ttHelp->SetToolTip(this->cmbScaleMode, "Geographic lines get wider as you zoom in and use map units for controling width." + "  Symbolic and simple keep the same width as you zoom.");
			this->cmbScaleMode->SelectedIndexChanged += gcnew System::EventHandler(this, &DetailedLineSymbolControl::cmbScaleMode_SelectedIndexChanged);
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Location = gcnew System::Drawing::Point(116, 104);
			this->label1->Name = "label1";
			this->label1->Size = gcnew System::Drawing::Size(68, 13);
			this->label1->TabIndex = 2;
			this->label1->Text = "Stroke &Type:";
			// 
			// tabStrokeProperties
			// 
			this->tabStrokeProperties->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles^>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom) | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->tabStrokeProperties->Controls->Add(this->tabSimple);
			this->tabStrokeProperties->Controls->Add(this->tabCartographic);
			this->tabStrokeProperties->Controls->Add(this->tabDash);
			this->tabStrokeProperties->Controls->Add(this->tabDecoration);
			this->tabStrokeProperties->Location = gcnew System::Drawing::Point(115, 131);
			this->tabStrokeProperties->Name = "tabStrokeProperties";
			this->tabStrokeProperties->SelectedIndex = 0;
			this->tabStrokeProperties->Size = gcnew System::Drawing::Size(481, 294);
			this->tabStrokeProperties->TabIndex = 4;
			// 
			// tabSimple
			// 
			this->tabSimple->AllowDrop = true;
			this->tabSimple->Controls->Add(this->label5);
			this->tabSimple->Controls->Add(this->label9);
			this->tabSimple->Controls->Add(this->cbColorSimple);
			this->tabSimple->Controls->Add(this->sldOpacitySimple);
			this->tabSimple->Controls->Add(this->cmbStrokeStyle);
			this->tabSimple->Controls->Add(this->label2);
			this->tabSimple->Controls->Add(this->dblWidth);
			this->tabSimple->Location = gcnew System::Drawing::Point(4, 22);
			this->tabSimple->Name = "tabSimple";
			this->tabSimple->Padding = gcnew System::Windows::Forms::Padding(3);
			this->tabSimple->Size = gcnew System::Drawing::Size(473, 268);
			this->tabSimple->TabIndex = 0;
			this->tabSimple->Text = "Simple Line";
			this->tabSimple->UseVisualStyleBackColor = true;
			// 
			// label5
			// 
			this->label5->AutoSize = true;
			this->label5->Location = gcnew System::Drawing::Point(221, 18);
			this->label5->Name = "label5";
			this->label5->Size = gcnew System::Drawing::Size(46, 13);
			this->label5->TabIndex = 1;
			this->label5->Text = "Opacity:";
			// 
			// label9
			// 
			this->label9->AutoSize = true;
			this->label9->Location = gcnew System::Drawing::Point(97, 18);
			this->label9->Name = "label9";
			this->label9->Size = gcnew System::Drawing::Size(34, 13);
			this->label9->TabIndex = 0;
			this->label9->Text = "Color:";
			// 
			// cbColorSimple
			// 
			this->cbColorSimple->BevelRadius = 6;
			this->cbColorSimple->Color = System::Drawing::Color::Blue;
			this->cbColorSimple->LaunchDialogOnClick = true;
			this->cbColorSimple->Location = gcnew System::Drawing::Point(123, 44);
			this->cbColorSimple->Name = "cbColorSimple";
			this->cbColorSimple->RoundingRadius = 15;
			this->cbColorSimple->Size = gcnew System::Drawing::Size(82, 52);
			this->cbColorSimple->TabIndex = 2;
			this->cbColorSimple->Text = "colorButton1";
			this->ttHelp->SetToolTip(this->cbColorSimple, "Click to change color");
			// 
			// sldOpacitySimple
			// 
			this->sldOpacitySimple->FlipRamp = false;
			this->sldOpacitySimple->FlipText = false;
			this->sldOpacitySimple->InvertRamp = false;
			this->sldOpacitySimple->Location = gcnew System::Drawing::Point(276, 44);
			this->sldOpacitySimple->Maximum = 1;
			this->sldOpacitySimple->MaximumColor = System::Drawing::Color::CornflowerBlue;
			this->sldOpacitySimple->Minimum = 0;
			this->sldOpacitySimple->MinimumColor = System::Drawing::Color::FromArgb((safe_cast<int>((safe_cast<System::Byte>(0)))), (safe_cast<int>((safe_cast<System::Byte>(0)))), (safe_cast<int>((safe_cast<System::Byte>(128)))), (safe_cast<int>((safe_cast<System::Byte>(0)))));
			this->sldOpacitySimple->Name = "sldOpacitySimple";
			this->sldOpacitySimple->NumberFormat = nullptr;
			this->sldOpacitySimple->Orientation = System::Windows::Forms::Orientation::Horizontal;
			this->sldOpacitySimple->RampRadius = 10.0F;
			this->sldOpacitySimple->RampText = "Opacity";
			this->sldOpacitySimple->RampTextAlignment = System::Drawing::ContentAlignment::BottomCenter;
			this->sldOpacitySimple->RampTextBehindRamp = true;
			this->sldOpacitySimple->RampTextColor = System::Drawing::Color::Black;
			this->sldOpacitySimple->RampTextFont = gcnew System::Drawing::Font("Microsoft Sans Serif", 15.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->sldOpacitySimple->ShowMaximum = true;
			this->sldOpacitySimple->ShowMinimum = true;
			this->sldOpacitySimple->ShowTicks = true;
			this->sldOpacitySimple->ShowValue = false;
			this->sldOpacitySimple->Size = gcnew System::Drawing::Size(120, 52);
			this->sldOpacitySimple->SliderColor = System::Drawing::Color::Blue;
			this->sldOpacitySimple->SliderRadius = 4.0F;
			this->sldOpacitySimple->TabIndex = 3;
			this->sldOpacitySimple->Text = "rampSlider1";
			this->sldOpacitySimple->TickColor = System::Drawing::Color::DarkGray;
			this->sldOpacitySimple->TickSpacing = 5.0F;
			this->ttHelp->SetToolTip(this->sldOpacitySimple, "Use the slider to adjust the opacity, with 0 being fully transparent and 1 being " + "fully opaque");
			this->sldOpacitySimple->Value = 0;
			// 
			// cmbStrokeStyle
			// 
			this->cmbStrokeStyle->FormattingEnabled = true;
			this->cmbStrokeStyle->Items->AddRange(gcnew array<System::Object^>(6) {"Solid", "Dash", "Dot", "Dash Dot", "Dash Dot Dot", "Custom"});
			this->cmbStrokeStyle->Location = gcnew System::Drawing::Point(205, 177);
			this->cmbStrokeStyle->Name = "cmbStrokeStyle";
			this->cmbStrokeStyle->Size = gcnew System::Drawing::Size(153, 21);
			this->cmbStrokeStyle->TabIndex = 6;
			this->ttHelp->SetToolTip(this->cmbStrokeStyle, "Allows some simpler dash styles.  For more complicated styles, select Cartographi" + "c strokes.");
			this->cmbStrokeStyle->SelectedIndexChanged += gcnew System::EventHandler(this, &DetailedLineSymbolControl::comboBox1_SelectedIndexChanged);
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Location = gcnew System::Drawing::Point(138, 180);
			this->label2->Name = "label2";
			this->label2->Size = gcnew System::Drawing::Size(61, 13);
			this->label2->TabIndex = 5;
			this->label2->Text = "&Dash Style:";
			// 
			// dblWidth
			// 
			this->dblWidth->BackColorInvalid = System::Drawing::Color::Salmon;
			this->dblWidth->BackColorRegular = System::Drawing::Color::Empty;
			this->dblWidth->Caption = "&Width:";
			this->dblWidth->InvalidHelp = "The value entered could not be correctly parsed into a valid double precision flo" +
				"ating point value.";
			this->dblWidth->IsValid = true;
			this->dblWidth->Location = gcnew System::Drawing::Point(132, 135);
			this->dblWidth->Name = "dblWidth";
			this->dblWidth->RegularHelp = "Enter a double precision floating point value.";
			this->dblWidth->Size = gcnew System::Drawing::Size(226, 27);
			this->dblWidth->TabIndex = 4;
			this->ttHelp->SetToolTip(this->dblWidth, "Set the width of the stroke.  The scale mode determines the measurement units.");
			this->dblWidth->Value = 0;
			this->dblWidth->TextChanged += gcnew System::EventHandler(this, &DetailedLineSymbolControl::dblWidth_TextChanged);
			// 
			// tabCartographic
			// 
			this->tabCartographic->Controls->Add(this->lblColorCartographic);
			this->tabCartographic->Controls->Add(this->lblOpacityCartographic);
			this->tabCartographic->Controls->Add(this->grpCaps);
			this->tabCartographic->Controls->Add(this->cbColorCartographic);
			this->tabCartographic->Controls->Add(this->sldOpacityCartographic);
			this->tabCartographic->Controls->Add(this->dblStrokeOffset);
			this->tabCartographic->Controls->Add(this->radLineJoin);
			this->tabCartographic->Controls->Add(this->dblWidthCartographic);
			this->tabCartographic->Location = gcnew System::Drawing::Point(4, 22);
			this->tabCartographic->Name = "tabCartographic";
			this->tabCartographic->Padding = gcnew System::Windows::Forms::Padding(3);
			this->tabCartographic->Size = gcnew System::Drawing::Size(473, 268);
			this->tabCartographic->TabIndex = 1;
			this->tabCartographic->Text = "Cartographic Line";
			this->tabCartographic->UseVisualStyleBackColor = true;
			// 
			// lblColorCartographic
			// 
			this->lblColorCartographic->AutoSize = true;
			this->lblColorCartographic->Location = gcnew System::Drawing::Point(55, 20);
			this->lblColorCartographic->Name = "lblColorCartographic";
			this->lblColorCartographic->Size = gcnew System::Drawing::Size(34, 13);
			this->lblColorCartographic->TabIndex = 0;
			this->lblColorCartographic->Text = "Color:";
			// 
			// lblOpacityCartographic
			// 
			this->lblOpacityCartographic->AutoSize = true;
			this->lblOpacityCartographic->Location = gcnew System::Drawing::Point(221, 20);
			this->lblOpacityCartographic->Name = "lblOpacityCartographic";
			this->lblOpacityCartographic->Size = gcnew System::Drawing::Size(46, 13);
			this->lblOpacityCartographic->TabIndex = 1;
			this->lblOpacityCartographic->Text = "Opacity:";
			// 
			// grpCaps
			// 
			this->grpCaps->Controls->Add(this->lblStartCap);
			this->grpCaps->Controls->Add(this->cmbEndCap);
			this->grpCaps->Controls->Add(this->label4);
			this->grpCaps->Controls->Add(this->cmbStartCap);
			this->grpCaps->Location = gcnew System::Drawing::Point(68, 159);
			this->grpCaps->Name = "grpCaps";
			this->grpCaps->Size = gcnew System::Drawing::Size(202, 89);
			this->grpCaps->TabIndex = 6;
			this->grpCaps->TabStop = false;
			this->grpCaps->Text = "Line Caps";
			this->ttHelp->SetToolTip(this->grpCaps, "Controls how the end caps are drawn.");
			// 
			// lblStartCap
			// 
			this->lblStartCap->AutoSize = true;
			this->lblStartCap->Location = gcnew System::Drawing::Point(6, 26);
			this->lblStartCap->Name = "lblStartCap";
			this->lblStartCap->Size = gcnew System::Drawing::Size(54, 13);
			this->lblStartCap->TabIndex = 0;
			this->lblStartCap->Text = "&Start Cap:";
			// 
			// cmbEndCap
			// 
			this->cmbEndCap->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbEndCap->FormattingEnabled = true;
			this->cmbEndCap->Location = gcnew System::Drawing::Point(66, 53);
			this->cmbEndCap->Name = "cmbEndCap";
			this->cmbEndCap->Size = gcnew System::Drawing::Size(121, 21);
			this->cmbEndCap->TabIndex = 3;
			this->ttHelp->SetToolTip(this->cmbEndCap, "Controls how the end cap is drawn.");
			this->cmbEndCap->SelectedIndexChanged += gcnew System::EventHandler(this, &DetailedLineSymbolControl::cmbEndCap_SelectedIndexChanged);
			// 
			// label4
			// 
			this->label4->AutoSize = true;
			this->label4->Location = gcnew System::Drawing::Point(6, 56);
			this->label4->Name = "label4";
			this->label4->Size = gcnew System::Drawing::Size(51, 13);
			this->label4->TabIndex = 2;
			this->label4->Text = "&End Cap:";
			// 
			// cmbStartCap
			// 
			this->cmbStartCap->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbStartCap->FormattingEnabled = true;
			this->cmbStartCap->Location = gcnew System::Drawing::Point(66, 23);
			this->cmbStartCap->Name = "cmbStartCap";
			this->cmbStartCap->Size = gcnew System::Drawing::Size(121, 21);
			this->cmbStartCap->TabIndex = 1;
			this->ttHelp->SetToolTip(this->cmbStartCap, "Controls how the start cap is drawn.");
			this->cmbStartCap->SelectedIndexChanged += gcnew System::EventHandler(this, &DetailedLineSymbolControl::cmbStartCap_SelectedIndexChanged);
			// 
			// cbColorCartographic
			// 
			this->cbColorCartographic->BevelRadius = 6;
			this->cbColorCartographic->Color = System::Drawing::Color::Blue;
			this->cbColorCartographic->LaunchDialogOnClick = true;
			this->cbColorCartographic->Location = gcnew System::Drawing::Point(116, 25);
			this->cbColorCartographic->Name = "cbColorCartographic";
			this->cbColorCartographic->RoundingRadius = 15;
			this->cbColorCartographic->Size = gcnew System::Drawing::Size(82, 52);
			this->cbColorCartographic->TabIndex = 3;
			this->cbColorCartographic->Text = "colorButton1";
			this->ttHelp->SetToolTip(this->cbColorCartographic, "Click to change color");
			// 
			// sldOpacityCartographic
			// 
			this->sldOpacityCartographic->FlipRamp = false;
			this->sldOpacityCartographic->FlipText = false;
			this->sldOpacityCartographic->InvertRamp = false;
			this->sldOpacityCartographic->Location = gcnew System::Drawing::Point(283, 20);
			this->sldOpacityCartographic->Maximum = 1;
			this->sldOpacityCartographic->MaximumColor = System::Drawing::Color::CornflowerBlue;
			this->sldOpacityCartographic->Minimum = 0;
			this->sldOpacityCartographic->MinimumColor = System::Drawing::Color::FromArgb((safe_cast<int>((safe_cast<System::Byte>(0)))), (safe_cast<int>((safe_cast<System::Byte>(0)))), (safe_cast<int>((safe_cast<System::Byte>(128)))), (safe_cast<int>((safe_cast<System::Byte>(0)))));
			this->sldOpacityCartographic->Name = "sldOpacityCartographic";
			this->sldOpacityCartographic->NumberFormat = nullptr;
			this->sldOpacityCartographic->Orientation = System::Windows::Forms::Orientation::Horizontal;
			this->sldOpacityCartographic->RampRadius = 10.0F;
			this->sldOpacityCartographic->RampText = "Opacity";
			this->sldOpacityCartographic->RampTextAlignment = System::Drawing::ContentAlignment::BottomCenter;
			this->sldOpacityCartographic->RampTextBehindRamp = true;
			this->sldOpacityCartographic->RampTextColor = System::Drawing::Color::Black;
			this->sldOpacityCartographic->RampTextFont = gcnew System::Drawing::Font("Microsoft Sans Serif", 15.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->sldOpacityCartographic->ShowMaximum = true;
			this->sldOpacityCartographic->ShowMinimum = true;
			this->sldOpacityCartographic->ShowTicks = true;
			this->sldOpacityCartographic->ShowValue = false;
			this->sldOpacityCartographic->Size = gcnew System::Drawing::Size(120, 52);
			this->sldOpacityCartographic->SliderColor = System::Drawing::Color::Blue;
			this->sldOpacityCartographic->SliderRadius = 4.0F;
			this->sldOpacityCartographic->TabIndex = 2;
			this->sldOpacityCartographic->Text = "rampSlider2";
			this->sldOpacityCartographic->TickColor = System::Drawing::Color::DarkGray;
			this->sldOpacityCartographic->TickSpacing = 5.0F;
			this->ttHelp->SetToolTip(this->sldOpacityCartographic, "Use the slider to change opacity");
			this->sldOpacityCartographic->Value = 0;
			// 
			// dblStrokeOffset
			// 
			this->dblStrokeOffset->BackColorInvalid = System::Drawing::Color::Salmon;
			this->dblStrokeOffset->BackColorRegular = System::Drawing::Color::Empty;
			this->dblStrokeOffset->Caption = "&Offset:";
			this->dblStrokeOffset->InvalidHelp = "The value entered could not be correctly parsed into a valid double precision flo" +
				"ating point value.";
			this->dblStrokeOffset->IsValid = true;
			this->dblStrokeOffset->Location = gcnew System::Drawing::Point(68, 93);
			this->dblStrokeOffset->Name = "dblStrokeOffset";
			this->dblStrokeOffset->RegularHelp = "Enter a double precision floating point value.";
			this->dblStrokeOffset->Size = gcnew System::Drawing::Size(191, 27);
			this->dblStrokeOffset->TabIndex = 4;
			this->dblStrokeOffset->Value = 0;
			// 
			// radLineJoin
			// 
			this->radLineJoin->Location = gcnew System::Drawing::Point(328, 151);
			this->radLineJoin->Name = "radLineJoin";
			this->radLineJoin->Size = gcnew System::Drawing::Size(76, 97);
			this->radLineJoin->TabIndex = 7;
			this->ttHelp->SetToolTip(this->radLineJoin, "Controls how the joints are drawn connecting two segments.");
			this->radLineJoin->Value = TopoGraphicxGIS::Drawing::LineJoinTypes::Round;
			this->radLineJoin->ValueChanged += gcnew System::EventHandler(this, &DetailedLineSymbolControl::radLineJoin_ValueChanged);
			// 
			// dblWidthCartographic
			// 
			this->dblWidthCartographic->BackColorInvalid = System::Drawing::Color::Salmon;
			this->dblWidthCartographic->BackColorRegular = System::Drawing::Color::Empty;
			this->dblWidthCartographic->Caption = "&Width:";
			this->dblWidthCartographic->InvalidHelp = "The value entered could not be correctly parsed into a valid double precision flo" +
				"ating point value.";
			this->dblWidthCartographic->IsValid = true;
			this->dblWidthCartographic->Location = gcnew System::Drawing::Point(68, 126);
			this->dblWidthCartographic->Name = "dblWidthCartographic";
			this->dblWidthCartographic->RegularHelp = "Enter a double precision floating point value.";
			this->dblWidthCartographic->Size = gcnew System::Drawing::Size(191, 27);
			this->dblWidthCartographic->TabIndex = 5;
			this->ttHelp->SetToolTip(this->dblWidthCartographic, "The width of this stroke, the Scale Mode determines if the units are pixel or geo" + "graphic.");
			this->dblWidthCartographic->Value = 0;
			this->dblWidthCartographic->TextChanged += gcnew System::EventHandler(this, &DetailedLineSymbolControl::dblWidthCartographic_TextChanged);
			// 
			// tabDash
			// 
			this->tabDash->Controls->Add(this->dashControl1);
			this->tabDash->Location = gcnew System::Drawing::Point(4, 22);
			this->tabDash->Name = "tabDash";
			this->tabDash->Padding = gcnew System::Windows::Forms::Padding(3);
			this->tabDash->Size = gcnew System::Drawing::Size(473, 268);
			this->tabDash->TabIndex = 2;
			this->tabDash->Text = "Template";
			this->tabDash->UseVisualStyleBackColor = true;
			// 
			// dashControl1
			// 
			this->dashControl1->BlockSize = gcnew System::Drawing::SizeF(10.0F, 10.0F);
			this->dashControl1->ButtonDownDarkColor = System::Drawing::SystemColors::ControlDark;
			this->dashControl1->ButtonDownLitColor = System::Drawing::SystemColors::ActiveCaption;
			this->dashControl1->ButtonUpDarkColor = System::Drawing::SystemColors::Control;
			this->dashControl1->ButtonUpLitColor = System::Drawing::SystemColors::GradientInactiveCaption;
			this->dashControl1->Dock = System::Windows::Forms::DockStyle::Fill;
			this->dashControl1->HorizontalSlider->Color = System::Drawing::Color::Blue;
			this->dashControl1->HorizontalSlider->Image = nullptr;
			this->dashControl1->HorizontalSlider->Position = (safe_cast<System::Drawing::PointF^>(resources->GetObject("resource.Position")));
			this->dashControl1->HorizontalSlider->Size = gcnew System::Drawing::SizeF(10.0F, 15.0F);
			this->dashControl1->HorizontalSlider->Visible = true;
			this->dashControl1->LineColor = System::Drawing::Color::Red;
			this->dashControl1->LineWidth = 0;
			this->dashControl1->Location = gcnew System::Drawing::Point(3, 3);
			this->dashControl1->Name = "dashControl1";
			this->dashControl1->Size = gcnew System::Drawing::Size(467, 262);
			this->dashControl1->TabIndex = 0;
			this->dashControl1->Text = "dashControl1";
			this->ttHelp->SetToolTip(this->dashControl1, "Design the combination of dash and contour patterns for custom shapes.");
			this->dashControl1->VerticalSlider->Color = System::Drawing::Color::Lime;
			this->dashControl1->VerticalSlider->Image = nullptr;
			this->dashControl1->VerticalSlider->Position = (safe_cast<System::Drawing::PointF^>(resources->GetObject("resource.Position1")));
			this->dashControl1->VerticalSlider->Size = gcnew System::Drawing::SizeF(15.0F, 10.0F);
			this->dashControl1->VerticalSlider->Visible = true;
			// 
			// tabDecoration
			// 
			this->tabDecoration->Controls->Add(this->dblOffset);
			this->tabDecoration->Controls->Add(this->ccDecorations);
			this->tabDecoration->Controls->Add(this->btnEdit);
			this->tabDecoration->Controls->Add(this->label6);
			this->tabDecoration->Controls->Add(this->lblDecorationPreview);
			this->tabDecoration->Controls->Add(this->lblNumberOfPositions);
			this->tabDecoration->Controls->Add(this->nudDecorationCount);
			this->tabDecoration->Controls->Add(this->grpRotation);
			this->tabDecoration->Controls->Add(this->grpFlip);
			this->tabDecoration->Location = gcnew System::Drawing::Point(4, 22);
			this->tabDecoration->Name = "tabDecoration";
			this->tabDecoration->Padding = gcnew System::Windows::Forms::Padding(3);
			this->tabDecoration->Size = gcnew System::Drawing::Size(473, 268);
			this->tabDecoration->TabIndex = 3;
			this->tabDecoration->Text = "Line Decorations";
			this->tabDecoration->UseVisualStyleBackColor = true;
			// 
			// dblOffset
			// 
			this->dblOffset->BackColorInvalid = System::Drawing::Color::Salmon;
			this->dblOffset->BackColorRegular = System::Drawing::Color::Empty;
			this->dblOffset->Caption = "Offset:";
			this->dblOffset->InvalidHelp = "The value entered could not be correctly parsed into a valid double precision flo" +
				"ating point value.";
			this->dblOffset->IsValid = true;
			this->dblOffset->Location = gcnew System::Drawing::Point(124, 146);
			this->dblOffset->Name = "dblOffset";
			this->dblOffset->RegularHelp = "Enter a double precision floating point value.";
			this->dblOffset->Size = gcnew System::Drawing::Size(164, 27);
			this->dblOffset->TabIndex = 5;
			this->dblOffset->Value = 0;
			// 
			// ccDecorations
			// 
			this->ccDecorations->Location = gcnew System::Drawing::Point(8, 9);
			this->ccDecorations->Name = "ccDecorations";
			this->ccDecorations->Size = gcnew System::Drawing::Size(103, 249);
			this->ccDecorations->TabIndex = 0;
			this->ttHelp->SetToolTip(this->ccDecorations, "Lists the decorations, where the top decoration is drawn last.");
			// 
			// btnEdit
			// 
			this->btnEdit->Location = gcnew System::Drawing::Point(417, 176);
			this->btnEdit->Name = "btnEdit";
			this->btnEdit->Size = gcnew System::Drawing::Size(46, 23);
			this->btnEdit->TabIndex = 7;
			this->btnEdit->Text = "&Edit";
			this->btnEdit->UseVisualStyleBackColor = true;
			this->btnEdit->Click += gcnew System::EventHandler(this, &DetailedLineSymbolControl::btnEdit_Click);
			// 
			// label6
			// 
			this->label6->AutoSize = true;
			this->label6->Location = gcnew System::Drawing::Point(315, 19);
			this->label6->Name = "label6";
			this->label6->Size = gcnew System::Drawing::Size(44, 13);
			this->label6->TabIndex = 1;
			this->label6->Text = "Symbol:";
			// 
			// lblDecorationPreview
			// 
			this->lblDecorationPreview->BackColor = System::Drawing::Color::White;
			this->lblDecorationPreview->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;
			this->lblDecorationPreview->Location = gcnew System::Drawing::Point(311, 43);
			this->lblDecorationPreview->Name = "lblDecorationPreview";
			this->lblDecorationPreview->Size = gcnew System::Drawing::Size(152, 130);
			this->lblDecorationPreview->TabIndex = 6;
			this->ttHelp->SetToolTip(this->lblDecorationPreview, "A preview of the decoration symbol itself.");
			// 
			// lblNumberOfPositions
			// 
			this->lblNumberOfPositions->AutoSize = true;
			this->lblNumberOfPositions->Location = gcnew System::Drawing::Point(121, 29);
			this->lblNumberOfPositions->Name = "lblNumberOfPositions";
			this->lblNumberOfPositions->Size = gcnew System::Drawing::Size(104, 13);
			this->lblNumberOfPositions->TabIndex = 2;
			this->lblNumberOfPositions->Text = "&Number of Positions:";
			// 
			// nudDecorationCount
			// 
			this->nudDecorationCount->Location = gcnew System::Drawing::Point(231, 27);
			this->nudDecorationCount->Maximum = System::Decimal(gcnew array<int>(4) {999, 0, 0, 0});
			this->nudDecorationCount->Name = "nudDecorationCount";
			this->nudDecorationCount->Size = gcnew System::Drawing::Size(57, 20);
			this->nudDecorationCount->TabIndex = 3;
			this->ttHelp->SetToolTip(this->nudDecorationCount, "The first two are drawn on the start and end locations.  After that, the line is " + "divided evenly.");
			this->nudDecorationCount->ValueChanged += gcnew System::EventHandler(this, &DetailedLineSymbolControl::nudDecorationCount_ValueChanged);
			// 
			// grpRotation
			// 
			this->grpRotation->Controls->Add(this->radRotationFixed);
			this->grpRotation->Controls->Add(this->radRotationWithLine);
			this->grpRotation->Location = gcnew System::Drawing::Point(117, 188);
			this->grpRotation->Name = "grpRotation";
			this->grpRotation->Size = gcnew System::Drawing::Size(227, 70);
			this->grpRotation->TabIndex = 8;
			this->grpRotation->TabStop = false;
			this->grpRotation->Text = "Rotation";
			// 
			// radRotationFixed
			// 
			this->radRotationFixed->AutoSize = true;
			this->radRotationFixed->Location = gcnew System::Drawing::Point(16, 42);
			this->radRotationFixed->Name = "radRotationFixed";
			this->radRotationFixed->Size = gcnew System::Drawing::Size(190, 17);
			this->radRotationFixed->TabIndex = 1;
			this->radRotationFixed->TabStop = true;
			this->radRotationFixed->Text = "&Keep symbol at fixed angle to page";
			this->ttHelp->SetToolTip(this->radRotationFixed, "The basic symbol is always drawn.");
			this->radRotationFixed->UseVisualStyleBackColor = true;
			// 
			// radRotationWithLine
			// 
			this->radRotationWithLine->AutoSize = true;
			this->radRotationWithLine->Location = gcnew System::Drawing::Point(16, 19);
			this->radRotationWithLine->Name = "radRotationWithLine";
			this->radRotationWithLine->Size = gcnew System::Drawing::Size(182, 17);
			this->radRotationWithLine->TabIndex = 0;
			this->radRotationWithLine->TabStop = true;
			this->radRotationWithLine->Text = "&Rotate symbol to follow line angle";
			this->ttHelp->SetToolTip(this->radRotationWithLine, "The basic symbol is drawn when the line is going west to east.");
			this->radRotationWithLine->UseVisualStyleBackColor = true;
			this->radRotationWithLine->CheckedChanged += gcnew System::EventHandler(this, &DetailedLineSymbolControl::radRotationWithLine_CheckedChanged);
			// 
			// grpFlip
			// 
			this->grpFlip->Controls->Add(this->chkFlipFirst);
			this->grpFlip->Controls->Add(this->chkFlipAll);
			this->grpFlip->Location = gcnew System::Drawing::Point(166, 58);
			this->grpFlip->Name = "grpFlip";
			this->grpFlip->Size = gcnew System::Drawing::Size(102, 82);
			this->grpFlip->TabIndex = 4;
			this->grpFlip->TabStop = false;
			this->grpFlip->Text = "Flip";
			this->ttHelp->SetToolTip(this->grpFlip, "Controls how to flip the symbols.");
			// 
			// chkFlipFirst
			// 
			this->chkFlipFirst->AutoSize = true;
			this->chkFlipFirst->Location = gcnew System::Drawing::Point(16, 48);
			this->chkFlipFirst->Name = "chkFlipFirst";
			this->chkFlipFirst->Size = gcnew System::Drawing::Size(64, 17);
			this->chkFlipFirst->TabIndex = 1;
			this->chkFlipFirst->Text = "Flip &First";
			this->chkFlipFirst->UseVisualStyleBackColor = true;
			this->chkFlipFirst->CheckedChanged += gcnew System::EventHandler(this, &DetailedLineSymbolControl::chkFlipFirst_CheckedChanged);
			// 
			// chkFlipAll
			// 
			this->chkFlipAll->AutoSize = true;
			this->chkFlipAll->Location = gcnew System::Drawing::Point(16, 25);
			this->chkFlipAll->Name = "chkFlipAll";
			this->chkFlipAll->Size = gcnew System::Drawing::Size(56, 17);
			this->chkFlipAll->TabIndex = 0;
			this->chkFlipAll->Text = "Flip &All";
			this->chkFlipAll->UseVisualStyleBackColor = true;
			this->chkFlipAll->CheckedChanged += gcnew System::EventHandler(this, &DetailedLineSymbolControl::chkFlipAll_CheckedChanged);
			// 
			// ccStrokes
			// 
			this->ccStrokes->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles^>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom) | System::Windows::Forms::AnchorStyles::Left)));
			this->ccStrokes->Location = gcnew System::Drawing::Point(3, 9);
			this->ccStrokes->Name = "ccStrokes";
			this->ccStrokes->Size = gcnew System::Drawing::Size(105, 416);
			this->ccStrokes->TabIndex = 0;
			this->ttHelp->SetToolTip(this->ccStrokes, "Lists the strokes, where the top stroke is drawn last.");
			// 
			// DetailedLineSymbolControl
			// 
			this->AutoScaleDimensions = gcnew System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->Controls->Add(this->ccStrokes);
			this->Controls->Add(this->tabStrokeProperties);
			this->Controls->Add(this->label1);
			this->Controls->Add(this->groupBox1);
			this->Controls->Add(this->cmbStrokeType);
			this->Name = "DetailedLineSymbolControl";
			this->Size = gcnew System::Drawing::Size(599, 428);
			this->groupBox1->ResumeLayout(false);
			this->groupBox1->PerformLayout();
			this->tabStrokeProperties->ResumeLayout(false);
			this->tabSimple->ResumeLayout(false);
			this->tabSimple->PerformLayout();
			this->tabCartographic->ResumeLayout(false);
			this->tabCartographic->PerformLayout();
			this->grpCaps->ResumeLayout(false);
			this->grpCaps->PerformLayout();
			this->tabDash->ResumeLayout(false);
			this->tabDecoration->ResumeLayout(false);
			this->tabDecoration->PerformLayout();
			(safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudDecorationCount))->EndInit();
			this->grpRotation->ResumeLayout(false);
			this->grpRotation->PerformLayout();
			this->grpFlip->ResumeLayout(false);
			this->grpFlip->PerformLayout();
			this->ResumeLayout(false);
			this->PerformLayout();

		}

		void DetailedLineSymbolControl::radLineJoin_ValueChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			if (ccStrokes->SelectedStroke == nullptr)
			{
				return;
			}
			IStroke ^stroke = ccStrokes->SelectedStroke;
			ICartographicStroke ^cs = dynamic_cast<ICartographicStroke^>(stroke);
			if (cs != nullptr)
			{
				cs->JoinType = radLineJoin->Value;
			}
			UpdatePreview();
		}

		DetailedLineSymbolControl::DetailedLineSymbolControl()
		{
			_original = gcnew LineSymbolizer();
			_symbolizer = gcnew LineSymbolizer();
			Configure();
		}

		DetailedLineSymbolControl::DetailedLineSymbolControl(ILineSymbolizer ^original)
		{
			_original = original;
			_symbolizer = original->Copy();
			Configure();
		}

		DetailedLineSymbolControl::DetailedLineSymbolControl(ILineSymbolizer ^original, ILineSymbolizer ^displayed)
		{
			_symbolizer = displayed;
			_original = original;
			Configure();
		}

		void DetailedLineSymbolControl::Configure()
		{

			InitializeComponent();

			ccStrokes->Strokes = _symbolizer->Strokes;
			ccStrokes->AddClicked += gcnew System::EventHandler(this, &DetailedLineSymbolControl::ccStrokes_AddClicked);
			ccStrokes->SelectedItemChanged += gcnew System::EventHandler(this, &DetailedLineSymbolControl::ccStrokes_SelectedItemChanged);
			ccStrokes->ListChanged += gcnew System::EventHandler(this, &DetailedLineSymbolControl::ccStrokes_ListChanged);

			ccDecorations->AddClicked += gcnew System::EventHandler(this, &DetailedLineSymbolControl::ccDecorations_AddClicked);
			ccDecorations->SelectedItemChanged += gcnew System::EventHandler(this, &DetailedLineSymbolControl::ccDecorations_SelectedItemChanged);
			ccDecorations->ListChanged += gcnew System::EventHandler(this, &DetailedLineSymbolControl::ccDecorations_ListChanged);

			lblPreview->Paint += lblPreview_Paint;
			lblDecorationPreview->Paint += lblDecorationPreview_Paint;
			dashControl1->PatternChanged += gcnew System::EventHandler(this, &DetailedLineSymbolControl::dashControl1_PatternChanged);
			dblWidthCartographic->TextChanged += gcnew System::EventHandler(this, &DetailedLineSymbolControl::dblWidthCartographic_TextChanged);
			cbColorCartographic->ColorChanged += gcnew System::EventHandler(this, &DetailedLineSymbolControl::cbColorCartographic_ColorChanged);
			cbColorSimple->ColorChanged += gcnew System::EventHandler(this, &DetailedLineSymbolControl::cbColorSimple_ColorChanged);

			cmbScaleMode->SelectedItem = _symbolizer->ScaleMode.ToString();
			chkSmoothing->Checked = _symbolizer->Smoothing;
			dblOffset->TextChanged += gcnew System::EventHandler(this, &DetailedLineSymbolControl::dblOffset_TextChanged);
			dblStrokeOffset->TextChanged += gcnew System::EventHandler(this, &DetailedLineSymbolControl::dblStrokeOffset_TextChanged);
			sldOpacitySimple->ValueChanged += gcnew System::EventHandler(this, &DetailedLineSymbolControl::sldOpacitySimple_ValueChanged);
			sldOpacityCartographic->ValueChanged += gcnew System::EventHandler(this, &DetailedLineSymbolControl::sldOpacityCartographic_ValueChanged);
			if (_symbolizer != nullptr && _symbolizer->Strokes != nullptr && _symbolizer->Strokes->Count > 0)
			{
				ccStrokes->SelectedStroke = _symbolizer->Strokes[0];
			}


		}

		void DetailedLineSymbolControl::cbColorSimple_ColorChanged(Object ^sender, EventArgs ^e)
		{
			SetColor(cbColorSimple->Color);
		}

		void DetailedLineSymbolControl::cbColorCartographic_ColorChanged(Object ^sender, EventArgs ^e)
		{
			SetColor(cbColorCartographic->Color);
		}

		void DetailedLineSymbolControl::sldOpacityCartographic_ValueChanged(Object ^sender, EventArgs ^e)
		{
			UpdateOpacity(safe_cast<float>(sldOpacityCartographic->Value));
		}

		void DetailedLineSymbolControl::sldOpacitySimple_ValueChanged(Object ^sender, EventArgs ^e)
		{
			UpdateOpacity(safe_cast<float>(sldOpacitySimple->Value));
		}

		void DetailedLineSymbolControl::UpdateOpacity(float value)
		{
			if (_ignoreChanges)
			{
				return;
			}
			IStroke ^stroke = ccStrokes->SelectedStroke;
			if (stroke == nullptr)
			{
				return;
			}
			ISimpleStroke ^ss = dynamic_cast<ISimpleStroke^>(stroke);
			if (ss != nullptr)
			{
				if (ss->Opacity != value)
				{
					ss->Opacity = value;
					cbColorSimple->Color = ss->Color;
					cbColorCartographic->Color = ss->Color;
				}
			}

		}

		void DetailedLineSymbolControl::dblStrokeOffset_TextChanged(Object ^sender, EventArgs ^e)
		{
			if (ccStrokes == nullptr)
			{
				return;
			}
			ICartographicStroke ^cs = dynamic_cast<ICartographicStroke^>(ccStrokes->SelectedStroke);
			if (cs == nullptr)
			{
				return;
			}
			cs->Offset = safe_cast<float>(dblStrokeOffset->Value);
			UpdatePreview();
		}

		void DetailedLineSymbolControl::dblOffset_TextChanged(Object ^sender, EventArgs ^e)
		{
			if (ccDecorations->SelectedDecoration == nullptr)
			{
				return;
			}
			ccDecorations->SelectedDecoration->Offset = dblOffset->Value;
			UpdatePreview();
		}

		void DetailedLineSymbolControl::lblDecorationPreview_Paint(Object ^sender, PaintEventArgs ^e)
		{
			UpdateDecorationPreview(e->Graphics);
		}

		void DetailedLineSymbolControl::ccDecorations_ListChanged(Object ^sender, EventArgs ^e)
		{
			UpdatePreview();
		}

		void DetailedLineSymbolControl::ccDecorations_SelectedItemChanged(Object ^sender, EventArgs ^e)
		{
			if (ccDecorations->SelectedDecoration != nullptr)
			{
				UpdateDecorationControls();
			}
			UpdatePreview();
		}

		void DetailedLineSymbolControl::ccDecorations_AddClicked(Object ^sender, EventArgs ^e)
		{
			ICartographicStroke ^currentStroke = dynamic_cast<ICartographicStroke^>(ccStrokes->SelectedStroke);
			if (currentStroke != nullptr)
			{
				LineDecoration ^decoration = gcnew LineDecoration();
				currentStroke->Decorations->Add(decoration);
				ccDecorations->RefreshList();
				ccDecorations->SelectedDecoration = decoration;
			}
		}

		void DetailedLineSymbolControl::dblWidthCartographic_TextChanged(Object ^sender, EventArgs ^e)
		{
			UpdateWidth(dblWidthCartographic->Value);
		}

		void DetailedLineSymbolControl::LoadLineCaps()
		{
			Array ^names = Enum::GetValues(LineCap::typeid);
			for each (Object ^name in names)
			{
				cmbEndCap->Items->Add(name);
				cmbStartCap->Items->Add(name);
			}
		}

		void DetailedLineSymbolControl::dashControl1_PatternChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			IStroke ^stroke = ccStrokes->SelectedStroke;
			if (stroke == nullptr)
			{
				return;
			}
			ICartographicStroke ^cs = dynamic_cast<ICartographicStroke^>(stroke);
			if (cs != nullptr)
			{
				cs->DashStyle = DashStyle::Custom;
				cs->DashPattern = dashControl1->GetDashPattern();
				cs->DashButtons = dashControl1->DashButtons;
				cs->CompoundButtons = dashControl1->CompoundButtons;
				cs->CompoundArray = dashControl1->GetCompoundArray();
				cs->Width = cs->CompoundButtons->Length;
			}
			UpdatePreview();
		}

		void DetailedLineSymbolControl::ccStrokes_ListChanged(Object ^sender, EventArgs ^e)
		{
			UpdatePreview();
		}

		void DetailedLineSymbolControl::lblPreview_Paint(Object ^sender, PaintEventArgs ^e)
		{
			UpdatePreview(e->Graphics);
		}

		void DetailedLineSymbolControl::Initialize(ILineSymbolizer ^original)
		{
			_original = original;
			_symbolizer = original->Copy();
			ccStrokes->Strokes = _symbolizer->Strokes;
			ccStrokes->RefreshList();
			if (_symbolizer->Strokes->Count > 0)
			{
				ccStrokes->SelectedStroke = _symbolizer->Strokes[0];
			}
			UpdatePreview();
			UpdateStrokeControls();
		}

		void DetailedLineSymbolControl::UpdateStrokeControls()
		{
			_ignoreChanges = true;
			ICartographicStroke ^cs = dynamic_cast<ICartographicStroke^>(ccStrokes->SelectedStroke);
			if (cs != nullptr)
			{
				cmbStrokeType->SelectedItem = "Cartographic";
				if (tabStrokeProperties->TabPages->Contains(tabSimple))
				{
					tabStrokeProperties->TabPages->Remove(tabSimple);
				}
				if (tabStrokeProperties->TabPages->Contains(tabCartographic) == false)
				{
					tabStrokeProperties->TabPages->Add(tabCartographic);
				}
				if (tabStrokeProperties->TabPages->Contains(tabDash) == false)
				{
					tabStrokeProperties->TabPages->Add(tabDash);
				}
				if (tabStrokeProperties->TabPages->Contains(tabDecoration) == false)
				{
					tabStrokeProperties->TabPages->Add(tabDecoration);
				}

				// Cartographic Tab Page
				if (cmbStartCap->Items->Count == 0)
				{
					LoadLineCaps();
				}
				cmbStartCap->SelectedIndex = safe_cast<int>(cs->StartCap);
				cmbEndCap->SelectedIndex = safe_cast<int>(cs->EndCap);
				radLineJoin->Value = cs->JoinType;
				dblStrokeOffset->Value = cs->Offset;


				// Template Tab Page
				dashControl1->SetPattern(cs);
				dashControl1->Invalidate();

				// Decoration Tab Page
				ccDecorations->Decorations = cs->Decorations;
				if (cs->Decorations != nullptr && cs->Decorations->Count > 0)
				{
					ccDecorations->SelectedDecoration = cs->Decorations[0];
				}

			}
			else
			{
				cmbStrokeType->SelectedItem = "Simple";
				if (tabStrokeProperties->TabPages->Contains(tabDash))
				{
					tabStrokeProperties->TabPages->Remove(tabDash);
				}
				if (tabStrokeProperties->TabPages->Contains(tabCartographic))
				{
					tabStrokeProperties->TabPages->Remove(tabCartographic);
				}
				if (tabStrokeProperties->TabPages->Contains(tabDecoration))
				{
					tabStrokeProperties->TabPages->Remove(tabDecoration);
				}
				if (tabStrokeProperties->TabPages->Contains(tabSimple) == false)
				{
					tabStrokeProperties->TabPages->Add(tabSimple);
				}

			}
			ISimpleStroke ^ss = dynamic_cast<ISimpleStroke^>(ccStrokes->SelectedStroke);
			if (ss != nullptr)
			{
				// Simple Tab Page
				cbColorSimple->Color = ss->Color;
				cbColorCartographic->Color = ss->Color;
				dblWidthCartographic->Value = ss->Width;
				dblWidth->Value = ss->Width;
				cmbStrokeStyle->SelectedIndex = safe_cast<int>(ss->DashStyle);
				sldOpacityCartographic->MaximumColor = Color::FromArgb(255, ss->Color.R, ss->Color.G, ss->Color.B);
				sldOpacitySimple->MaximumColor = Color::FromArgb(255, ss->Color.R, ss->Color.G, ss->Color.B);
				sldOpacitySimple->Value = ss->Opacity;
				sldOpacityCartographic->Value = ss->Opacity;
				sldOpacityCartographic->Invalidate();
				sldOpacitySimple->Invalidate();
			}

			_ignoreChanges = false;
		}

		ILineSymbolizer ^DetailedLineSymbolControl::Symbolizer::get()
		{
			return _symbolizer;
		}

		void DetailedLineSymbolControl::Symbolizer::set(ILineSymbolizer ^value)
		{
			if (value != nullptr)
			{
				Initialize(value);
			}
		}

		void DetailedLineSymbolControl::ApplyChanges()
		{
			OnApplyChanges();
		}

		void DetailedLineSymbolControl::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void DetailedLineSymbolControl::OnAddToCustomSymbols()
		{
			AddToCustomSymbols(this, gcnew LineSymbolizerEventArgs(_symbolizer));
		}

		void DetailedLineSymbolControl::OnApplyChanges()
		{
			_original->CopyProperties(_symbolizer);
			ChangesApplied(this, gcnew EventArgs());
		}

		void DetailedLineSymbolControl::dblWidth_TextChanged(Object ^sender, EventArgs ^e)
		{
			UpdateWidth(dblWidth->Value);
		}

		void DetailedLineSymbolControl::UpdateWidth(double value)
		{
			if (_ignoreChanges)
			{
				return;
			}
			IStroke ^stroke = ccStrokes->SelectedStroke;
			if (stroke == nullptr)
			{
				return;
			}
			ISimpleStroke ^ss = dynamic_cast<ISimpleStroke^>(stroke);
			if (ss != nullptr)
			{
				ss->Width = dblWidth->Value;
			}
			// only call if changed, or else we will create an infinite loop here
			if (dblWidth->Value != value)
			{
				dblWidth->Value = value;
			}
			if (dblWidthCartographic->Value != value)
			{
				dblWidthCartographic->Value = value;
			}
			UpdatePreview();
		}

		void DetailedLineSymbolControl::SetColor(Color ^color)
		{
			if (_ignoreChanges)
			{
				return;
			}
			IStroke ^stroke = ccStrokes->SelectedStroke;
			if (stroke == nullptr)
			{
				return;
			}
			ISimpleStroke ^ss = dynamic_cast<ISimpleStroke^>(stroke);
			if (ss != nullptr)
			{
				ss->Color = color;
			}
			ICartographicStroke ^cs = dynamic_cast<ICartographicStroke^>(stroke);
			if (cs != nullptr)
			{
				dashControl1->LineColor = color;
			}
			// only call if changed, or we will create an infinite loop here
			if (cbColorSimple->Color != color)
			{
				cbColorSimple->Color = color;
			}
			if (cbColorCartographic->Color != color)
			{
				cbColorCartographic->Color = color;
			}
			sldOpacityCartographic->MaximumColor = Color::FromArgb(255, color);
			sldOpacitySimple->MaximumColor = Color::FromArgb(255, color);
			sldOpacityCartographic->Invalidate();
			sldOpacitySimple->Invalidate();
			UpdatePreview();
		}

		void DetailedLineSymbolControl::ccStrokes_AddClicked(Object ^sender, EventArgs ^e)
		{
			if (cmbStrokeType->SelectedItem.ToString() == "Simple")
			{
				_symbolizer->Strokes->Add(gcnew SimpleStroke());
				ccStrokes->RefreshList();
			}
			if (cmbStrokeType->SelectedItem.ToString() == "Cartographic")
			{
				_symbolizer->Strokes->Add(gcnew CartographicStroke());
				ccStrokes->RefreshList();
			}
			UpdatePreview();
		}

		void DetailedLineSymbolControl::ccStrokes_SelectedItemChanged(Object ^sender, EventArgs ^e)
		{
			if (ccStrokes->SelectedStroke != nullptr)
			{
				UpdateStrokeControls();
			}
			UpdatePreview();
		}

		void DetailedLineSymbolControl::UpdateDecorationControls()
		{
			_ignoreChanges = true;
			ILineDecoration ^decoration = ccDecorations->SelectedDecoration;
			if (decoration != nullptr)
			{
				chkFlipAll->Checked = decoration->FlipAll;
				chkFlipFirst->Checked = decoration->FlipFirst;
				if (decoration->RotateWithLine)
				{
					radRotationWithLine->Checked = true;
				}
				else
				{
					radRotationFixed->Checked = true;
				}
				nudDecorationCount->Value = decoration->NumSymbols;
				dblOffset->Value = decoration->Offset;
			}
			_ignoreChanges = false;

		}

		void DetailedLineSymbolControl::cmbStrokeType_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			int index = ccStrokes->Strokes->IndexOf(ccStrokes->SelectedStroke);
			if (index == -1)
			{
				return;
			}
			String ^strokeType = cmbStrokeType->SelectedItem.ToString();
			if (strokeType == "Cartographic")
			{
				ICartographicStroke ^cs = gcnew CartographicStroke();
				ccStrokes->Strokes[index] = cs;
				ccStrokes->RefreshList();
				ccStrokes->SelectedStroke = cs;
				//UpdateStrokeControls();
			}
			else if (strokeType == "Simple")
			{
				ISimpleStroke ^ss = gcnew SimpleStroke();
				ccStrokes->Strokes[index] = ss;
				ccStrokes->RefreshList();
				ccStrokes->SelectedStroke = ss;
			   // UpdateStrokeControls();
			}
			//UpdatePreview();
		}

		void DetailedLineSymbolControl::cmbScaleMode_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{

//C# TO C++ CONVERTER NOTE: The following 'switch' operated on a string variable and was converted to C++ 'if-else' logic:
//			switch (cmbScaleMode.SelectedItem.ToString())
//ORIGINAL LINE: case "Simple":
			if (cmbScaleMode->SelectedItem.ToString() == "Simple")
			{
					_symbolizer->ScaleMode = ScaleModes::Simple;
			}
//ORIGINAL LINE: case "Geographic":
			else if (cmbScaleMode->SelectedItem.ToString() == "Geographic")
			{
					_symbolizer->ScaleMode = ScaleModes::Geographic;
			}
//ORIGINAL LINE: case "Symbolic":
			else if (cmbScaleMode->SelectedItem.ToString() == "Symbolic")
			{
					_symbolizer->ScaleMode = ScaleModes::Symbolic;
			}


		}

		void DetailedLineSymbolControl::chkSmoothing_CheckedChanged(Object ^sender, EventArgs ^e)
		{
			_symbolizer->Smoothing = chkSmoothing->Checked;
			UpdatePreview();
		}

		void DetailedLineSymbolControl::comboBox1_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			if (ccStrokes->SelectedStroke == nullptr)
			{
				return;
			}
			ISimpleStroke ^ss = dynamic_cast<ISimpleStroke^>(ccStrokes->SelectedStroke);
			if (ss != nullptr)
			{
				ss->DashStyle = safe_cast<DashStyle^>(cmbStrokeStyle->SelectedIndex);
			}
			UpdatePreview();
		}

		void DetailedLineSymbolControl::cmbStartCap_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			if (ccStrokes->SelectedStroke == nullptr)
			{
				return;
			}
			IStroke ^stroke = ccStrokes->SelectedStroke;
			ICartographicStroke ^cs = dynamic_cast<ICartographicStroke^>(stroke);
			if (cs != nullptr && cmbStartCap->SelectedIndex != -1)
			{
				cs->StartCap = safe_cast<LineCap^>(cmbStartCap->SelectedItem);
			}
			UpdatePreview();
		}

		void DetailedLineSymbolControl::cmbEndCap_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			if (ccStrokes->SelectedStroke == nullptr)
			{
				return;
			}
			IStroke ^stroke = ccStrokes->SelectedStroke;
			ICartographicStroke ^cs = dynamic_cast<ICartographicStroke^>(stroke);
			if (cs != nullptr && cmbEndCap->SelectedIndex != -1)
			{
				cs->EndCap = safe_cast<LineCap^>(cmbEndCap->SelectedItem);
			}
			UpdatePreview();
		}

		void DetailedLineSymbolControl::nudDecorationCount_ValueChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			ILineDecoration ^dec = ccDecorations->SelectedDecoration;
			if (dec != nullptr)
			{
				dec->NumSymbols = safe_cast<int>(nudDecorationCount->Value);
			}
			UpdatePreview();
		}

		void DetailedLineSymbolControl::chkFlipAll_CheckedChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			ILineDecoration ^dec = ccDecorations->SelectedDecoration;
			if (dec != nullptr)
			{
				dec->FlipAll = chkFlipAll->Checked;
			}
			UpdatePreview();
		}

		void DetailedLineSymbolControl::chkFlipFirst_CheckedChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			ILineDecoration ^dec = ccDecorations->SelectedDecoration;
			if (dec != nullptr)
			{
				dec->FlipFirst = chkFlipFirst->Checked;
			}
			UpdatePreview();
		}

		void DetailedLineSymbolControl::radRotationWithLine_CheckedChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			ILineDecoration ^dec = ccDecorations->SelectedDecoration;
			if (dec != nullptr)
			{
				dec->RotateWithLine = radRotationWithLine->Checked;
			}
			UpdatePreview();

		}

		void DetailedLineSymbolControl::btnEdit_Click(Object ^sender, EventArgs ^e)
		{
			ILineDecoration ^dec = ccDecorations->SelectedDecoration;
			if (dec == nullptr)
			{
				return;
			}
			DetailedPointSymbolDialog ^dpd = gcnew DetailedPointSymbolDialog(dec->Symbol);
			dpd->ChangesApplied += dpd_ChangesApplied;
			dpd->ShowDialog();
		}

		void DetailedLineSymbolControl::dpd_ChangesApplied(Object ^sender, EventArgs ^e)
		{
			UpdatePreview();
			ccDecorations->Refresh();
			lblDecorationPreview->Refresh();
		}

		void DetailedLineSymbolControl::btnAddToCustom_Click(Object ^sender, EventArgs ^e)
		{
			OnAddToCustomSymbols();
		}

		void DetailedLineSymbolControl::UpdatePreview()
		{
			Graphics ^g = lblPreview->CreateGraphics();
			UpdatePreview(g);
			delete g;

			ICartographicStroke ^cs = dynamic_cast<ICartographicStroke^>(ccStrokes->SelectedStroke);
			if (cs != nullptr)
			{
				g = lblDecorationPreview->CreateGraphics();
				UpdateDecorationPreview(g);
				delete g;

			}
		}

		void DetailedLineSymbolControl::UpdatePreview(Graphics ^g)
		{
			g->FillRectangle(Brushes::White, gcnew Rectangle(0, 0, lblPreview->Width, lblPreview->Height));
			GraphicsPath ^gp = gcnew GraphicsPath();
			gp->AddLine(10, lblPreview->Height / 2, lblPreview->Width - 20, lblPreview->Height / 2);
			for each (IStroke ^stroke in _symbolizer->Strokes)
			{
				stroke->DrawPath(g, gp, 1);
			}
			delete gp;
			ccStrokes->Refresh();
		}

		void DetailedLineSymbolControl::UpdateDecorationPreview(Graphics ^g)
		{
			ILineDecoration ^dec = ccDecorations->SelectedDecoration;
			if (dec != nullptr)
			{
				dec->Symbol.Draw(g, lblDecorationPreview->ClientRectangle);
			}
		}
	}
}
