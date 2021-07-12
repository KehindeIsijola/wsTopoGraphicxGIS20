#include "C:/TopoGraphicxGIS20/PrintLayoutControl/stdafx.h"
#include "TabColorControl.h"
#include "/TopoGraphicxGIS20/TopoImages.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Main;
//using namespace TopoGraphicxGIS::Drawing;

namespace TopoGraphicxGIS
{
	namespace Components
	{

		TabColorControl::TabColorControl()
		{
			InitializeComponent();
			Configure();
		}


		void TabColorControl::Configure()
		{
			tmrHueShift = gcnew Timer();
			tmrHueShift->Interval = 100;
//			tmrHueShift->Tick += &tmrHueShift_Tick;
//			btnHueShift->MouseDown += &btnHueShift_MouseDown;
//			btnHueShift->MouseUp += &btnHueShift_MouseUp;
		}

		void TabColorControl::Initialize(ColorRangeEventArgs ^args)
		{
			_endColor = args->EndColor;
			_hsl = args->HSL;
			_hueShift = args->HueShift;
			_startColor = args->StartColor;
			chkUseColorRange->Checked = args->UseColorRange;
			SetStartHSL();
			SetEndHSL();
			UpdateControls();
		}

		void TabColorControl::SetStartHSL()
		{
			_startHue = safe_cast<int>(_startColor->GetHue());
			_startSat = _startColor->GetSaturation();
			_startLight = _startColor->GetBrightness();
		}

		void TabColorControl::SetEndHSL()
		{
			_endHue = safe_cast<int>(_endColor->GetHue());
			_endSat = _endColor->GetSaturation();
			_endLight = _endColor->GetBrightness();
		}

		Color ^TabColorControl::StartColor::get()
		{
			return _startColor;
		}

		void TabColorControl::StartColor::set(Color ^value)
		{
			_startColor = value;
			SetStartHSL();
			cbStartColor->Color = value;
		}

		Color ^TabColorControl::EndColor::get()
		{
			return _endColor;
		}

		void TabColorControl::EndColor::set(Color ^value)
		{
			_endColor = value;
			SetEndHSL();
			cbEndColor->Color = value;
		}

		int TabColorControl::HueShift::get()
		{
			return _hueShift;
		}

		void TabColorControl::HueShift::set(int value)
		{
			_hueShift = value;
		}

		bool TabColorControl::UseRangeChecked::get()
		{
			return chkUseColorRange->Checked;
		}

		void TabColorControl::UseRangeChecked::set(bool value)
		{
			chkUseColorRange->Checked = value;
		}

		void TabColorControl::DisposeObject(bool disposing)
		{
			if (components != nullptr && disposing)
			{
				for each (Control ^control in components->Components)
				{
					delete control;
				}
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void TabColorControl::InitializeComponent()
		{
			this->groupBox1 = gcnew System::Windows::Forms::GroupBox();
			this->tabColorRange = gcnew System::Windows::Forms::TabControl();
			this->tabHSL = gcnew System::Windows::Forms::TabPage();
			this->btnReverseLight = gcnew System::Windows::Forms::Button();
			this->btnReverseSat = gcnew System::Windows::Forms::Button();
			this->btnReverseHue = gcnew System::Windows::Forms::Button();
			this->sldLightness = gcnew TopoGraphicxGIS::Components::TwoColorSlider();
			this->sldSaturation = gcnew TopoGraphicxGIS::Components::TwoColorSlider();
			this->btnHueShift = gcnew System::Windows::Forms::Button();
			this->sldHue = gcnew TopoGraphicxGIS::Components::HueSlider();
			this->lblHueRange = gcnew System::Windows::Forms::Label();
			this->lblSaturationRange = gcnew System::Windows::Forms::Label();
			this->lblLightnessRange = gcnew System::Windows::Forms::Label();
			this->tabRGB = gcnew System::Windows::Forms::TabPage();
			this->lblEndColor = gcnew System::Windows::Forms::Label();
			this->lblStartColor = gcnew System::Windows::Forms::Label();
			this->cbEndColor = gcnew TopoGraphicxGIS::Components::ColorButton();
			this->cbStartColor = gcnew TopoGraphicxGIS::Components::ColorButton();
			this->chkUseColorRange = gcnew System::Windows::Forms::CheckBox();
			this->rampSlider1 = gcnew TopoGraphicxGIS::Components::RampSlider();
			this->rampSlider2 = gcnew TopoGraphicxGIS::Components::RampSlider();
			this->groupBox1->SuspendLayout();
			this->tabColorRange->SuspendLayout();
			this->tabHSL->SuspendLayout();
			this->tabRGB->SuspendLayout();
			this->SuspendLayout();
			// 
			// groupBox1
			// 
			this->groupBox1->Controls->Add(this->tabColorRange);
			this->groupBox1->Controls->Add(this->chkUseColorRange);
			this->groupBox1->Dock = System::Windows::Forms::DockStyle::Fill;
			this->groupBox1->Location = System::Drawing::Point(0, 0);
			this->groupBox1->Name = "groupBox1";
			this->groupBox1->Size = System::Drawing::Size(227, 219);
			this->groupBox1->TabIndex = 0;
			this->groupBox1->TabStop = false;
			// 
			// tabColorRange
			// 
			this->tabColorRange->Controls->Add(this->tabHSL);
			this->tabColorRange->Controls->Add(this->tabRGB);
			this->tabColorRange->Location = System::Drawing::Point(6, 23);
			this->tabColorRange->Name = "tabColorRange";
			this->tabColorRange->SelectedIndex = 0;
			this->tabColorRange->Size = System::Drawing::Size(217, 189);
			this->tabColorRange->TabIndex = 12;
			// 
			// tabHSL
			// 
			this->tabHSL->Controls->Add(this->btnReverseLight);
			this->tabHSL->Controls->Add(this->btnReverseSat);
			this->tabHSL->Controls->Add(this->btnReverseHue);
			this->tabHSL->Controls->Add(this->sldLightness);
			this->tabHSL->Controls->Add(this->sldSaturation);
			this->tabHSL->Controls->Add(this->btnHueShift);
			this->tabHSL->Controls->Add(this->sldHue);
			this->tabHSL->Controls->Add(this->lblHueRange);
			this->tabHSL->Controls->Add(this->lblSaturationRange);
			this->tabHSL->Controls->Add(this->lblLightnessRange);
			this->tabHSL->Location = System::Drawing::Point(4, 22);
			this->tabHSL->Name = "tabHSL";
			this->tabHSL->Padding = System::Windows::Forms::Padding(3);
			this->tabHSL->Size = System::Drawing::Size(209, 163);
			this->tabHSL->TabIndex = 0;
			this->tabHSL->Text = "HSL";
			this->tabHSL->UseVisualStyleBackColor = true;
			// 
			// btnReverseLight
			// 
			this->btnReverseLight->Image = TopoGraphicxGIS::Images::redbluearrows;
			this->btnReverseLight->Location = System::Drawing::Point(144, 127);
			this->btnReverseLight->Name = "btnReverseLight";
			this->btnReverseLight->Size = System::Drawing::Size(28, 23);
			this->btnReverseLight->TabIndex = 9;
			this->btnReverseLight->UseVisualStyleBackColor = true;
			this->btnReverseLight->Click += gcnew System::EventHandler(this, &TabColorControl::btnReverseLight_Click);
			// 
			// btnReverseSat
			// 
			this->btnReverseSat->Image = TopoGraphicxGIS::Images::redbluearrows;
			this->btnReverseSat->Location = System::Drawing::Point(144, 78);
			this->btnReverseSat->Name = "btnReverseSat";
			this->btnReverseSat->Size = System::Drawing::Size(28, 23);
			this->btnReverseSat->TabIndex = 6;
			this->btnReverseSat->UseVisualStyleBackColor = true;
			this->btnReverseSat->Click += gcnew System::EventHandler(this, &TabColorControl::btnReverseSat_Click);
			// 
			// btnReverseHue
			// 
			this->btnReverseHue->BackColor = System::Drawing::Color::Transparent;
			this->btnReverseHue->Image = TopoGraphicxGIS::Images::redbluearrows;
			this->btnReverseHue->Location = System::Drawing::Point(144, 29);
			this->btnReverseHue->Name = "btnReverseHue";
			this->btnReverseHue->Size = System::Drawing::Size(28, 23);
			this->btnReverseHue->TabIndex = 2;
			this->btnReverseHue->UseVisualStyleBackColor = false;
			this->btnReverseHue->Click += gcnew System::EventHandler(this, &TabColorControl::btnReverseHue_Click);
			// 
			// sldLightness
			// 
			this->sldLightness->Inverted = false;
		//	this->sldLightness->LeftHandle->Color = System::Drawing::Color::SteelBlue;
		//	this->sldLightness->LeftHandle->IsLeft = true;
		//	this->sldLightness->LeftHandle->Position = 0.0406504F;
		//	this->sldLightness->LeftHandle->RoundingRadius = 2;
		//	this->sldLightness->LeftHandle->Visible = true;
		//	this->sldLightness->LeftHandle->Width = 5;
			this->sldLightness->LeftValue = 0.0406504F;
			this->sldLightness->Location = System::Drawing::Point(15, 127);
			this->sldLightness->Maximum = 1.0F;
			this->sldLightness->MaximumColor = System::Drawing::Color::White;
			this->sldLightness->Minimum = 0.0F;
			this->sldLightness->MinimumColor = System::Drawing::Color::Black;
			this->sldLightness->Name = "sldLightness";
			this->sldLightness->BackColor = System::Drawing::Color::SteelBlue;
		//	this->sldLightness->RightHandle->IsLeft = false;
		//	this->sldLightness->RightHandle->Position = 0.8F;
		//	this->sldLightness->RightHandle->RoundingRadius = 2;
		//	this->sldLightness->RightHandle->Visible = true;
		//	this->sldLightness->RightHandle->Width = 5;
			this->sldLightness->RightValue = 0.8F;
			this->sldLightness->Size = System::Drawing::Size(123, 23);
			this->sldLightness->TabIndex = 8;
			this->sldLightness->Text = "twoColorSlider2";
			this->sldLightness->PositionChanging += gcnew System::EventHandler(this, &TabColorControl::sldLightness_PositionChanging);
			// 
			// sldSaturation
			// 
			this->sldSaturation->Inverted = false;
		//	this->sldSaturation->LeftHandle->Color = System::Drawing::Color::SteelBlue;
		//	this->sldSaturation->LeftHandle->IsLeft = true;
		//	this->sldSaturation->LeftHandle->Position = 0.04098361F;
		//	this->sldSaturation->LeftHandle->RoundingRadius = 2;
		//	this->sldSaturation->LeftHandle->Visible = true;
		//	this->sldSaturation->LeftHandle->Width = 5;
			this->sldSaturation->LeftValue = 0.04098361F;
			this->sldSaturation->Location = System::Drawing::Point(15, 78);
			this->sldSaturation->Maximum = 1.0F;
			this->sldSaturation->MaximumColor = System::Drawing::Color::Blue;
			this->sldSaturation->Minimum = 0.0F;
			this->sldSaturation->MinimumColor = System::Drawing::Color::White;
			this->sldSaturation->Name = "sldSaturation";
		//	this->sldSaturation->RightHandle->Color = System::Drawing::Color::SteelBlue;
		//	this->sldSaturation->RightHandle->IsLeft = false;
		//	this->sldSaturation->RightHandle->Position = 0.8F;
		//	this->sldSaturation->RightHandle->RoundingRadius = 2;
		//	this->sldSaturation->RightHandle->Visible = true;
		//	this->sldSaturation->RightHandle->Width = 5;
			this->sldSaturation->RightValue = 0.8F;
			this->sldSaturation->Size = System::Drawing::Size(122, 23);
			this->sldSaturation->TabIndex = 5;
			this->sldSaturation->Text = "twoColorSlider1";
			this->sldSaturation->PositionChanging += gcnew System::EventHandler(this, &TabColorControl::sldSaturation_PositionChanging);
			// 
			// btnHueShift
			// 
			this->btnHueShift->Image = TopoGraphicxGIS::Images::RunModel;
			this->btnHueShift->Location = System::Drawing::Point(178, 29);
			this->btnHueShift->Name = "btnHueShift";
			this->btnHueShift->Size = System::Drawing::Size(21, 23);
			this->btnHueShift->TabIndex = 3;
			this->btnHueShift->UseVisualStyleBackColor = true;
			// 
			// sldHue
			// 
			this->sldHue->HueShift = 0;
			this->sldHue->Inverted = false;
		//	this->sldHue->LeftHandle->Color = System::Drawing::Color::SteelBlue;
		//	this->sldHue->LeftHandle->Left = true;
		//	this->sldHue->LeftHandle->Position = 14.7541F;
		//	this->sldHue->LeftHandle->RoundingRadius = 2;
		//	this->sldHue->LeftHandle->Visible = true;
		//	this->sldHue->LeftHandle->Width = 5;
			this->sldHue->LeftValue = 14.7541F;
			this->sldHue->Location = System::Drawing::Point(16, 29);
			this->sldHue->Maximum = 360;
			this->sldHue->Minimum = 0;
			this->sldHue->Name = "sldHue";
		//	this->sldHue->RightHandle->Color = System::Drawing::Color::SteelBlue;
		//	this->sldHue->RightHandle->Left = false;
		//	this->sldHue->RightHandle->Position = 288.0F;
		//	this->sldHue->RightHandle->RoundingRadius = 2;
		//	this->sldHue->RightHandle->Visible = true;
		//	this->sldHue->RightHandle->Width = 5;
			this->sldHue->RightValue = 288.0F;
			this->sldHue->Size = System::Drawing::Size(122, 23);
			this->sldHue->TabIndex = 1;
			this->sldHue->Text = "hueSlider1";
			this->sldHue->PositionChanging += gcnew System::EventHandler(this, &TabColorControl::sldHue_PositionChanging);
			// 
			// lblHueRange
			// 
			this->lblHueRange->AutoSize = true;
			this->lblHueRange->Location = System::Drawing::Point(9, 13);
			this->lblHueRange->Name = "lblHueRange";
			this->lblHueRange->Size = System::Drawing::Size(65, 13);
			this->lblHueRange->TabIndex = 0;
			this->lblHueRange->Text = "Hue Range:";
			// 
			// lblSaturationRange
			// 
			this->lblSaturationRange->AutoSize = true;
			this->lblSaturationRange->Location = System::Drawing::Point(9, 62);
			this->lblSaturationRange->Name = "lblSaturationRange";
			this->lblSaturationRange->Size = System::Drawing::Size(93, 13);
			this->lblSaturationRange->TabIndex = 4;
			this->lblSaturationRange->Text = "Saturation Range:";
			// 
			// lblLightnessRange
			// 
			this->lblLightnessRange->AutoSize = true;
			this->lblLightnessRange->Location = System::Drawing::Point(9, 111);
			this->lblLightnessRange->Name = "lblLightnessRange";
			this->lblLightnessRange->Size = System::Drawing::Size(90, 13);
			this->lblLightnessRange->TabIndex = 7;
			this->lblLightnessRange->Text = "Lightness Range:";
			// 
			// tabRGB
			// 
			this->tabRGB->Controls->Add(this->rampSlider2);
			this->tabRGB->Controls->Add(this->rampSlider1);
			this->tabRGB->Controls->Add(this->lblEndColor);
			this->tabRGB->Controls->Add(this->lblStartColor);
			this->tabRGB->Controls->Add(this->cbEndColor);
			this->tabRGB->Controls->Add(this->cbStartColor);
			this->tabRGB->Location = System::Drawing::Point(4, 22);
			this->tabRGB->Name = "tabRGB";
			this->tabRGB->Padding = System::Windows::Forms::Padding(3);
			this->tabRGB->Size = System::Drawing::Size(209, 163);
			this->tabRGB->TabIndex = 1;
			this->tabRGB->Text = "RGB";
			this->tabRGB->UseVisualStyleBackColor = true;
			// 
			// lblEndColor
			// 
			this->lblEndColor->AutoSize = true;
			this->lblEndColor->Location = System::Drawing::Point(8, 80);
			this->lblEndColor->Name = "lblEndColor";
			this->lblEndColor->Size = System::Drawing::Size(53, 13);
			this->lblEndColor->TabIndex = 3;
			this->lblEndColor->Text = "&End Color";
			// 
			// lblStartColor
			// 
			this->lblStartColor->AutoSize = true;
			this->lblStartColor->Location = System::Drawing::Point(8, 12);
			this->lblStartColor->Name = "lblStartColor";
			this->lblStartColor->Size = System::Drawing::Size(56, 13);
			this->lblStartColor->TabIndex = 1;
			this->lblStartColor->Text = "&Start Color";
			// 
			// cbEndColor
			// 
			this->cbEndColor->BevelRadius = 2;
			this->cbEndColor->Color = System::Drawing::Color::Navy;
			this->cbEndColor->LaunchDialogOnClick = true;
			this->cbEndColor->Location = System::Drawing::Point(33, 106);
			this->cbEndColor->Name = "cbEndColor";
			this->cbEndColor->RoundingRadius = 4;
			this->cbEndColor->Size = System::Drawing::Size(40, 25);
			this->cbEndColor->TabIndex = 2;
			this->cbEndColor->Text = "colorButton2";
			this->cbEndColor->ColorChanged += gcnew System::EventHandler(this, &TabColorControl::cbEndColor_ColorChanged);
			// 
			// cbStartColor
			// 
			this->cbStartColor->BevelRadius = 2;
			this->cbStartColor->Color = System::Drawing::Color::LightBlue;
			this->cbStartColor->LaunchDialogOnClick = true;
			this->cbStartColor->Location = System::Drawing::Point(33, 38);
			this->cbStartColor->Name = "cbStartColor";
			this->cbStartColor->RoundingRadius = 4;
			this->cbStartColor->Size = System::Drawing::Size(40, 25);
			this->cbStartColor->TabIndex = 0;
			this->cbStartColor->Text = "colorButton1";
			this->cbStartColor->ColorChanged += gcnew System::EventHandler(this, &TabColorControl::cbStartColor_ColorChanged);
			// 
			// chkUseColorRange
			// 
			this->chkUseColorRange->AutoSize = true;
			this->chkUseColorRange->Checked = true;
			this->chkUseColorRange->CheckState = System::Windows::Forms::CheckState::Checked;
			this->chkUseColorRange->Location = System::Drawing::Point(6, 0);
			this->chkUseColorRange->Name = "chkUseColorRange";
			this->chkUseColorRange->Size = System::Drawing::Size(107, 17);
			this->chkUseColorRange->TabIndex = 11;
			this->chkUseColorRange->Text = "Use Color &Range";
			this->chkUseColorRange->UseVisualStyleBackColor = true;
			this->chkUseColorRange->CheckedChanged += gcnew System::EventHandler(this, &TabColorControl::chkUseColorRange_CheckedChanged);
			// 
			// rampSlider1
			// 
			this->rampSlider1->ColorButton = this->cbStartColor;
			this->rampSlider1->FlipRamp = false;
			this->rampSlider1->FlipText = false;
			this->rampSlider1->InvertRamp = false;
			this->rampSlider1->Location = System::Drawing::Point(93, 38);
			this->rampSlider1->Maximum = 1;
			this->rampSlider1->MaximumColor = System::Drawing::Color::Blue;
			this->rampSlider1->Minimum = 0;
			this->rampSlider1->MinimumColor = System::Drawing::Color::FromArgb((safe_cast<int>((safe_cast<System::Byte>(0)))), (safe_cast<int>((safe_cast<System::Byte>(0)))), (safe_cast<int>((safe_cast<System::Byte>(128)))), (safe_cast<int>((safe_cast<System::Byte>(0)))));
			this->rampSlider1->Name = "rampSlider1";
			this->rampSlider1->NumberFormat = "#.00";
			this->rampSlider1->Orientation = System::Windows::Forms::Orientation::Horizontal;
			this->rampSlider1->RampRadius = 10.0F;
			this->rampSlider1->RampText = "Opacity";
			this->rampSlider1->RampTextAlignment = System::Drawing::ContentAlignment::MiddleCenter;
			this->rampSlider1->RampTextBehindRamp = true;
			this->rampSlider1->RampTextColor = System::Drawing::Color::Black;
			this->rampSlider1->RampTextFont = gcnew System::Drawing::Font("Microsoft Sans Serif", 9.75F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->rampSlider1->ShowMaximum = false;
			this->rampSlider1->ShowMinimum = false;
			this->rampSlider1->ShowTicks = false;
			this->rampSlider1->ShowValue = false;
			this->rampSlider1->Size = System::Drawing::Size(97, 25);
			this->rampSlider1->SliderColor = System::Drawing::Color::Blue;
			this->rampSlider1->SliderRadius = 4.0F;
			this->rampSlider1->TabIndex = 4;
			this->rampSlider1->Text = "rampSlider1";
			this->rampSlider1->TickColor = System::Drawing::Color::DarkGray;
			this->rampSlider1->TickSpacing = 5.0F;
			this->rampSlider1->Value = 1;
			// 
			// rampSlider2
			// 
			this->rampSlider2->ColorButton = this->cbEndColor;
			this->rampSlider2->FlipRamp = false;
			this->rampSlider2->FlipText = false;
			this->rampSlider2->InvertRamp = false;
			this->rampSlider2->Location = System::Drawing::Point(93, 106);
			this->rampSlider2->Maximum = 1;
			this->rampSlider2->MaximumColor = System::Drawing::Color::Blue;
			this->rampSlider2->Minimum = 0;
			this->rampSlider2->MinimumColor = System::Drawing::Color::FromArgb((safe_cast<int>((safe_cast<System::Byte>(0)))), (safe_cast<int>((safe_cast<System::Byte>(0)))), (safe_cast<int>((safe_cast<System::Byte>(128)))), (safe_cast<int>((safe_cast<System::Byte>(0)))));
			this->rampSlider2->Name = "rampSlider2";
			this->rampSlider2->NumberFormat = "#.00";
			this->rampSlider2->Orientation = System::Windows::Forms::Orientation::Horizontal;
			this->rampSlider2->RampRadius = 10.0F;
			this->rampSlider2->RampText = "Opacity";
			this->rampSlider2->RampTextAlignment = System::Drawing::ContentAlignment::MiddleCenter;
			this->rampSlider2->RampTextBehindRamp = true;
			this->rampSlider2->RampTextColor = System::Drawing::Color::Black;
			this->rampSlider2->RampTextFont = gcnew System::Drawing::Font("Microsoft Sans Serif", 9.75F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->rampSlider2->ShowMaximum = false;
			this->rampSlider2->ShowMinimum = false;
			this->rampSlider2->ShowTicks = false;
			this->rampSlider2->ShowValue = false;
			this->rampSlider2->Size = System::Drawing::Size(97, 25);
			this->rampSlider2->SliderColor = System::Drawing::Color::Blue;
			this->rampSlider2->SliderRadius = 4.0F;
			this->rampSlider2->TabIndex = 5;
			this->rampSlider2->Text = "rampSlider2";
			this->rampSlider2->TickColor = System::Drawing::Color::DarkGray;
			this->rampSlider2->TickSpacing = 5.0F;
			this->rampSlider2->Value = 1;
			// 
			// TabColorControl
			// 
			this->Controls->Add(this->groupBox1);
			this->Name = "TabColorControl";
			this->Size = System::Drawing::Size(227, 219);
			this->groupBox1->ResumeLayout(false);
			this->groupBox1->PerformLayout();
			this->tabColorRange->ResumeLayout(false);
			this->tabHSL->ResumeLayout(false);
			this->tabHSL->PerformLayout();
			this->tabRGB->ResumeLayout(false);
			this->tabRGB->PerformLayout();
			this->ResumeLayout(false);

		}

		void TabColorControl::btnHueShift_MouseUp(Object ^sender, MouseEventArgs ^e)
		{
			tmrHueShift->Stop();
		}

		void TabColorControl::btnHueShift_MouseDown(Object ^sender, MouseEventArgs ^e)
		{
			tmrHueShift->Start();
		}

		void TabColorControl::sldHue_PositionChanging(Object ^sender, EventArgs ^e)
		{
			SetHSL();
		}

		void TabColorControl::tmrHueShift_Tick(Object ^sender, EventArgs ^e)
		{
			int shift = sldHue->Inverted ? 36 : -36;
			_ignoreUpdates = true;

			sldHue->HueShift = (sldHue->HueShift + shift) % 360;
			//sldHue.LeftValue = sldHue.LeftValue;
			//sldHue.RightValue = sldHue.RightValue;

			SetHSL();
		}

		void TabColorControl::btnReverseHue_Click(Object ^sender, EventArgs ^e)
		{
			sldHue->Inverted = !sldHue->Inverted;
			SetHSL();
		}

		void TabColorControl::btnReverseSat_Click(Object ^sender, EventArgs ^e)
		{
			sldSaturation->Inverted = !sldSaturation->Inverted;
			SetHSL();
		}

		void TabColorControl::btnReverseLight_Click(Object ^sender, EventArgs ^e)
		{
			sldLightness->Inverted = !sldLightness->Inverted;
			SetHSL();
		}

		void TabColorControl::sldSaturation_PositionChanging(Object ^sender, EventArgs ^e)
		{
			SetHSL();
		}

		void TabColorControl::sldLightness_PositionChanging(Object ^sender, EventArgs ^e)
		{
			SetHSL();
		}

		void TabColorControl::cbStartColor_ColorChanged(Object ^sender, EventArgs ^e)
		{
			SetRGB();
		}

		void TabColorControl::cbEndColor_ColorChanged(Object ^sender, EventArgs ^e)
		{
			SetRGB();
		}

		void TabColorControl::SetHSL()
		{
			if (_ignoreUpdates)
			{
				return;
			}
			_hueShift = sldHue->HueShift;
			int h = safe_cast<int>(sldHue->LeftValue + (_hueShift) % 360);
			double s = sldSaturation->LeftValue;
			double l = sldLightness->LeftValue;
			double a = _startColor->A / 255.0f;
			_startColor = Global::ColorFromHSL(h, s, l);// ->Transparent(a);
			_startHue = h;
			_startSat = s;
			_startLight = l;
			h = safe_cast<int>(sldHue->RightValue + _hueShift) % 360;
			s = sldSaturation->RightValue;
			l = sldLightness->RightValue;
			a = _endColor->A / 255.0f;
			_endHue = h;
			_endSat = s;
			_endLight = l;
			_endColor = Global::ColorFromHSL(h, s, l);// .ToTransparent(a);
			_hsl = true;
			chkUseColorRange->Checked = true;
			_ignoreUpdates = true;
			cbStartColor->Color = _startColor;
			cbEndColor->Color = _endColor;
			_ignoreUpdates = false;
			UpdateControls();
		}

		void TabColorControl::SetRGB()
		{
			if (_ignoreUpdates)
			{
				return;
			}
			_startColor = cbStartColor->Color;
			_endColor = cbEndColor->Color;
			SetStartHSL();
			SetEndHSL();
			chkUseColorRange->Checked = true;
			_hsl = false;
			UpdateControls();

		}

		void TabColorControl::UpdateControls()
		{
			// Prevent infinite loops
			if (_ignoreUpdates)
			{
				return;
			}
			_ignoreUpdates = true;
			if (_hsl)
			{
				// Don't use the colors directly, here mainly because saturation
				// loses information when going back and forth from a color.
				if (_startHue != _endHue)
				{
					sldHue->Inverted = _startHue > _endHue;
				}


				sldHue->LeftValue = _startHue;
				sldHue->RightValue = _endHue;
				if (_startSat != _endSat)
				{
					sldSaturation->Inverted = _startSat > _endSat;
				}

				sldSaturation->LeftValue = _startSat;
				sldSaturation->RightValue = _endSat;

				if (_startLight != _endLight)
				{
					sldLightness->Inverted = _startLight > _endLight;
				}
				sldLightness->LeftValue = _startLight;
				sldLightness->RightValue = _endLight;
			}
			else
			{
				sldHue->SetRange(_startColor, _endColor);
				sldSaturation->SetSaturation(_startColor, _endColor);
				sldLightness->SetLightness(_startColor, _endColor);

				sldHue->HueShift = _hueShift;
				cbStartColor->Color = _startColor;
				cbEndColor->Color = _endColor;
			}

			tabColorRange->SelectedTab = _hsl ? tabHSL : tabRGB;
			_ignoreUpdates = false;
			OnColorChanged();
		}

		void TabColorControl::OnColorChanged()
		{
			ColorChanged(this, gcnew ColorRangeEventArgs(_startColor, _endColor, _hueShift, _hsl, chkUseColorRange->Checked));
		}

		void TabColorControl::chkUseColorRange_CheckedChanged(Object ^sender, EventArgs ^e)
		{
			OnColorChanged();
		}
	}
}
