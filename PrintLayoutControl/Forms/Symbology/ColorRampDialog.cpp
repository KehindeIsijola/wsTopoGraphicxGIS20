#include "ColorRampDialog.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Components;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		RampColorDialog::RampColorDialog()
		{
			InitializeComponent();

			_colorRampBuilder = gcnew RasterSymbolizer(); // Even if

			lblBaseColor->BackColor = Color::Gray;
			lblLowColor->BackColor = Color::DarkGreen;
			lblHighColor->BackColor = Color::Wheat;

			lblLowColor->Click += gcnew System::EventHandler(this, &RampColorDialog::lblLowColor_Click);
			lblHighColor->Click += gcnew System::EventHandler(this, &RampColorDialog::lblHighColor_Click);
			dialogButtons1->OkClicked += btnOk_Click;
			dialogButtons1->CancelClicked += btnCancel_Click;
			dialogButtons1->ApplyClicked += btnApply_Click;
			lblPreview->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &RampColorDialog::lblPreview_Paint);
			cddLowColor->SelectedIndexChanged += cddLowColor_SelectedIndexChanged;
			cddHighColor->SelectedIndexChanged += cddHighColor_SelectedIndexChanged;
			cddBaseColor->SelectedIndexChanged += CddBaseColorSelectedIndexChanged;

			lblBaseColor->Click += gcnew System::EventHandler(this, &RampColorDialog::lblBaseColor_Click);

		}

		RampColorDialog::RampColorDialog(IColorRampBuilder ^colorRampBuilder) : RampColorDialog()
		{
			_colorRampBuilder = colorRampBuilder;
			if (_colorRampBuilder->ColorBreaks == nullptr)
			{
				_colorRampBuilder->ColorBreaks = gcnew ColorBreakList();
			}



			if (_colorRampBuilder->ColorBreaks->Count > 0)
			{
				lblBaseColor->BackColor = _colorRampBuilder->ColorBreaks[0].LowColor;
				lblLowColor->BackColor = _colorRampBuilder->ColorBreaks[0].LowColor;
				if (_colorRampBuilder->ColorBreaks->Count > 1)
				{
					lblHighColor->BackColor = _colorRampBuilder->ColorBreaks[_colorRampBuilder->ColorBreaks->Count - 1].HighColor;
				}
				else
				{
					lblHighColor->BackColor = lblLowColor->BackColor;
				}
			}
			else
			{
				lblBaseColor->BackColor = Color::Gray;
				lblLowColor->BackColor = Color::DarkGreen;
				lblHighColor->BackColor = Color::Wheat;
			}

		}

		void RampColorDialog::InitializeComponent()
		{
			this->components = gcnew System::ComponentModel::Container();
			System::ComponentModel::ComponentResourceManager ^resources = gcnew System::ComponentModel::ComponentResourceManager(RampColorDialog::typeid);
			this->grpLowColor = gcnew System::Windows::Forms::GroupBox();
			this->cddLowColor = gcnew TopoGraphicxGIS::Components->ColorDropDown();
			this->lblOrFrom1 = gcnew System::Windows::Forms::Label();
			this->llLowColor = gcnew System::Windows::Forms::LinkLabel();
			this->lblLowColor = gcnew System::Windows::Forms::Label();
			this->grpHighColor = gcnew System::Windows::Forms::GroupBox();
			this->cddHighColor = gcnew TopoGraphicxGIS::Components->ColorDropDown();
			this->label1 = gcnew System::Windows::Forms::Label();
			this->llHighColor = gcnew System::Windows::Forms::LinkLabel();
			this->lblHighColor = gcnew System::Windows::Forms::Label();
			this->grpPreview = gcnew System::Windows::Forms::GroupBox();
			this->lblMaximum = gcnew System::Windows::Forms::Label();
			this->lblMinimum = gcnew System::Windows::Forms::Label();
			this->lblPreview = gcnew System::Windows::Forms::Label();
			this->lblNumBreaks = gcnew System::Windows::Forms::Label();
			this->txtNumBreaks = gcnew System::Windows::Forms::TextBox();
			this->chkContinuous = gcnew System::Windows::Forms::CheckBox();
			this->tipColorRamp = gcnew System::Windows::Forms::ToolTip(this->components);
			this->radHue = gcnew System::Windows::Forms::RadioButton();
			this->radSaturation = gcnew System::Windows::Forms::RadioButton();
			this->radAscending = gcnew System::Windows::Forms::RadioButton();
			this->radDescending = gcnew System::Windows::Forms::RadioButton();
			this->tabRampStyle = gcnew System::Windows::Forms::TabControl();
			this->tabTwoColorPage = gcnew System::Windows::Forms::TabPage();
			this->tabHSB = gcnew System::Windows::Forms::TabPage();
			this->grbOrder = gcnew System::Windows::Forms::GroupBox();
			this->radBrightness = gcnew System::Windows::Forms::RadioButton();
			this->grpBaseColor = gcnew System::Windows::Forms::GroupBox();
			this->cddBaseColor = gcnew TopoGraphicxGIS::Components->ColorDropDown();
			this->label2 = gcnew System::Windows::Forms::Label();
			this->llBaseColor = gcnew System::Windows::Forms::LinkLabel();
			this->lblBaseColor = gcnew System::Windows::Forms::Label();
			this->dialogButtons1 = gcnew TopoGraphicxGIS::Components->DialogButtons();
			this->tableLayoutPanel1 = gcnew System::Windows::Forms::TableLayoutPanel();
			this->panel1 = gcnew System::Windows::Forms::Panel();
			this->grpLowColor->SuspendLayout();
			this->grpHighColor->SuspendLayout();
			this->grpPreview->SuspendLayout();
			this->tabRampStyle->SuspendLayout();
			this->tabTwoColorPage->SuspendLayout();
			this->tabHSB->SuspendLayout();
			this->grbOrder->SuspendLayout();
			this->grpBaseColor->SuspendLayout();
			this->tableLayoutPanel1->SuspendLayout();
			this->panel1->SuspendLayout();
			this->SuspendLayout();
			// 
			// grpLowColor
			// 
			this->grpLowColor->Controls->Add(this->cddLowColor);
			this->grpLowColor->Controls->Add(this->lblOrFrom1);
			this->grpLowColor->Controls->Add(this->llLowColor);
			this->grpLowColor->Controls->Add(this->lblLowColor);
			this->grpLowColor->Font = gcnew System::Drawing::Font("Tahoma", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->grpLowColor->Location = System::Drawing::Point(6, 6);
			this->grpLowColor->Name = "grpLowColor";
			this->grpLowColor->Size = System::Drawing::Size(295, 87);
			this->grpLowColor->TabIndex = 0;
			this->grpLowColor->TabStop = false;
			this->grpLowColor->Text = "Low Value Color";
			// 
			// cddLowColor
			// 
			this->cddLowColor->DrawMode = System::Windows::Forms::DrawMode::OwnerDrawFixed;
			this->cddLowColor->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cddLowColor->FormattingEnabled = true;
			this->cddLowColor->Items->AddRange(gcnew array<System::Object^>(523) {System::Drawing::KnownColor::ActiveBorder, System::Drawing::KnownColor::ActiveCaption, System::Drawing::KnownColor::ActiveCaptionText, System::Drawing::KnownColor::AppWorkspace, System::Drawing::KnownColor::Control, System::Drawing::KnownColor::ControlDark, System::Drawing::KnownColor::ControlDarkDark, System::Drawing::KnownColor::ControlLight, System::Drawing::KnownColor::ControlLightLight, System::Drawing::KnownColor::ControlText, System::Drawing::KnownColor::Desktop, System::Drawing::KnownColor::GrayText, System::Drawing::KnownColor::Highlight, System::Drawing::KnownColor::HighlightText, System::Drawing::KnownColor::HotTrack, System::Drawing::KnownColor::InactiveBorder, System::Drawing::KnownColor::InactiveCaption, System::Drawing::KnownColor::InactiveCaptionText, System::Drawing::KnownColor::Info, System::Drawing::KnownColor::InfoText, System::Drawing::KnownColor::Menu, System::Drawing::KnownColor::MenuText, System::Drawing::KnownColor::ScrollBar, System::Drawing::KnownColor::Window, System::Drawing::KnownColor::WindowFrame, System::Drawing::KnownColor::WindowText, System::Drawing::KnownColor::Transparent, System::Drawing::KnownColor::AliceBlue, System::Drawing::KnownColor::AntiqueWhite, System::Drawing::KnownColor::Aqua, System::Drawing::KnownColor::Aquamarine, System::Drawing::KnownColor::Azure, System::Drawing::KnownColor::Beige, System::Drawing::KnownColor::Bisque, System::Drawing::KnownColor::Black, System::Drawing::KnownColor::BlanchedAlmond, System::Drawing::KnownColor::Blue, System::Drawing::KnownColor::BlueViolet, System::Drawing::KnownColor::Brown, System::Drawing::KnownColor::BurlyWood, System::Drawing::KnownColor::CadetBlue, System::Drawing::KnownColor::Chartreuse, System::Drawing::KnownColor::Chocolate, System::Drawing::KnownColor::Coral, System::Drawing::KnownColor::CornflowerBlue, System::Drawing::KnownColor::Cornsilk, System::Drawing::KnownColor::Crimson, System::Drawing::KnownColor::Cyan, System::Drawing::KnownColor::DarkBlue, System::Drawing::KnownColor::DarkCyan, System::Drawing::KnownColor::DarkGoldenrod, System::Drawing::KnownColor::DarkGray, System::Drawing::KnownColor::DarkGreen, System::Drawing::KnownColor::DarkKhaki, System::Drawing::KnownColor::DarkMagenta, System::Drawing::KnownColor::DarkOliveGreen, System::Drawing::KnownColor::DarkOrange, System::Drawing::KnownColor::DarkOrchid, System::Drawing::KnownColor::DarkRed, System::Drawing::KnownColor::DarkSalmon, System::Drawing::KnownColor::DarkSeaGreen, System::Drawing::KnownColor::DarkSlateBlue, System::Drawing::KnownColor::DarkSlateGray, System::Drawing::KnownColor::DarkTurquoise, System::Drawing::KnownColor::DarkViolet, System::Drawing::KnownColor::DeepPink, System::Drawing::KnownColor::DeepSkyBlue, System::Drawing::KnownColor::DimGray, System::Drawing::KnownColor::DodgerBlue, System::Drawing::KnownColor::Firebrick, System::Drawing::KnownColor::FloralWhite, System::Drawing::KnownColor::ForestGreen, System::Drawing::KnownColor::Fuchsia, System::Drawing::KnownColor::Gainsboro, System::Drawing::KnownColor::GhostWhite, System::Drawing::KnownColor::Gold, System::Drawing::KnownColor::Goldenrod, System::Drawing::KnownColor::Gray, System::Drawing::KnownColor::Green, System::Drawing::KnownColor::GreenYellow, System::Drawing::KnownColor::Honeydew, System::Drawing::KnownColor::HotPink, System::Drawing::KnownColor::IndianRed, System::Drawing::KnownColor::Indigo, System::Drawing::KnownColor::Ivory, System::Drawing::KnownColor::Khaki, System::Drawing::KnownColor::Lavender, System::Drawing::KnownColor::LavenderBlush, System::Drawing::KnownColor::LawnGreen, System::Drawing::KnownColor::LemonChiffon, System::Drawing::KnownColor::LightBlue, System::Drawing::KnownColor::LightCoral, System::Drawing::KnownColor::LightCyan, System::Drawing::KnownColor::LightGoldenrodYellow, System::Drawing::KnownColor::LightGray, System::Drawing::KnownColor::LightGreen, System::Drawing::KnownColor::LightPink, System::Drawing::KnownColor::LightSalmon, System::Drawing::KnownColor::LightSeaGreen, System::Drawing::KnownColor::LightSkyBlue, System::Drawing::KnownColor::LightSlateGray, System::Drawing::KnownColor::LightSteelBlue, System::Drawing::KnownColor::LightYellow, System::Drawing::KnownColor::Lime, System::Drawing::KnownColor::LimeGreen, System::Drawing::KnownColor::Linen, System::Drawing::KnownColor::Magenta, System::Drawing::KnownColor::Maroon, System::Drawing::KnownColor::MediumAquamarine, System::Drawing::KnownColor::MediumBlue, System::Drawing::KnownColor::MediumOrchid, System::Drawing::KnownColor::MediumPurple, System::Drawing::KnownColor::MediumSeaGreen, System::Drawing::KnownColor::MediumSlateBlue, System::Drawing::KnownColor::MediumSpringGreen, System::Drawing::KnownColor::MediumTurquoise, System::Drawing::KnownColor::MediumVioletRed, System::Drawing::KnownColor::MidnightBlue, System::Drawing::KnownColor::MintCream, System::Drawing::KnownColor::MistyRose, System::Drawing::KnownColor::Moccasin, System::Drawing::KnownColor::NavajoWhite, System::Drawing::KnownColor::Navy, System::Drawing::KnownColor::OldLace, System::Drawing::KnownColor::Olive, System::Drawing::KnownColor::OliveDrab, System::Drawing::KnownColor::Orange, System::Drawing::KnownColor::OrangeRed, System::Drawing::KnownColor::Orchid, System::Drawing::KnownColor::PaleGoldenrod, System::Drawing::KnownColor::PaleGreen, System::Drawing::KnownColor::PaleTurquoise, System::Drawing::KnownColor::PaleVioletRed, System::Drawing::KnownColor::PapayaWhip, System::Drawing::KnownColor::PeachPuff, System::Drawing::KnownColor::Peru, System::Drawing::KnownColor::Pink, System::Drawing::KnownColor::Plum, System::Drawing::KnownColor::PowderBlue, System::Drawing::KnownColor::Purple, System::Drawing::KnownColor::Red, System::Drawing::KnownColor::RosyBrown, System::Drawing::KnownColor::RoyalBlue, System::Drawing::KnownColor::SaddleBrown, System::Drawing::KnownColor::Salmon, System::Drawing::KnownColor::SandyBrown, System::Drawing::KnownColor::SeaGreen, System::Drawing::KnownColor::SeaShell, System::Drawing::KnownColor::Sienna, System::Drawing::KnownColor::Silver, System::Drawing::KnownColor::SkyBlue, System::Drawing::KnownColor::SlateBlue, System::Drawing::KnownColor::SlateGray, System::Drawing::KnownColor::Snow, System::Drawing::KnownColor::SpringGreen, System::Drawing::KnownColor::SteelBlue, System::Drawing::KnownColor::Tan, System::Drawing::KnownColor::Teal, System::Drawing::KnownColor::Thistle, System::Drawing::KnownColor::Tomato, System::Drawing::KnownColor::Turquoise, System::Drawing::KnownColor::Violet, System::Drawing::KnownColor::Wheat, System::Drawing::KnownColor::White, System::Drawing::KnownColor::WhiteSmoke, System::Drawing::KnownColor::Yellow, System::Drawing::KnownColor::YellowGreen, System::Drawing::KnownColor::ButtonFace, System::Drawing::KnownColor::ButtonHighlight, System::Drawing::KnownColor::ButtonShadow, System::Drawing::KnownColor::GradientActiveCaption, System::Drawing::KnownColor::GradientInactiveCaption, System::Drawing::KnownColor::MenuBar, System::Drawing::KnownColor::MenuHighlight, System::Drawing::KnownColor::ActiveBorder, System::Drawing::KnownColor::ActiveCaption, System::Drawing::KnownColor::ActiveCaptionText, System::Drawing::KnownColor::AppWorkspace, System::Drawing::KnownColor::Control, System::Drawing::KnownColor::ControlDark, System::Drawing::KnownColor::ControlDarkDark, System::Drawing::KnownColor::ControlLight, System::Drawing::KnownColor::ControlLightLight, System::Drawing::KnownColor::ControlText, System::Drawing::KnownColor::Desktop, System::Drawing::KnownColor::GrayText, System::Drawing::KnownColor::Highlight, System::Drawing::KnownColor::HighlightText, System::Drawing::KnownColor::HotTrack, System::Drawing::KnownColor::InactiveBorder, System::Drawing::KnownColor::InactiveCaption, System::Drawing::KnownColor::InactiveCaptionText, System::Drawing::KnownColor::Info, System::Drawing::KnownColor::InfoText, System::Drawing::KnownColor::Menu, System::Drawing::KnownColor::MenuText, System::Drawing::KnownColor::ScrollBar, System::Drawing::KnownColor::Window, System::Drawing::KnownColor::WindowFrame, System::Drawing::KnownColor::WindowText, System::Drawing::KnownColor::Transparent, System::Drawing::KnownColor::AliceBlue, System::Drawing::KnownColor::AntiqueWhite, System::Drawing::KnownColor::Aqua, System::Drawing::KnownColor::Aquamarine, System::Drawing::KnownColor::Azure, System::Drawing::KnownColor::Beige, System::Drawing::KnownColor::Bisque, System::Drawing::KnownColor::Black, System::Drawing::KnownColor::BlanchedAlmond, System::Drawing::KnownColor::Blue, System::Drawing::KnownColor::BlueViolet, System::Drawing::KnownColor::Brown, System::Drawing::KnownColor::BurlyWood, System::Drawing::KnownColor::CadetBlue, System::Drawing::KnownColor::Chartreuse, System::Drawing::KnownColor::Chocolate, System::Drawing::KnownColor::Coral, System::Drawing::KnownColor::CornflowerBlue, System::Drawing::KnownColor::Cornsilk, System::Drawing::KnownColor::Crimson, System::Drawing::KnownColor::Cyan, System::Drawing::KnownColor::DarkBlue, System::Drawing::KnownColor::DarkCyan, System::Drawing::KnownColor::DarkGoldenrod, System::Drawing::KnownColor::DarkGray, System::Drawing::KnownColor::DarkGreen, System::Drawing::KnownColor::DarkKhaki, System::Drawing::KnownColor::DarkMagenta, System::Drawing::KnownColor::DarkOliveGreen, System::Drawing::KnownColor::DarkOrange, System::Drawing::KnownColor::DarkOrchid, System::Drawing::KnownColor::DarkRed, System::Drawing::KnownColor::DarkSalmon, System::Drawing::KnownColor::DarkSeaGreen, System::Drawing::KnownColor::DarkSlateBlue, System::Drawing::KnownColor::DarkSlateGray, System::Drawing::KnownColor::DarkTurquoise, System::Drawing::KnownColor::DarkViolet, System::Drawing::KnownColor::DeepPink, System::Drawing::KnownColor::DeepSkyBlue, System::Drawing::KnownColor::DimGray, System::Drawing::KnownColor::DodgerBlue, System::Drawing::KnownColor::Firebrick, System::Drawing::KnownColor::FloralWhite, System::Drawing::KnownColor::ForestGreen, System::Drawing::KnownColor::Fuchsia, System::Drawing::KnownColor::Gainsboro, System::Drawing::KnownColor::GhostWhite, System::Drawing::KnownColor::Gold, System::Drawing::KnownColor::Goldenrod, System::Drawing::KnownColor::Gray, System::Drawing::KnownColor::Green, System::Drawing::KnownColor::GreenYellow, System::Drawing::KnownColor::Honeydew, System::Drawing::KnownColor::HotPink, System::Drawing::KnownColor::IndianRed, System::Drawing::KnownColor::Indigo, System::Drawing::KnownColor::Ivory, System::Drawing::KnownColor::Khaki, System::Drawing::KnownColor::Lavender, System::Drawing::KnownColor::LavenderBlush, System::Drawing::KnownColor::LawnGreen, System::Drawing::KnownColor::LemonChiffon, System::Drawing::KnownColor::LightBlue, System::Drawing::KnownColor::LightCoral, System::Drawing::KnownColor::LightCyan, System::Drawing::KnownColor::LightGoldenrodYellow, System::Drawing::KnownColor::LightGray, System::Drawing::KnownColor::LightGreen, System::Drawing::KnownColor::LightPink, System::Drawing::KnownColor::LightSalmon, System::Drawing::KnownColor::LightSeaGreen, System::Drawing::KnownColor::LightSkyBlue, System::Drawing::KnownColor::LightSlateGray, System::Drawing::KnownColor::LightSteelBlue, System::Drawing::KnownColor::LightYellow, System::Drawing::KnownColor::Lime, System::Drawing::KnownColor::LimeGreen, System::Drawing::KnownColor::Linen, System::Drawing::KnownColor::Magenta, System::Drawing::KnownColor::Maroon, System::Drawing::KnownColor::MediumAquamarine, System::Drawing::KnownColor::MediumBlue, System::Drawing::KnownColor::MediumOrchid, System::Drawing::KnownColor::MediumPurple, System::Drawing::KnownColor::MediumSeaGreen, System::Drawing::KnownColor::MediumSlateBlue, System::Drawing::KnownColor::MediumSpringGreen, System::Drawing::KnownColor::MediumTurquoise, System::Drawing::KnownColor::MediumVioletRed, System::Drawing::KnownColor::MidnightBlue, System::Drawing::KnownColor::MintCream, System::Drawing::KnownColor::MistyRose, System::Drawing::KnownColor::Moccasin, System::Drawing::KnownColor::NavajoWhite, System::Drawing::KnownColor::Navy, System::Drawing::KnownColor::OldLace, System::Drawing::KnownColor::Olive, System::Drawing::KnownColor::OliveDrab, System::Drawing::KnownColor::Orange, System::Drawing::KnownColor::OrangeRed, System::Drawing::KnownColor::Orchid, System::Drawing::KnownColor::PaleGoldenrod, System::Drawing::KnownColor::PaleGreen, System::Drawing::KnownColor::PaleTurquoise, System::Drawing::KnownColor::PaleVioletRed, System::Drawing::KnownColor::PapayaWhip, System::Drawing::KnownColor::PeachPuff, System::Drawing::KnownColor::Peru, System::Drawing::KnownColor::Pink, System::Drawing::KnownColor::Plum, System::Drawing::KnownColor::PowderBlue, System::Drawing::KnownColor::Purple, System::Drawing::KnownColor::Red, System::Drawing::KnownColor::RosyBrown, System::Drawing::KnownColor::RoyalBlue, System::Drawing::KnownColor::SaddleBrown, System::Drawing::KnownColor::Salmon, System::Drawing::KnownColor::SandyBrown, System::Drawing::KnownColor::SeaGreen, System::Drawing::KnownColor::SeaShell, System::Drawing::KnownColor::Sienna, System::Drawing::KnownColor::Silver, System::Drawing::KnownColor::SkyBlue, System::Drawing::KnownColor::SlateBlue, System::Drawing::KnownColor::SlateGray, System::Drawing::KnownColor::Snow, System::Drawing::KnownColor::SpringGreen, System::Drawing::KnownColor::SteelBlue, System::Drawing::KnownColor::Tan, System::Drawing::KnownColor::Teal, System::Drawing::KnownColor::Thistle, System::Drawing::KnownColor::Tomato, System::Drawing::KnownColor::Turquoise, System::Drawing::KnownColor::Violet, System::Drawing::KnownColor::Wheat, System::Drawing::KnownColor::White, System::Drawing::KnownColor::WhiteSmoke, System::Drawing::KnownColor::Yellow, System::Drawing::KnownColor::YellowGreen, System::Drawing::KnownColor::ButtonFace, System::Drawing::KnownColor::ButtonHighlight, System::Drawing::KnownColor::ButtonShadow, System::Drawing::KnownColor::GradientActiveCaption, System::Drawing::KnownColor::GradientInactiveCaption, System::Drawing::KnownColor::MenuBar, System::Drawing::KnownColor::MenuHighlight, System::Drawing::KnownColor::ActiveBorder, System::Drawing::KnownColor::ActiveCaption, System::Drawing::KnownColor::ActiveCaptionText, System::Drawing::KnownColor::AppWorkspace, System::Drawing::KnownColor::Control, System::Drawing::KnownColor::ControlDark, System::Drawing::KnownColor::ControlDarkDark, System::Drawing::KnownColor::ControlLight, System::Drawing::KnownColor::ControlLightLight, System::Drawing::KnownColor::ControlText, System::Drawing::KnownColor::Desktop, System::Drawing::KnownColor::GrayText, System::Drawing::KnownColor::Highlight, System::Drawing::KnownColor::HighlightText, System::Drawing::KnownColor::HotTrack, System::Drawing::KnownColor::InactiveBorder, System::Drawing::KnownColor::InactiveCaption, System::Drawing::KnownColor::InactiveCaptionText, System::Drawing::KnownColor::Info, System::Drawing::KnownColor::InfoText, System::Drawing::KnownColor::Menu, System::Drawing::KnownColor::MenuText, System::Drawing::KnownColor::ScrollBar, System::Drawing::KnownColor::Window, System::Drawing::KnownColor::WindowFrame, System::Drawing::KnownColor::WindowText, System::Drawing::KnownColor::Transparent, System::Drawing::KnownColor::AliceBlue, System::Drawing::KnownColor::AntiqueWhite, System::Drawing::KnownColor::Aqua, System::Drawing::KnownColor::Aquamarine, System::Drawing::KnownColor::Azure, System::Drawing::KnownColor::Beige, System::Drawing::KnownColor::Bisque, System::Drawing::KnownColor::Black, System::Drawing::KnownColor::BlanchedAlmond, System::Drawing::KnownColor::Blue, System::Drawing::KnownColor::BlueViolet, System::Drawing::KnownColor::Brown, System::Drawing::KnownColor::BurlyWood, System::Drawing::KnownColor::CadetBlue, System::Drawing::KnownColor::Chartreuse, System::Drawing::KnownColor::Chocolate, System::Drawing::KnownColor::Coral, System::Drawing::KnownColor::CornflowerBlue, System::Drawing::KnownColor::Cornsilk, System::Drawing::KnownColor::Crimson, System::Drawing::KnownColor::Cyan, System::Drawing::KnownColor::DarkBlue, System::Drawing::KnownColor::DarkCyan, System::Drawing::KnownColor::DarkGoldenrod, System::Drawing::KnownColor::DarkGray, System::Drawing::KnownColor::DarkGreen, System::Drawing::KnownColor::DarkKhaki, System::Drawing::KnownColor::DarkMagenta, System::Drawing::KnownColor::DarkOliveGreen, System::Drawing::KnownColor::DarkOrange, System::Drawing::KnownColor::DarkOrchid, System::Drawing::KnownColor::DarkRed, System::Drawing::KnownColor::DarkSalmon, System::Drawing::KnownColor::DarkSeaGreen, System::Drawing::KnownColor::DarkSlateBlue, System::Drawing::KnownColor::DarkSlateGray, System::Drawing::KnownColor::DarkTurquoise, System::Drawing::KnownColor::DarkViolet, System::Drawing::KnownColor::DeepPink, System::Drawing::KnownColor::DeepSkyBlue, System::Drawing::KnownColor::DimGray, System::Drawing::KnownColor::DodgerBlue, System::Drawing::KnownColor::Firebrick, System::Drawing::KnownColor::FloralWhite, System::Drawing::KnownColor::ForestGreen, System::Drawing::KnownColor::Fuchsia, System::Drawing::KnownColor::Gainsboro, System::Drawing::KnownColor::GhostWhite, System::Drawing::KnownColor::Gold, System::Drawing::KnownColor::Goldenrod, System::Drawing::KnownColor::Gray, System::Drawing::KnownColor::Green, System::Drawing::KnownColor::GreenYellow, System::Drawing::KnownColor::Honeydew, System::Drawing::KnownColor::HotPink, System::Drawing::KnownColor::IndianRed, System::Drawing::KnownColor::Indigo, System::Drawing::KnownColor::Ivory, System::Drawing::KnownColor::Khaki, System::Drawing::KnownColor::Lavender, System::Drawing::KnownColor::LavenderBlush, System::Drawing::KnownColor::LawnGreen, System::Drawing::KnownColor::LemonChiffon, System::Drawing::KnownColor::LightBlue, System::Drawing::KnownColor::LightCoral, System::Drawing::KnownColor::LightCyan, System::Drawing::KnownColor::LightGoldenrodYellow, System::Drawing::KnownColor::LightGray, System::Drawing::KnownColor::LightGreen, System::Drawing::KnownColor::LightPink, System::Drawing::KnownColor::LightSalmon, System::Drawing::KnownColor::LightSeaGreen, System::Drawing::KnownColor::LightSkyBlue, System::Drawing::KnownColor::LightSlateGray, System::Drawing::KnownColor::LightSteelBlue, System::Drawing::KnownColor::LightYellow, System::Drawing::KnownColor::Lime, System::Drawing::KnownColor::LimeGreen, System::Drawing::KnownColor::Linen, System::Drawing::KnownColor::Magenta, System::Drawing::KnownColor::Maroon, System::Drawing::KnownColor::MediumAquamarine, System::Drawing::KnownColor::MediumBlue, System::Drawing::KnownColor::MediumOrchid, System::Drawing::KnownColor::MediumPurple, System::Drawing::KnownColor::MediumSeaGreen, System::Drawing::KnownColor::MediumSlateBlue, System::Drawing::KnownColor::MediumSpringGreen, System::Drawing::KnownColor::MediumTurquoise, System::Drawing::KnownColor::MediumVioletRed, System::Drawing::KnownColor::MidnightBlue, System::Drawing::KnownColor::MintCream, System::Drawing::KnownColor::MistyRose, System::Drawing::KnownColor::Moccasin, System::Drawing::KnownColor::NavajoWhite, System::Drawing::KnownColor::Navy, System::Drawing::KnownColor::OldLace, System::Drawing::KnownColor::Olive, System::Drawing::KnownColor::OliveDrab, System::Drawing::KnownColor::Orange, System::Drawing::KnownColor::OrangeRed, System::Drawing::KnownColor::Orchid, System::Drawing::KnownColor::PaleGoldenrod, System::Drawing::KnownColor::PaleGreen, System::Drawing::KnownColor::PaleTurquoise, System::Drawing::KnownColor::PaleVioletRed, System::Drawing::KnownColor::PapayaWhip, System::Drawing::KnownColor::PeachPuff, System::Drawing::KnownColor::Peru, System::Drawing::KnownColor::Pink, System::Drawing::KnownColor::Plum, System::Drawing::KnownColor::PowderBlue, System::Drawing::KnownColor::Purple, System::Drawing::KnownColor::Red, System::Drawing::KnownColor::RosyBrown, System::Drawing::KnownColor::RoyalBlue, System::Drawing::KnownColor::SaddleBrown, System::Drawing::KnownColor::Salmon, System::Drawing::KnownColor::SandyBrown, System::Drawing::KnownColor::SeaGreen, System::Drawing::KnownColor::SeaShell, System::Drawing::KnownColor::Sienna, System::Drawing::KnownColor::Silver, System::Drawing::KnownColor::SkyBlue, System::Drawing::KnownColor::SlateBlue, System::Drawing::KnownColor::SlateGray, System::Drawing::KnownColor::Snow, System::Drawing::KnownColor::SpringGreen, System::Drawing::KnownColor::SteelBlue, System::Drawing::KnownColor::Tan, System::Drawing::KnownColor::Teal, System::Drawing::KnownColor::Thistle, System::Drawing::KnownColor::Tomato, System::Drawing::KnownColor::Turquoise, System::Drawing::KnownColor::Violet, System::Drawing::KnownColor::Wheat, System::Drawing::KnownColor::White, System::Drawing::KnownColor::WhiteSmoke, System::Drawing::KnownColor::Yellow, System::Drawing::KnownColor::YellowGreen, System::Drawing::KnownColor::ButtonFace, System::Drawing::KnownColor::ButtonHighlight, System::Drawing::KnownColor::ButtonShadow, System::Drawing::KnownColor::GradientActiveCaption, System::Drawing::KnownColor::GradientInactiveCaption, System::Drawing::KnownColor::MenuBar, System::Drawing::KnownColor::MenuHighlight, System::Drawing::Color::Empty});
			this->cddLowColor->Location = System::Drawing::Point(108, 50);
			this->cddLowColor->Name = "cddLowColor";
			this->cddLowColor->Size = System::Drawing::Size(181, 22);
			this->cddLowColor->TabIndex = 3;
			this->cddLowColor->Value = System::Drawing::Color::Empty;
			// 
			// lblOrFrom1
			// 
			this->lblOrFrom1->AutoSize = true;
			this->lblOrFrom1->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->lblOrFrom1->Location = System::Drawing::Point(112, 34);
			this->lblOrFrom1->Name = "lblOrFrom1";
			this->lblOrFrom1->Size = System::Drawing::Size(93, 13);
			this->lblOrFrom1->TabIndex = 2;
			this->lblOrFrom1->Text = "or select by name:";
			// 
			// llLowColor
			// 
			this->llLowColor->AutoSize = true;
			this->llLowColor->Location = System::Drawing::Point(112, 18);
			this->llLowColor->Name = "llLowColor";
			this->llLowColor->Size = System::Drawing::Size(124, 13);
			this->llLowColor->TabIndex = 0;
			this->llLowColor->TabStop = true;
			this->llLowColor->Text = "Select from color palette";
			this->tipColorRamp->SetToolTip(this->llLowColor, "Left Click to edit Start Color");
			this->llLowColor->VisitedLinkColor = System::Drawing::Color::Blue;
			this->llLowColor->LinkClicked += gcnew System::Windows::Forms::LinkLabelLinkClickedEventHandler(this, &RampColorDialog::llLowColor_LinkClicked);
			// 
			// lblLowColor
			// 
			this->lblLowColor->BackColor = System::Drawing::Color::White;
			this->lblLowColor->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;
			this->lblLowColor->Location = System::Drawing::Point(26, 28);
			this->lblLowColor->Name = "lblLowColor";
			this->lblLowColor->Size = System::Drawing::Size(42, 39);
			this->lblLowColor->TabIndex = 1;
			this->tipColorRamp->SetToolTip(this->lblLowColor, "Right Click to edit.");
			// 
			// grpHighColor
			// 
			this->grpHighColor->Controls->Add(this->cddHighColor);
			this->grpHighColor->Controls->Add(this->label1);
			this->grpHighColor->Controls->Add(this->llHighColor);
			this->grpHighColor->Controls->Add(this->lblHighColor);
			this->grpHighColor->Font = gcnew System::Drawing::Font("Tahoma", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->grpHighColor->Location = System::Drawing::Point(6, 112);
			this->grpHighColor->Name = "grpHighColor";
			this->grpHighColor->Size = System::Drawing::Size(295, 87);
			this->grpHighColor->TabIndex = 1;
			this->grpHighColor->TabStop = false;
			this->grpHighColor->Text = "High Value Color";
			// 
			// cddHighColor
			// 
			this->cddHighColor->DrawMode = System::Windows::Forms::DrawMode::OwnerDrawFixed;
			this->cddHighColor->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cddHighColor->FormattingEnabled = true;
			this->cddHighColor->Items->AddRange(gcnew array<System::Object^>(523) {System::Drawing::KnownColor::ActiveBorder, System::Drawing::KnownColor::ActiveCaption, System::Drawing::KnownColor::ActiveCaptionText, System::Drawing::KnownColor::AppWorkspace, System::Drawing::KnownColor::Control, System::Drawing::KnownColor::ControlDark, System::Drawing::KnownColor::ControlDarkDark, System::Drawing::KnownColor::ControlLight, System::Drawing::KnownColor::ControlLightLight, System::Drawing::KnownColor::ControlText, System::Drawing::KnownColor::Desktop, System::Drawing::KnownColor::GrayText, System::Drawing::KnownColor::Highlight, System::Drawing::KnownColor::HighlightText, System::Drawing::KnownColor::HotTrack, System::Drawing::KnownColor::InactiveBorder, System::Drawing::KnownColor::InactiveCaption, System::Drawing::KnownColor::InactiveCaptionText, System::Drawing::KnownColor::Info, System::Drawing::KnownColor::InfoText, System::Drawing::KnownColor::Menu, System::Drawing::KnownColor::MenuText, System::Drawing::KnownColor::ScrollBar, System::Drawing::KnownColor::Window, System::Drawing::KnownColor::WindowFrame, System::Drawing::KnownColor::WindowText, System::Drawing::KnownColor::Transparent, System::Drawing::KnownColor::AliceBlue, System::Drawing::KnownColor::AntiqueWhite, System::Drawing::KnownColor::Aqua, System::Drawing::KnownColor::Aquamarine, System::Drawing::KnownColor::Azure, System::Drawing::KnownColor::Beige, System::Drawing::KnownColor::Bisque, System::Drawing::KnownColor::Black, System::Drawing::KnownColor::BlanchedAlmond, System::Drawing::KnownColor::Blue, System::Drawing::KnownColor::BlueViolet, System::Drawing::KnownColor::Brown, System::Drawing::KnownColor::BurlyWood, System::Drawing::KnownColor::CadetBlue, System::Drawing::KnownColor::Chartreuse, System::Drawing::KnownColor::Chocolate, System::Drawing::KnownColor::Coral, System::Drawing::KnownColor::CornflowerBlue, System::Drawing::KnownColor::Cornsilk, System::Drawing::KnownColor::Crimson, System::Drawing::KnownColor::Cyan, System::Drawing::KnownColor::DarkBlue, System::Drawing::KnownColor::DarkCyan, System::Drawing::KnownColor::DarkGoldenrod, System::Drawing::KnownColor::DarkGray, System::Drawing::KnownColor::DarkGreen, System::Drawing::KnownColor::DarkKhaki, System::Drawing::KnownColor::DarkMagenta, System::Drawing::KnownColor::DarkOliveGreen, System::Drawing::KnownColor::DarkOrange, System::Drawing::KnownColor::DarkOrchid, System::Drawing::KnownColor::DarkRed, System::Drawing::KnownColor::DarkSalmon, System::Drawing::KnownColor::DarkSeaGreen, System::Drawing::KnownColor::DarkSlateBlue, System::Drawing::KnownColor::DarkSlateGray, System::Drawing::KnownColor::DarkTurquoise, System::Drawing::KnownColor::DarkViolet, System::Drawing::KnownColor::DeepPink, System::Drawing::KnownColor::DeepSkyBlue, System::Drawing::KnownColor::DimGray, System::Drawing::KnownColor::DodgerBlue, System::Drawing::KnownColor::Firebrick, System::Drawing::KnownColor::FloralWhite, System::Drawing::KnownColor::ForestGreen, System::Drawing::KnownColor::Fuchsia, System::Drawing::KnownColor::Gainsboro, System::Drawing::KnownColor::GhostWhite, System::Drawing::KnownColor::Gold, System::Drawing::KnownColor::Goldenrod, System::Drawing::KnownColor::Gray, System::Drawing::KnownColor::Green, System::Drawing::KnownColor::GreenYellow, System::Drawing::KnownColor::Honeydew, System::Drawing::KnownColor::HotPink, System::Drawing::KnownColor::IndianRed, System::Drawing::KnownColor::Indigo, System::Drawing::KnownColor::Ivory, System::Drawing::KnownColor::Khaki, System::Drawing::KnownColor::Lavender, System::Drawing::KnownColor::LavenderBlush, System::Drawing::KnownColor::LawnGreen, System::Drawing::KnownColor::LemonChiffon, System::Drawing::KnownColor::LightBlue, System::Drawing::KnownColor::LightCoral, System::Drawing::KnownColor::LightCyan, System::Drawing::KnownColor::LightGoldenrodYellow, System::Drawing::KnownColor::LightGray, System::Drawing::KnownColor::LightGreen, System::Drawing::KnownColor::LightPink, System::Drawing::KnownColor::LightSalmon, System::Drawing::KnownColor::LightSeaGreen, System::Drawing::KnownColor::LightSkyBlue, System::Drawing::KnownColor::LightSlateGray, System::Drawing::KnownColor::LightSteelBlue, System::Drawing::KnownColor::LightYellow, System::Drawing::KnownColor::Lime, System::Drawing::KnownColor::LimeGreen, System::Drawing::KnownColor::Linen, System::Drawing::KnownColor::Magenta, System::Drawing::KnownColor::Maroon, System::Drawing::KnownColor::MediumAquamarine, System::Drawing::KnownColor::MediumBlue, System::Drawing::KnownColor::MediumOrchid, System::Drawing::KnownColor::MediumPurple, System::Drawing::KnownColor::MediumSeaGreen, System::Drawing::KnownColor::MediumSlateBlue, System::Drawing::KnownColor::MediumSpringGreen, System::Drawing::KnownColor::MediumTurquoise, System::Drawing::KnownColor::MediumVioletRed, System::Drawing::KnownColor::MidnightBlue, System::Drawing::KnownColor::MintCream, System::Drawing::KnownColor::MistyRose, System::Drawing::KnownColor::Moccasin, System::Drawing::KnownColor::NavajoWhite, System::Drawing::KnownColor::Navy, System::Drawing::KnownColor::OldLace, System::Drawing::KnownColor::Olive, System::Drawing::KnownColor::OliveDrab, System::Drawing::KnownColor::Orange, System::Drawing::KnownColor::OrangeRed, System::Drawing::KnownColor::Orchid, System::Drawing::KnownColor::PaleGoldenrod, System::Drawing::KnownColor::PaleGreen, System::Drawing::KnownColor::PaleTurquoise, System::Drawing::KnownColor::PaleVioletRed, System::Drawing::KnownColor::PapayaWhip, System::Drawing::KnownColor::PeachPuff, System::Drawing::KnownColor::Peru, System::Drawing::KnownColor::Pink, System::Drawing::KnownColor::Plum, System::Drawing::KnownColor::PowderBlue, System::Drawing::KnownColor::Purple, System::Drawing::KnownColor::Red, System::Drawing::KnownColor::RosyBrown, System::Drawing::KnownColor::RoyalBlue, System::Drawing::KnownColor::SaddleBrown, System::Drawing::KnownColor::Salmon, System::Drawing::KnownColor::SandyBrown, System::Drawing::KnownColor::SeaGreen, System::Drawing::KnownColor::SeaShell, System::Drawing::KnownColor::Sienna, System::Drawing::KnownColor::Silver, System::Drawing::KnownColor::SkyBlue, System::Drawing::KnownColor::SlateBlue, System::Drawing::KnownColor::SlateGray, System::Drawing::KnownColor::Snow, System::Drawing::KnownColor::SpringGreen, System::Drawing::KnownColor::SteelBlue, System::Drawing::KnownColor::Tan, System::Drawing::KnownColor::Teal, System::Drawing::KnownColor::Thistle, System::Drawing::KnownColor::Tomato, System::Drawing::KnownColor::Turquoise, System::Drawing::KnownColor::Violet, System::Drawing::KnownColor::Wheat, System::Drawing::KnownColor::White, System::Drawing::KnownColor::WhiteSmoke, System::Drawing::KnownColor::Yellow, System::Drawing::KnownColor::YellowGreen, System::Drawing::KnownColor::ButtonFace, System::Drawing::KnownColor::ButtonHighlight, System::Drawing::KnownColor::ButtonShadow, System::Drawing::KnownColor::GradientActiveCaption, System::Drawing::KnownColor::GradientInactiveCaption, System::Drawing::KnownColor::MenuBar, System::Drawing::KnownColor::MenuHighlight, System::Drawing::KnownColor::ActiveBorder, System::Drawing::KnownColor::ActiveCaption, System::Drawing::KnownColor::ActiveCaptionText, System::Drawing::KnownColor::AppWorkspace, System::Drawing::KnownColor::Control, System::Drawing::KnownColor::ControlDark, System::Drawing::KnownColor::ControlDarkDark, System::Drawing::KnownColor::ControlLight, System::Drawing::KnownColor::ControlLightLight, System::Drawing::KnownColor::ControlText, System::Drawing::KnownColor::Desktop, System::Drawing::KnownColor::GrayText, System::Drawing::KnownColor::Highlight, System::Drawing::KnownColor::HighlightText, System::Drawing::KnownColor::HotTrack, System::Drawing::KnownColor::InactiveBorder, System::Drawing::KnownColor::InactiveCaption, System::Drawing::KnownColor::InactiveCaptionText, System::Drawing::KnownColor::Info, System::Drawing::KnownColor::InfoText, System::Drawing::KnownColor::Menu, System::Drawing::KnownColor::MenuText, System::Drawing::KnownColor::ScrollBar, System::Drawing::KnownColor::Window, System::Drawing::KnownColor::WindowFrame, System::Drawing::KnownColor::WindowText, System::Drawing::KnownColor::Transparent, System::Drawing::KnownColor::AliceBlue, System::Drawing::KnownColor::AntiqueWhite, System::Drawing::KnownColor::Aqua, System::Drawing::KnownColor::Aquamarine, System::Drawing::KnownColor::Azure, System::Drawing::KnownColor::Beige, System::Drawing::KnownColor::Bisque, System::Drawing::KnownColor::Black, System::Drawing::KnownColor::BlanchedAlmond, System::Drawing::KnownColor::Blue, System::Drawing::KnownColor::BlueViolet, System::Drawing::KnownColor::Brown, System::Drawing::KnownColor::BurlyWood, System::Drawing::KnownColor::CadetBlue, System::Drawing::KnownColor::Chartreuse, System::Drawing::KnownColor::Chocolate, System::Drawing::KnownColor::Coral, System::Drawing::KnownColor::CornflowerBlue, System::Drawing::KnownColor::Cornsilk, System::Drawing::KnownColor::Crimson, System::Drawing::KnownColor::Cyan, System::Drawing::KnownColor::DarkBlue, System::Drawing::KnownColor::DarkCyan, System::Drawing::KnownColor::DarkGoldenrod, System::Drawing::KnownColor::DarkGray, System::Drawing::KnownColor::DarkGreen, System::Drawing::KnownColor::DarkKhaki, System::Drawing::KnownColor::DarkMagenta, System::Drawing::KnownColor::DarkOliveGreen, System::Drawing::KnownColor::DarkOrange, System::Drawing::KnownColor::DarkOrchid, System::Drawing::KnownColor::DarkRed, System::Drawing::KnownColor::DarkSalmon, System::Drawing::KnownColor::DarkSeaGreen, System::Drawing::KnownColor::DarkSlateBlue, System::Drawing::KnownColor::DarkSlateGray, System::Drawing::KnownColor::DarkTurquoise, System::Drawing::KnownColor::DarkViolet, System::Drawing::KnownColor::DeepPink, System::Drawing::KnownColor::DeepSkyBlue, System::Drawing::KnownColor::DimGray, System::Drawing::KnownColor::DodgerBlue, System::Drawing::KnownColor::Firebrick, System::Drawing::KnownColor::FloralWhite, System::Drawing::KnownColor::ForestGreen, System::Drawing::KnownColor::Fuchsia, System::Drawing::KnownColor::Gainsboro, System::Drawing::KnownColor::GhostWhite, System::Drawing::KnownColor::Gold, System::Drawing::KnownColor::Goldenrod, System::Drawing::KnownColor::Gray, System::Drawing::KnownColor::Green, System::Drawing::KnownColor::GreenYellow, System::Drawing::KnownColor::Honeydew, System::Drawing::KnownColor::HotPink, System::Drawing::KnownColor::IndianRed, System::Drawing::KnownColor::Indigo, System::Drawing::KnownColor::Ivory, System::Drawing::KnownColor::Khaki, System::Drawing::KnownColor::Lavender, System::Drawing::KnownColor::LavenderBlush, System::Drawing::KnownColor::LawnGreen, System::Drawing::KnownColor::LemonChiffon, System::Drawing::KnownColor::LightBlue, System::Drawing::KnownColor::LightCoral, System::Drawing::KnownColor::LightCyan, System::Drawing::KnownColor::LightGoldenrodYellow, System::Drawing::KnownColor::LightGray, System::Drawing::KnownColor::LightGreen, System::Drawing::KnownColor::LightPink, System::Drawing::KnownColor::LightSalmon, System::Drawing::KnownColor::LightSeaGreen, System::Drawing::KnownColor::LightSkyBlue, System::Drawing::KnownColor::LightSlateGray, System::Drawing::KnownColor::LightSteelBlue, System::Drawing::KnownColor::LightYellow, System::Drawing::KnownColor::Lime, System::Drawing::KnownColor::LimeGreen, System::Drawing::KnownColor::Linen, System::Drawing::KnownColor::Magenta, System::Drawing::KnownColor::Maroon, System::Drawing::KnownColor::MediumAquamarine, System::Drawing::KnownColor::MediumBlue, System::Drawing::KnownColor::MediumOrchid, System::Drawing::KnownColor::MediumPurple, System::Drawing::KnownColor::MediumSeaGreen, System::Drawing::KnownColor::MediumSlateBlue, System::Drawing::KnownColor::MediumSpringGreen, System::Drawing::KnownColor::MediumTurquoise, System::Drawing::KnownColor::MediumVioletRed, System::Drawing::KnownColor::MidnightBlue, System::Drawing::KnownColor::MintCream, System::Drawing::KnownColor::MistyRose, System::Drawing::KnownColor::Moccasin, System::Drawing::KnownColor::NavajoWhite, System::Drawing::KnownColor::Navy, System::Drawing::KnownColor::OldLace, System::Drawing::KnownColor::Olive, System::Drawing::KnownColor::OliveDrab, System::Drawing::KnownColor::Orange, System::Drawing::KnownColor::OrangeRed, System::Drawing::KnownColor::Orchid, System::Drawing::KnownColor::PaleGoldenrod, System::Drawing::KnownColor::PaleGreen, System::Drawing::KnownColor::PaleTurquoise, System::Drawing::KnownColor::PaleVioletRed, System::Drawing::KnownColor::PapayaWhip, System::Drawing::KnownColor::PeachPuff, System::Drawing::KnownColor::Peru, System::Drawing::KnownColor::Pink, System::Drawing::KnownColor::Plum, System::Drawing::KnownColor::PowderBlue, System::Drawing::KnownColor::Purple, System::Drawing::KnownColor::Red, System::Drawing::KnownColor::RosyBrown, System::Drawing::KnownColor::RoyalBlue, System::Drawing::KnownColor::SaddleBrown, System::Drawing::KnownColor::Salmon, System::Drawing::KnownColor::SandyBrown, System::Drawing::KnownColor::SeaGreen, System::Drawing::KnownColor::SeaShell, System::Drawing::KnownColor::Sienna, System::Drawing::KnownColor::Silver, System::Drawing::KnownColor::SkyBlue, System::Drawing::KnownColor::SlateBlue, System::Drawing::KnownColor::SlateGray, System::Drawing::KnownColor::Snow, System::Drawing::KnownColor::SpringGreen, System::Drawing::KnownColor::SteelBlue, System::Drawing::KnownColor::Tan, System::Drawing::KnownColor::Teal, System::Drawing::KnownColor::Thistle, System::Drawing::KnownColor::Tomato, System::Drawing::KnownColor::Turquoise, System::Drawing::KnownColor::Violet, System::Drawing::KnownColor::Wheat, System::Drawing::KnownColor::White, System::Drawing::KnownColor::WhiteSmoke, System::Drawing::KnownColor::Yellow, System::Drawing::KnownColor::YellowGreen, System::Drawing::KnownColor::ButtonFace, System::Drawing::KnownColor::ButtonHighlight, System::Drawing::KnownColor::ButtonShadow, System::Drawing::KnownColor::GradientActiveCaption, System::Drawing::KnownColor::GradientInactiveCaption, System::Drawing::KnownColor::MenuBar, System::Drawing::KnownColor::MenuHighlight, System::Drawing::KnownColor::ActiveBorder, System::Drawing::KnownColor::ActiveCaption, System::Drawing::KnownColor::ActiveCaptionText, System::Drawing::KnownColor::AppWorkspace, System::Drawing::KnownColor::Control, System::Drawing::KnownColor::ControlDark, System::Drawing::KnownColor::ControlDarkDark, System::Drawing::KnownColor::ControlLight, System::Drawing::KnownColor::ControlLightLight, System::Drawing::KnownColor::ControlText, System::Drawing::KnownColor::Desktop, System::Drawing::KnownColor::GrayText, System::Drawing::KnownColor::Highlight, System::Drawing::KnownColor::HighlightText, System::Drawing::KnownColor::HotTrack, System::Drawing::KnownColor::InactiveBorder, System::Drawing::KnownColor::InactiveCaption, System::Drawing::KnownColor::InactiveCaptionText, System::Drawing::KnownColor::Info, System::Drawing::KnownColor::InfoText, System::Drawing::KnownColor::Menu, System::Drawing::KnownColor::MenuText, System::Drawing::KnownColor::ScrollBar, System::Drawing::KnownColor::Window, System::Drawing::KnownColor::WindowFrame, System::Drawing::KnownColor::WindowText, System::Drawing::KnownColor::Transparent, System::Drawing::KnownColor::AliceBlue, System::Drawing::KnownColor::AntiqueWhite, System::Drawing::KnownColor::Aqua, System::Drawing::KnownColor::Aquamarine, System::Drawing::KnownColor::Azure, System::Drawing::KnownColor::Beige, System::Drawing::KnownColor::Bisque, System::Drawing::KnownColor::Black, System::Drawing::KnownColor::BlanchedAlmond, System::Drawing::KnownColor::Blue, System::Drawing::KnownColor::BlueViolet, System::Drawing::KnownColor::Brown, System::Drawing::KnownColor::BurlyWood, System::Drawing::KnownColor::CadetBlue, System::Drawing::KnownColor::Chartreuse, System::Drawing::KnownColor::Chocolate, System::Drawing::KnownColor::Coral, System::Drawing::KnownColor::CornflowerBlue, System::Drawing::KnownColor::Cornsilk, System::Drawing::KnownColor::Crimson, System::Drawing::KnownColor::Cyan, System::Drawing::KnownColor::DarkBlue, System::Drawing::KnownColor::DarkCyan, System::Drawing::KnownColor::DarkGoldenrod, System::Drawing::KnownColor::DarkGray, System::Drawing::KnownColor::DarkGreen, System::Drawing::KnownColor::DarkKhaki, System::Drawing::KnownColor::DarkMagenta, System::Drawing::KnownColor::DarkOliveGreen, System::Drawing::KnownColor::DarkOrange, System::Drawing::KnownColor::DarkOrchid, System::Drawing::KnownColor::DarkRed, System::Drawing::KnownColor::DarkSalmon, System::Drawing::KnownColor::DarkSeaGreen, System::Drawing::KnownColor::DarkSlateBlue, System::Drawing::KnownColor::DarkSlateGray, System::Drawing::KnownColor::DarkTurquoise, System::Drawing::KnownColor::DarkViolet, System::Drawing::KnownColor::DeepPink, System::Drawing::KnownColor::DeepSkyBlue, System::Drawing::KnownColor::DimGray, System::Drawing::KnownColor::DodgerBlue, System::Drawing::KnownColor::Firebrick, System::Drawing::KnownColor::FloralWhite, System::Drawing::KnownColor::ForestGreen, System::Drawing::KnownColor::Fuchsia, System::Drawing::KnownColor::Gainsboro, System::Drawing::KnownColor::GhostWhite, System::Drawing::KnownColor::Gold, System::Drawing::KnownColor::Goldenrod, System::Drawing::KnownColor::Gray, System::Drawing::KnownColor::Green, System::Drawing::KnownColor::GreenYellow, System::Drawing::KnownColor::Honeydew, System::Drawing::KnownColor::HotPink, System::Drawing::KnownColor::IndianRed, System::Drawing::KnownColor::Indigo, System::Drawing::KnownColor::Ivory, System::Drawing::KnownColor::Khaki, System::Drawing::KnownColor::Lavender, System::Drawing::KnownColor::LavenderBlush, System::Drawing::KnownColor::LawnGreen, System::Drawing::KnownColor::LemonChiffon, System::Drawing::KnownColor::LightBlue, System::Drawing::KnownColor::LightCoral, System::Drawing::KnownColor::LightCyan, System::Drawing::KnownColor::LightGoldenrodYellow, System::Drawing::KnownColor::LightGray, System::Drawing::KnownColor::LightGreen, System::Drawing::KnownColor::LightPink, System::Drawing::KnownColor::LightSalmon, System::Drawing::KnownColor::LightSeaGreen, System::Drawing::KnownColor::LightSkyBlue, System::Drawing::KnownColor::LightSlateGray, System::Drawing::KnownColor::LightSteelBlue, System::Drawing::KnownColor::LightYellow, System::Drawing::KnownColor::Lime, System::Drawing::KnownColor::LimeGreen, System::Drawing::KnownColor::Linen, System::Drawing::KnownColor::Magenta, System::Drawing::KnownColor::Maroon, System::Drawing::KnownColor::MediumAquamarine, System::Drawing::KnownColor::MediumBlue, System::Drawing::KnownColor::MediumOrchid, System::Drawing::KnownColor::MediumPurple, System::Drawing::KnownColor::MediumSeaGreen, System::Drawing::KnownColor::MediumSlateBlue, System::Drawing::KnownColor::MediumSpringGreen, System::Drawing::KnownColor::MediumTurquoise, System::Drawing::KnownColor::MediumVioletRed, System::Drawing::KnownColor::MidnightBlue, System::Drawing::KnownColor::MintCream, System::Drawing::KnownColor::MistyRose, System::Drawing::KnownColor::Moccasin, System::Drawing::KnownColor::NavajoWhite, System::Drawing::KnownColor::Navy, System::Drawing::KnownColor::OldLace, System::Drawing::KnownColor::Olive, System::Drawing::KnownColor::OliveDrab, System::Drawing::KnownColor::Orange, System::Drawing::KnownColor::OrangeRed, System::Drawing::KnownColor::Orchid, System::Drawing::KnownColor::PaleGoldenrod, System::Drawing::KnownColor::PaleGreen, System::Drawing::KnownColor::PaleTurquoise, System::Drawing::KnownColor::PaleVioletRed, System::Drawing::KnownColor::PapayaWhip, System::Drawing::KnownColor::PeachPuff, System::Drawing::KnownColor::Peru, System::Drawing::KnownColor::Pink, System::Drawing::KnownColor::Plum, System::Drawing::KnownColor::PowderBlue, System::Drawing::KnownColor::Purple, System::Drawing::KnownColor::Red, System::Drawing::KnownColor::RosyBrown, System::Drawing::KnownColor::RoyalBlue, System::Drawing::KnownColor::SaddleBrown, System::Drawing::KnownColor::Salmon, System::Drawing::KnownColor::SandyBrown, System::Drawing::KnownColor::SeaGreen, System::Drawing::KnownColor::SeaShell, System::Drawing::KnownColor::Sienna, System::Drawing::KnownColor::Silver, System::Drawing::KnownColor::SkyBlue, System::Drawing::KnownColor::SlateBlue, System::Drawing::KnownColor::SlateGray, System::Drawing::KnownColor::Snow, System::Drawing::KnownColor::SpringGreen, System::Drawing::KnownColor::SteelBlue, System::Drawing::KnownColor::Tan, System::Drawing::KnownColor::Teal, System::Drawing::KnownColor::Thistle, System::Drawing::KnownColor::Tomato, System::Drawing::KnownColor::Turquoise, System::Drawing::KnownColor::Violet, System::Drawing::KnownColor::Wheat, System::Drawing::KnownColor::White, System::Drawing::KnownColor::WhiteSmoke, System::Drawing::KnownColor::Yellow, System::Drawing::KnownColor::YellowGreen, System::Drawing::KnownColor::ButtonFace, System::Drawing::KnownColor::ButtonHighlight, System::Drawing::KnownColor::ButtonShadow, System::Drawing::KnownColor::GradientActiveCaption, System::Drawing::KnownColor::GradientInactiveCaption, System::Drawing::KnownColor::MenuBar, System::Drawing::KnownColor::MenuHighlight, System::Drawing::Color::Empty});
			this->cddHighColor->Location = System::Drawing::Point(108, 50);
			this->cddHighColor->Name = "cddHighColor";
			this->cddHighColor->Size = System::Drawing::Size(181, 22);
			this->cddHighColor->TabIndex = 3;
			this->cddHighColor->Value = System::Drawing::Color::Empty;
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->label1->Location = System::Drawing::Point(112, 34);
			this->label1->Name = "label1";
			this->label1->Size = System::Drawing::Size(93, 13);
			this->label1->TabIndex = 2;
			this->label1->Text = "or select by name:";
			// 
			// llHighColor
			// 
			this->llHighColor->AutoSize = true;
			this->llHighColor->Location = System::Drawing::Point(112, 18);
			this->llHighColor->Name = "llHighColor";
			this->llHighColor->Size = System::Drawing::Size(124, 13);
			this->llHighColor->TabIndex = 0;
			this->llHighColor->TabStop = true;
			this->llHighColor->Text = "Select from color palette";
			this->llHighColor->VisitedLinkColor = System::Drawing::Color::Blue;
			this->llHighColor->LinkClicked += gcnew System::Windows::Forms::LinkLabelLinkClickedEventHandler(this, &RampColorDialog::llHighColor_LinkClicked);
			// 
			// lblHighColor
			// 
			this->lblHighColor->BackColor = System::Drawing::Color::White;
			this->lblHighColor->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;
			this->lblHighColor->Location = System::Drawing::Point(26, 31);
			this->lblHighColor->Name = "lblHighColor";
			this->lblHighColor->Size = System::Drawing::Size(42, 39);
			this->lblHighColor->TabIndex = 1;
			// 
			// grpPreview
			// 
			this->grpPreview->Anchor = System::Windows::Forms::AnchorStyles::Top;
			this->grpPreview->Controls->Add(this->lblMaximum);
			this->grpPreview->Controls->Add(this->lblMinimum);
			this->grpPreview->Controls->Add(this->lblPreview);
			this->grpPreview->Font = gcnew System::Drawing::Font("Tahoma", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->grpPreview->Location = System::Drawing::Point(327, 3);
			this->grpPreview->Name = "grpPreview";
			this->tableLayoutPanel1->SetRowSpan(this->grpPreview, 3);
			this->grpPreview->Size = System::Drawing::Size(111, 303);
			this->grpPreview->TabIndex = 2;
			this->grpPreview->TabStop = false;
			this->grpPreview->Text = "Preview";
			// 
			// lblMaximum
			// 
			this->lblMaximum->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->lblMaximum->Location = System::Drawing::Point(6, 277);
			this->lblMaximum->Name = "lblMaximum";
			this->lblMaximum->Size = System::Drawing::Size(60, 16);
			this->lblMaximum->TabIndex = 1;
			this->lblMaximum->Text = "100";
			this->lblMaximum->TextAlign = System::Drawing::ContentAlignment::TopRight;
			// 
			// lblMinimum
			// 
			this->lblMinimum->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->lblMinimum->Location = System::Drawing::Point(6, 29);
			this->lblMinimum->Name = "lblMinimum";
			this->lblMinimum->Size = System::Drawing::Size(60, 16);
			this->lblMinimum->TabIndex = 0;
			this->lblMinimum->Text = "0";
			this->lblMinimum->TextAlign = System::Drawing::ContentAlignment::TopRight;
			// 
			// lblPreview
			// 
			this->lblPreview->BackColor = System::Drawing::Color::White;
			this->lblPreview->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;
			this->lblPreview->Location = System::Drawing::Point(72, 29);
			this->lblPreview->Name = "lblPreview";
			this->lblPreview->Size = System::Drawing::Size(32, 264);
			this->lblPreview->TabIndex = 2;
			this->tipColorRamp->SetToolTip(this->lblPreview, "This shows what the color ramp will look like.");
			// 
			// lblNumBreaks
			// 
			this->lblNumBreaks->Anchor = System::Windows::Forms::AnchorStyles::Left;
			this->lblNumBreaks->AutoSize = true;
			this->lblNumBreaks->Font = gcnew System::Drawing::Font("Tahoma", 8.0F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->lblNumBreaks->Location = System::Drawing::Point(9, 6);
			this->lblNumBreaks->Name = "lblNumBreaks";
			this->lblNumBreaks->Size = System::Drawing::Size(96, 13);
			this->lblNumBreaks->TabIndex = 0;
			this->lblNumBreaks->Text = "&Number of Breaks:";
			// 
			// txtNumBreaks
			// 
			this->txtNumBreaks->Anchor = System::Windows::Forms::AnchorStyles::Right;
			this->txtNumBreaks->Location = System::Drawing::Point(129, 3);
			this->txtNumBreaks->Name = "txtNumBreaks";
			this->txtNumBreaks->Size = System::Drawing::Size(76, 20);
			this->txtNumBreaks->TabIndex = 1;
			this->tipColorRamp->SetToolTip(this->txtNumBreaks, "Specify the integer number of color breaks.");
			// 
			// chkContinuous
			// 
			this->chkContinuous->AutoSize = true;
			this->chkContinuous->Font = gcnew System::Drawing::Font("Tahoma", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->chkContinuous->Location = System::Drawing::Point(10, 35);
			this->chkContinuous->Margin = System::Windows::Forms::Padding(10, 3, 3, 3);
			this->chkContinuous->Name = "chkContinuous";
			this->chkContinuous->Size = System::Drawing::Size(122, 17);
			this->chkContinuous->TabIndex = 1;
			this->chkContinuous->Text = "&Continuous Coloring";
			this->tipColorRamp->SetToolTip(this->chkContinuous, "If this is checked, each colorbreak will be a range\r\nof values.  If left unchecke" + "d, each colorbreak\r\nwill hold a single color.\r\n");
			this->chkContinuous->UseVisualStyleBackColor = true;
			// 
			// radHue
			// 
			this->radHue->AutoSize = true;
			this->radHue->Checked = true;
			this->radHue->Font = gcnew System::Drawing::Font("Tahoma", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->radHue->Location = System::Drawing::Point(6, 12);
			this->radHue->Name = "radHue";
			this->radHue->Size = System::Drawing::Size(74, 17);
			this->radHue->TabIndex = 0;
			this->radHue->TabStop = true;
			this->radHue->Text = "&Hue Ramp";
			this->tipColorRamp->SetToolTip(this->radHue, "Range is spread across all hues, starting with the color in Base Color");
			this->radHue->UseVisualStyleBackColor = true;
			// 
			// radSaturation
			// 
			this->radSaturation->AutoSize = true;
			this->radSaturation->Font = gcnew System::Drawing::Font("Tahoma", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->radSaturation->Location = System::Drawing::Point(6, 35);
			this->radSaturation->Name = "radSaturation";
			this->radSaturation->Size = System::Drawing::Size(105, 17);
			this->radSaturation->TabIndex = 1;
			this->radSaturation->Text = "&Saturation Ramp";
			this->tipColorRamp->SetToolTip(this->radSaturation, "Colors range from fully saturated to unsaturaed\r\n");
			this->radSaturation->UseVisualStyleBackColor = true;
			// 
			// radAscending
			// 
			this->radAscending->AutoSize = true;
			this->radAscending->Font = gcnew System::Drawing::Font("Tahoma", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->radAscending->Location = System::Drawing::Point(22, 29);
			this->radAscending->Name = "radAscending";
			this->radAscending->Size = System::Drawing::Size(74, 17);
			this->radAscending->TabIndex = 0;
			this->radAscending->Text = "&Ascending";
			this->tipColorRamp->SetToolTip(this->radAscending, "Increasing Values have Increasing HSB");
			this->radAscending->UseVisualStyleBackColor = true;
			// 
			// radDescending
			// 
			this->radDescending->AutoSize = true;
			this->radDescending->Font = gcnew System::Drawing::Font("Tahoma", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->radDescending->Location = System::Drawing::Point(22, 55);
			this->radDescending->Name = "radDescending";
			this->radDescending->Size = System::Drawing::Size(80, 17);
			this->radDescending->TabIndex = 1;
			this->radDescending->Text = "&Descending";
			this->tipColorRamp->SetToolTip(this->radDescending, "Decreasing values have increasing HSB");
			this->radDescending->UseVisualStyleBackColor = true;
			// 
			// tabRampStyle
			// 
			this->tabRampStyle->Anchor = System::Windows::Forms::AnchorStyles::None;
			this->tabRampStyle->Controls->Add(this->tabTwoColorPage);
			this->tabRampStyle->Controls->Add(this->tabHSB);
			this->tabRampStyle->Font = gcnew System::Drawing::Font("Tahoma", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->tabRampStyle->Location = System::Drawing::Point(4, 63);
			this->tabRampStyle->Name = "tabRampStyle";
			this->tabRampStyle->SelectedIndex = 0;
			this->tabRampStyle->Size = System::Drawing::Size(315, 248);
			this->tabRampStyle->TabIndex = 3;
			// 
			// tabTwoColorPage
			// 
			this->tabTwoColorPage->BackColor = System::Drawing::Color::WhiteSmoke;
			this->tabTwoColorPage->Controls->Add(this->grpLowColor);
			this->tabTwoColorPage->Controls->Add(this->grpHighColor);
			this->tabTwoColorPage->Location = System::Drawing::Point(4, 22);
			this->tabTwoColorPage->Name = "tabTwoColorPage";
			this->tabTwoColorPage->Padding = System::Windows::Forms::Padding(3);
			this->tabTwoColorPage->Size = System::Drawing::Size(307, 222);
			this->tabTwoColorPage->TabIndex = 0;
			this->tabTwoColorPage->Text = "Color Range";
			// 
			// tabHSB
			// 
			this->tabHSB->BackColor = System::Drawing::Color::WhiteSmoke;
			this->tabHSB->Controls->Add(this->grbOrder);
			this->tabHSB->Controls->Add(this->radBrightness);
			this->tabHSB->Controls->Add(this->radSaturation);
			this->tabHSB->Controls->Add(this->radHue);
			this->tabHSB->Controls->Add(this->grpBaseColor);
			this->tabHSB->Location = System::Drawing::Point(4, 22);
			this->tabHSB->Name = "tabHSB";
			this->tabHSB->Padding = System::Windows::Forms::Padding(3);
			this->tabHSB->Size = System::Drawing::Size(307, 222);
			this->tabHSB->TabIndex = 1;
			this->tabHSB->Text = "Hue Saturation Brightness";
			// 
			// grbOrder
			// 
			this->grbOrder->Controls->Add(this->radAscending);
			this->grbOrder->Controls->Add(this->radDescending);
			this->grbOrder->Font = gcnew System::Drawing::Font("Tahoma", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->grbOrder->Location = System::Drawing::Point(162, 6);
			this->grbOrder->Name = "grbOrder";
			this->grbOrder->Size = System::Drawing::Size(139, 89);
			this->grbOrder->TabIndex = 3;
			this->grbOrder->TabStop = false;
			this->grbOrder->Text = "Sequence";
			// 
			// radBrightness
			// 
			this->radBrightness->AutoSize = true;
			this->radBrightness->Font = gcnew System::Drawing::Font("Tahoma", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->radBrightness->Location = System::Drawing::Point(6, 58);
			this->radBrightness->Name = "radBrightness";
			this->radBrightness->Size = System::Drawing::Size(75, 17);
			this->radBrightness->TabIndex = 2;
			this->radBrightness->Text = "&Brightness";
			this->radBrightness->UseVisualStyleBackColor = true;
			// 
			// grpBaseColor
			// 
			this->grpBaseColor->Controls->Add(this->cddBaseColor);
			this->grpBaseColor->Controls->Add(this->label2);
			this->grpBaseColor->Controls->Add(this->llBaseColor);
			this->grpBaseColor->Controls->Add(this->lblBaseColor);
			this->grpBaseColor->Font = gcnew System::Drawing::Font("Tahoma", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->grpBaseColor->Location = System::Drawing::Point(6, 113);
			this->grpBaseColor->Name = "grpBaseColor";
			this->grpBaseColor->Size = System::Drawing::Size(295, 89);
			this->grpBaseColor->TabIndex = 4;
			this->grpBaseColor->TabStop = false;
			this->grpBaseColor->Text = "Base Color";
			// 
			// cddBaseColor
			// 
			this->cddBaseColor->DrawMode = System::Windows::Forms::DrawMode::OwnerDrawFixed;
			this->cddBaseColor->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cddBaseColor->FormattingEnabled = true;
			this->cddBaseColor->Items->AddRange(gcnew array<System::Object^>(1045) {System::Drawing::KnownColor::ActiveBorder, System::Drawing::KnownColor::ActiveCaption, System::Drawing::KnownColor::ActiveCaptionText, System::Drawing::KnownColor::AppWorkspace, System::Drawing::KnownColor::Control, System::Drawing::KnownColor::ControlDark, System::Drawing::KnownColor::ControlDarkDark, System::Drawing::KnownColor::ControlLight, System::Drawing::KnownColor::ControlLightLight, System::Drawing::KnownColor::ControlText, System::Drawing::KnownColor::Desktop, System::Drawing::KnownColor::GrayText, System::Drawing::KnownColor::Highlight, System::Drawing::KnownColor::HighlightText, System::Drawing::KnownColor::HotTrack, System::Drawing::KnownColor::InactiveBorder, System::Drawing::KnownColor::InactiveCaption, System::Drawing::KnownColor::InactiveCaptionText, System::Drawing::KnownColor::Info, System::Drawing::KnownColor::InfoText, System::Drawing::KnownColor::Menu, System::Drawing::KnownColor::MenuText, System::Drawing::KnownColor::ScrollBar, System::Drawing::KnownColor::Window, System::Drawing::KnownColor::WindowFrame, System::Drawing::KnownColor::WindowText, System::Drawing::KnownColor::Transparent, System::Drawing::KnownColor::AliceBlue, System::Drawing::KnownColor::AntiqueWhite, System::Drawing::KnownColor::Aqua, System::Drawing::KnownColor::Aquamarine, System::Drawing::KnownColor::Azure, System::Drawing::KnownColor::Beige, System::Drawing::KnownColor::Bisque, System::Drawing::KnownColor::Black, System::Drawing::KnownColor::BlanchedAlmond, System::Drawing::KnownColor::Blue, System::Drawing::KnownColor::BlueViolet, System::Drawing::KnownColor::Brown, System::Drawing::KnownColor::BurlyWood, System::Drawing::KnownColor::CadetBlue, System::Drawing::KnownColor::Chartreuse, System::Drawing::KnownColor::Chocolate, System::Drawing::KnownColor::Coral, System::Drawing::KnownColor::CornflowerBlue, System::Drawing::KnownColor::Cornsilk, System::Drawing::KnownColor::Crimson, System::Drawing::KnownColor::Cyan, System::Drawing::KnownColor::DarkBlue, System::Drawing::KnownColor::DarkCyan, System::Drawing::KnownColor::DarkGoldenrod, System::Drawing::KnownColor::DarkGray, System::Drawing::KnownColor::DarkGreen, System::Drawing::KnownColor::DarkKhaki, System::Drawing::KnownColor::DarkMagenta, System::Drawing::KnownColor::DarkOliveGreen, System::Drawing::KnownColor::DarkOrange, System::Drawing::KnownColor::DarkOrchid, System::Drawing::KnownColor::DarkRed, System::Drawing::KnownColor::DarkSalmon, System::Drawing::KnownColor::DarkSeaGreen, System::Drawing::KnownColor::DarkSlateBlue, System::Drawing::KnownColor::DarkSlateGray, System::Drawing::KnownColor::DarkTurquoise, System::Drawing::KnownColor::DarkViolet, System::Drawing::KnownColor::DeepPink, System::Drawing::KnownColor::DeepSkyBlue, System::Drawing::KnownColor::DimGray, System::Drawing::KnownColor::DodgerBlue, System::Drawing::KnownColor::Firebrick, System::Drawing::KnownColor::FloralWhite, System::Drawing::KnownColor::ForestGreen, System::Drawing::KnownColor::Fuchsia, System::Drawing::KnownColor::Gainsboro, System::Drawing::KnownColor::GhostWhite, System::Drawing::KnownColor::Gold, System::Drawing::KnownColor::Goldenrod, System::Drawing::KnownColor::Gray, System::Drawing::KnownColor::Green, System::Drawing::KnownColor::GreenYellow, System::Drawing::KnownColor::Honeydew, System::Drawing::KnownColor::HotPink, System::Drawing::KnownColor::IndianRed, System::Drawing::KnownColor::Indigo, System::Drawing::KnownColor::Ivory, System::Drawing::KnownColor::Khaki, System::Drawing::KnownColor::Lavender, System::Drawing::KnownColor::LavenderBlush, System::Drawing::KnownColor::LawnGreen, System::Drawing::KnownColor::LemonChiffon, System::Drawing::KnownColor::LightBlue, System::Drawing::KnownColor::LightCoral, System::Drawing::KnownColor::LightCyan, System::Drawing::KnownColor::LightGoldenrodYellow, System::Drawing::KnownColor::LightGray, System::Drawing::KnownColor::LightGreen, System::Drawing::KnownColor::LightPink, System::Drawing::KnownColor::LightSalmon, System::Drawing::KnownColor::LightSeaGreen, System::Drawing::KnownColor::LightSkyBlue, System::Drawing::KnownColor::LightSlateGray, System::Drawing::KnownColor::LightSteelBlue, System::Drawing::KnownColor::LightYellow, System::Drawing::KnownColor::Lime, System::Drawing::KnownColor::LimeGreen, System::Drawing::KnownColor::Linen, System::Drawing::KnownColor::Magenta, System::Drawing::KnownColor::Maroon, System::Drawing::KnownColor::MediumAquamarine, System::Drawing::KnownColor::MediumBlue, System::Drawing::KnownColor::MediumOrchid, System::Drawing::KnownColor::MediumPurple, System::Drawing::KnownColor::MediumSeaGreen, System::Drawing::KnownColor::MediumSlateBlue, System::Drawing::KnownColor::MediumSpringGreen, System::Drawing::KnownColor::MediumTurquoise, System::Drawing::KnownColor::MediumVioletRed, System::Drawing::KnownColor::MidnightBlue, System::Drawing::KnownColor::MintCream, System::Drawing::KnownColor::MistyRose, System::Drawing::KnownColor::Moccasin, System::Drawing::KnownColor::NavajoWhite, System::Drawing::KnownColor::Navy, System::Drawing::KnownColor::OldLace, System::Drawing::KnownColor::Olive, System::Drawing::KnownColor::OliveDrab, System::Drawing::KnownColor::Orange, System::Drawing::KnownColor::OrangeRed, System::Drawing::KnownColor::Orchid, System::Drawing::KnownColor::PaleGoldenrod, System::Drawing::KnownColor::PaleGreen, System::Drawing::KnownColor::PaleTurquoise, System::Drawing::KnownColor::PaleVioletRed, System::Drawing::KnownColor::PapayaWhip, System::Drawing::KnownColor::PeachPuff, System::Drawing::KnownColor::Peru, System::Drawing::KnownColor::Pink, System::Drawing::KnownColor::Plum, System::Drawing::KnownColor::PowderBlue, System::Drawing::KnownColor::Purple, System::Drawing::KnownColor::Red, System::Drawing::KnownColor::RosyBrown, System::Drawing::KnownColor::RoyalBlue, System::Drawing::KnownColor::SaddleBrown, System::Drawing::KnownColor::Salmon, System::Drawing::KnownColor::SandyBrown, System::Drawing::KnownColor::SeaGreen, System::Drawing::KnownColor::SeaShell, System::Drawing::KnownColor::Sienna, System::Drawing::KnownColor::Silver, System::Drawing::KnownColor::SkyBlue, System::Drawing::KnownColor::SlateBlue, System::Drawing::KnownColor::SlateGray, System::Drawing::KnownColor::Snow, System::Drawing::KnownColor::SpringGreen, System::Drawing::KnownColor::SteelBlue, System::Drawing::KnownColor::Tan, System::Drawing::KnownColor::Teal, System::Drawing::KnownColor::Thistle, System::Drawing::KnownColor::Tomato, System::Drawing::KnownColor::Turquoise, System::Drawing::KnownColor::Violet, System::Drawing::KnownColor::Wheat, System::Drawing::KnownColor::White, System::Drawing::KnownColor::WhiteSmoke, System::Drawing::KnownColor::Yellow, System::Drawing::KnownColor::YellowGreen, System::Drawing::KnownColor::ButtonFace, System::Drawing::KnownColor::ButtonHighlight, System::Drawing::KnownColor::ButtonShadow, System::Drawing::KnownColor::GradientActiveCaption, System::Drawing::KnownColor::GradientInactiveCaption, System::Drawing::KnownColor::MenuBar, System::Drawing::KnownColor::MenuHighlight, System::Drawing::KnownColor::ActiveBorder, System::Drawing::KnownColor::ActiveCaption, System::Drawing::KnownColor::ActiveCaptionText, System::Drawing::KnownColor::AppWorkspace, System::Drawing::KnownColor::Control, System::Drawing::KnownColor::ControlDark, System::Drawing::KnownColor::ControlDarkDark, System::Drawing::KnownColor::ControlLight, System::Drawing::KnownColor::ControlLightLight, System::Drawing::KnownColor::ControlText, System::Drawing::KnownColor::Desktop, System::Drawing::KnownColor::GrayText, System::Drawing::KnownColor::Highlight, System::Drawing::KnownColor::HighlightText, System::Drawing::KnownColor::HotTrack, System::Drawing::KnownColor::InactiveBorder, System::Drawing::KnownColor::InactiveCaption, System::Drawing::KnownColor::InactiveCaptionText, System::Drawing::KnownColor::Info, System::Drawing::KnownColor::InfoText, System::Drawing::KnownColor::Menu, System::Drawing::KnownColor::MenuText, System::Drawing::KnownColor::ScrollBar, System::Drawing::KnownColor::Window, System::Drawing::KnownColor::WindowFrame, System::Drawing::KnownColor::WindowText, System::Drawing::KnownColor::Transparent, System::Drawing::KnownColor::AliceBlue, System::Drawing::KnownColor::AntiqueWhite, System::Drawing::KnownColor::Aqua, System::Drawing::KnownColor::Aquamarine, System::Drawing::KnownColor::Azure, System::Drawing::KnownColor::Beige, System::Drawing::KnownColor::Bisque, System::Drawing::KnownColor::Black, System::Drawing::KnownColor::BlanchedAlmond, System::Drawing::KnownColor::Blue, System::Drawing::KnownColor::BlueViolet, System::Drawing::KnownColor::Brown, System::Drawing::KnownColor::BurlyWood, System::Drawing::KnownColor::CadetBlue, System::Drawing::KnownColor::Chartreuse, System::Drawing::KnownColor::Chocolate, System::Drawing::KnownColor::Coral, System::Drawing::KnownColor::CornflowerBlue, System::Drawing::KnownColor::Cornsilk, System::Drawing::KnownColor::Crimson, System::Drawing::KnownColor::Cyan, System::Drawing::KnownColor::DarkBlue, System::Drawing::KnownColor::DarkCyan, System::Drawing::KnownColor::DarkGoldenrod, System::Drawing::KnownColor::DarkGray, System::Drawing::KnownColor::DarkGreen, System::Drawing::KnownColor::DarkKhaki, System::Drawing::KnownColor::DarkMagenta, System::Drawing::KnownColor::DarkOliveGreen, System::Drawing::KnownColor::DarkOrange, System::Drawing::KnownColor::DarkOrchid, System::Drawing::KnownColor::DarkRed, System::Drawing::KnownColor::DarkSalmon, System::Drawing::KnownColor::DarkSeaGreen, System::Drawing::KnownColor::DarkSlateBlue, System::Drawing::KnownColor::DarkSlateGray, System::Drawing::KnownColor::DarkTurquoise, System::Drawing::KnownColor::DarkViolet, System::Drawing::KnownColor::DeepPink, System::Drawing::KnownColor::DeepSkyBlue, System::Drawing::KnownColor::DimGray, System::Drawing::KnownColor::DodgerBlue, System::Drawing::KnownColor::Firebrick, System::Drawing::KnownColor::FloralWhite, System::Drawing::KnownColor::ForestGreen, System::Drawing::KnownColor::Fuchsia, System::Drawing::KnownColor::Gainsboro, System::Drawing::KnownColor::GhostWhite, System::Drawing::KnownColor::Gold, System::Drawing::KnownColor::Goldenrod, System::Drawing::KnownColor::Gray, System::Drawing::KnownColor::Green, System::Drawing::KnownColor::GreenYellow, System::Drawing::KnownColor::Honeydew, System::Drawing::KnownColor::HotPink, System::Drawing::KnownColor::IndianRed, System::Drawing::KnownColor::Indigo, System::Drawing::KnownColor::Ivory, System::Drawing::KnownColor::Khaki, System::Drawing::KnownColor::Lavender, System::Drawing::KnownColor::LavenderBlush, System::Drawing::KnownColor::LawnGreen, System::Drawing::KnownColor::LemonChiffon, System::Drawing::KnownColor::LightBlue, System::Drawing::KnownColor::LightCoral, System::Drawing::KnownColor::LightCyan, System::Drawing::KnownColor::LightGoldenrodYellow, System::Drawing::KnownColor::LightGray, System::Drawing::KnownColor::LightGreen, System::Drawing::KnownColor::LightPink, System::Drawing::KnownColor::LightSalmon, System::Drawing::KnownColor::LightSeaGreen, System::Drawing::KnownColor::LightSkyBlue, System::Drawing::KnownColor::LightSlateGray, System::Drawing::KnownColor::LightSteelBlue, System::Drawing::KnownColor::LightYellow, System::Drawing::KnownColor::Lime, System::Drawing::KnownColor::LimeGreen, System::Drawing::KnownColor::Linen, System::Drawing::KnownColor::Magenta, System::Drawing::KnownColor::Maroon, System::Drawing::KnownColor::MediumAquamarine, System::Drawing::KnownColor::MediumBlue, System::Drawing::KnownColor::MediumOrchid, System::Drawing::KnownColor::MediumPurple, System::Drawing::KnownColor::MediumSeaGreen, System::Drawing::KnownColor::MediumSlateBlue, System::Drawing::KnownColor::MediumSpringGreen, System::Drawing::KnownColor::MediumTurquoise, System::Drawing::KnownColor::MediumVioletRed, System::Drawing::KnownColor::MidnightBlue, System::Drawing::KnownColor::MintCream, System::Drawing::KnownColor::MistyRose, System::Drawing::KnownColor::Moccasin, System::Drawing::KnownColor::NavajoWhite, System::Drawing::KnownColor::Navy, System::Drawing::KnownColor::OldLace, System::Drawing::KnownColor::Olive, System::Drawing::KnownColor::OliveDrab, System::Drawing::KnownColor::Orange, System::Drawing::KnownColor::OrangeRed, System::Drawing::KnownColor::Orchid, System::Drawing::KnownColor::PaleGoldenrod, System::Drawing::KnownColor::PaleGreen, System::Drawing::KnownColor::PaleTurquoise, System::Drawing::KnownColor::PaleVioletRed, System::Drawing::KnownColor::PapayaWhip, System::Drawing::KnownColor::PeachPuff, System::Drawing::KnownColor::Peru, System::Drawing::KnownColor::Pink, System::Drawing::KnownColor::Plum, System::Drawing::KnownColor::PowderBlue, System::Drawing::KnownColor::Purple, System::Drawing::KnownColor::Red, System::Drawing::KnownColor::RosyBrown, System::Drawing::KnownColor::RoyalBlue, System::Drawing::KnownColor::SaddleBrown, System::Drawing::KnownColor::Salmon, System::Drawing::KnownColor::SandyBrown, System::Drawing::KnownColor::SeaGreen, System::Drawing::KnownColor::SeaShell, System::Drawing::KnownColor::Sienna, System::Drawing::KnownColor::Silver, System::Drawing::KnownColor::SkyBlue, System::Drawing::KnownColor::SlateBlue, System::Drawing::KnownColor::SlateGray, System::Drawing::KnownColor::Snow, System::Drawing::KnownColor::SpringGreen, System::Drawing::KnownColor::SteelBlue, System::Drawing::KnownColor::Tan, System::Drawing::KnownColor::Teal, System::Drawing::KnownColor::Thistle, System::Drawing::KnownColor::Tomato, System::Drawing::KnownColor::Turquoise, System::Drawing::KnownColor::Violet, System::Drawing::KnownColor::Wheat, System::Drawing::KnownColor::White, System::Drawing::KnownColor::WhiteSmoke, System::Drawing::KnownColor::Yellow, System::Drawing::KnownColor::YellowGreen, System::Drawing::KnownColor::ButtonFace, System::Drawing::KnownColor::ButtonHighlight, System::Drawing::KnownColor::ButtonShadow, System::Drawing::KnownColor::GradientActiveCaption, System::Drawing::KnownColor::GradientInactiveCaption, System::Drawing::KnownColor::MenuBar, System::Drawing::KnownColor::MenuHighlight, System::Drawing::KnownColor::ActiveBorder, System::Drawing::KnownColor::ActiveCaption, System::Drawing::KnownColor::ActiveCaptionText, System::Drawing::KnownColor::AppWorkspace, System::Drawing::KnownColor::Control, System::Drawing::KnownColor::ControlDark, System::Drawing::KnownColor::ControlDarkDark, System::Drawing::KnownColor::ControlLight, System::Drawing::KnownColor::ControlLightLight, System::Drawing::KnownColor::ControlText, System::Drawing::KnownColor::Desktop, System::Drawing::KnownColor::GrayText, System::Drawing::KnownColor::Highlight, System::Drawing::KnownColor::HighlightText, System::Drawing::KnownColor::HotTrack, System::Drawing::KnownColor::InactiveBorder, System::Drawing::KnownColor::InactiveCaption, System::Drawing::KnownColor::InactiveCaptionText, System::Drawing::KnownColor::Info, System::Drawing::KnownColor::InfoText, System::Drawing::KnownColor::Menu, System::Drawing::KnownColor::MenuText, System::Drawing::KnownColor::ScrollBar, System::Drawing::KnownColor::Window, System::Drawing::KnownColor::WindowFrame, System::Drawing::KnownColor::WindowText, System::Drawing::KnownColor::Transparent, System::Drawing::KnownColor::AliceBlue, System::Drawing::KnownColor::AntiqueWhite, System::Drawing::KnownColor::Aqua, System::Drawing::KnownColor::Aquamarine, System::Drawing::KnownColor::Azure, System::Drawing::KnownColor::Beige, System::Drawing::KnownColor::Bisque, System::Drawing::KnownColor::Black, System::Drawing::KnownColor::BlanchedAlmond, System::Drawing::KnownColor::Blue, System::Drawing::KnownColor::BlueViolet, System::Drawing::KnownColor::Brown, System::Drawing::KnownColor::BurlyWood, System::Drawing::KnownColor::CadetBlue, System::Drawing::KnownColor::Chartreuse, System::Drawing::KnownColor::Chocolate, System::Drawing::KnownColor::Coral, System::Drawing::KnownColor::CornflowerBlue, System::Drawing::KnownColor::Cornsilk, System::Drawing::KnownColor::Crimson, System::Drawing::KnownColor::Cyan, System::Drawing::KnownColor::DarkBlue, System::Drawing::KnownColor::DarkCyan, System::Drawing::KnownColor::DarkGoldenrod, System::Drawing::KnownColor::DarkGray, System::Drawing::KnownColor::DarkGreen, System::Drawing::KnownColor::DarkKhaki, System::Drawing::KnownColor::DarkMagenta, System::Drawing::KnownColor::DarkOliveGreen, System::Drawing::KnownColor::DarkOrange, System::Drawing::KnownColor::DarkOrchid, System::Drawing::KnownColor::DarkRed, System::Drawing::KnownColor::DarkSalmon, System::Drawing::KnownColor::DarkSeaGreen, System::Drawing::KnownColor::DarkSlateBlue, System::Drawing::KnownColor::DarkSlateGray, System::Drawing::KnownColor::DarkTurquoise, System::Drawing::KnownColor::DarkViolet, System::Drawing::KnownColor::DeepPink, System::Drawing::KnownColor::DeepSkyBlue, System::Drawing::KnownColor::DimGray, System::Drawing::KnownColor::DodgerBlue, System::Drawing::KnownColor::Firebrick, System::Drawing::KnownColor::FloralWhite, System::Drawing::KnownColor::ForestGreen, System::Drawing::KnownColor::Fuchsia, System::Drawing::KnownColor::Gainsboro, System::Drawing::KnownColor::GhostWhite, System::Drawing::KnownColor::Gold, System::Drawing::KnownColor::Goldenrod, System::Drawing::KnownColor::Gray, System::Drawing::KnownColor::Green, System::Drawing::KnownColor::GreenYellow, System::Drawing::KnownColor::Honeydew, System::Drawing::KnownColor::HotPink, System::Drawing::KnownColor::IndianRed, System::Drawing::KnownColor::Indigo, System::Drawing::KnownColor::Ivory, System::Drawing::KnownColor::Khaki, System::Drawing::KnownColor::Lavender, System::Drawing::KnownColor::LavenderBlush, System::Drawing::KnownColor::LawnGreen, System::Drawing::KnownColor::LemonChiffon, System::Drawing::KnownColor::LightBlue, System::Drawing::KnownColor::LightCoral, System::Drawing::KnownColor::LightCyan, System::Drawing::KnownColor::LightGoldenrodYellow, System::Drawing::KnownColor::LightGray, System::Drawing::KnownColor::LightGreen, System::Drawing::KnownColor::LightPink, System::Drawing::KnownColor::LightSalmon, System::Drawing::KnownColor::LightSeaGreen, System::Drawing::KnownColor::LightSkyBlue, System::Drawing::KnownColor::LightSlateGray, System::Drawing::KnownColor::LightSteelBlue, System::Drawing::KnownColor::LightYellow, System::Drawing::KnownColor::Lime, System::Drawing::KnownColor::LimeGreen, System::Drawing::KnownColor::Linen, System::Drawing::KnownColor::Magenta, System::Drawing::KnownColor::Maroon, System::Drawing::KnownColor::MediumAquamarine, System::Drawing::KnownColor::MediumBlue, System::Drawing::KnownColor::MediumOrchid, System::Drawing::KnownColor::MediumPurple, System::Drawing::KnownColor::MediumSeaGreen, System::Drawing::KnownColor::MediumSlateBlue, System::Drawing::KnownColor::MediumSpringGreen, System::Drawing::KnownColor::MediumTurquoise, System::Drawing::KnownColor::MediumVioletRed, System::Drawing::KnownColor::MidnightBlue, System::Drawing::KnownColor::MintCream, System::Drawing::KnownColor::MistyRose, System::Drawing::KnownColor::Moccasin, System::Drawing::KnownColor::NavajoWhite, System::Drawing::KnownColor::Navy, System::Drawing::KnownColor::OldLace, System::Drawing::KnownColor::Olive, System::Drawing::KnownColor::OliveDrab, System::Drawing::KnownColor::Orange, System::Drawing::KnownColor::OrangeRed, System::Drawing::KnownColor::Orchid, System::Drawing::KnownColor::PaleGoldenrod, System::Drawing::KnownColor::PaleGreen, System::Drawing::KnownColor::PaleTurquoise, System::Drawing::KnownColor::PaleVioletRed, System::Drawing::KnownColor::PapayaWhip, System::Drawing::KnownColor::PeachPuff, System::Drawing::KnownColor::Peru, System::Drawing::KnownColor::Pink, System::Drawing::KnownColor::Plum, System::Drawing::KnownColor::PowderBlue, System::Drawing::KnownColor::Purple, System::Drawing::KnownColor::Red, System::Drawing::KnownColor::RosyBrown, System::Drawing::KnownColor::RoyalBlue, System::Drawing::KnownColor::SaddleBrown, System::Drawing::KnownColor::Salmon, System::Drawing::KnownColor::SandyBrown, System::Drawing::KnownColor::SeaGreen, System::Drawing::KnownColor::SeaShell, System::Drawing::KnownColor::Sienna, System::Drawing::KnownColor::Silver, System::Drawing::KnownColor::SkyBlue, System::Drawing::KnownColor::SlateBlue, System::Drawing::KnownColor::SlateGray, System::Drawing::KnownColor::Snow, System::Drawing::KnownColor::SpringGreen, System::Drawing::KnownColor::SteelBlue, System::Drawing::KnownColor::Tan, System::Drawing::KnownColor::Teal, System::Drawing::KnownColor::Thistle, System::Drawing::KnownColor::Tomato, System::Drawing::KnownColor::Turquoise, System::Drawing::KnownColor::Violet, System::Drawing::KnownColor::Wheat, System::Drawing::KnownColor::White, System::Drawing::KnownColor::WhiteSmoke, System::Drawing::KnownColor::Yellow, System::Drawing::KnownColor::YellowGreen, System::Drawing::KnownColor::ButtonFace, System::Drawing::KnownColor::ButtonHighlight, System::Drawing::KnownColor::ButtonShadow, System::Drawing::KnownColor::GradientActiveCaption, System::Drawing::KnownColor::GradientInactiveCaption, System::Drawing::KnownColor::MenuBar, System::Drawing::KnownColor::MenuHighlight, System::Drawing::KnownColor::ActiveBorder, System::Drawing::KnownColor::ActiveCaption, System::Drawing::KnownColor::ActiveCaptionText, System::Drawing::KnownColor::AppWorkspace, System::Drawing::KnownColor::Control, System::Drawing::KnownColor::ControlDark, System::Drawing::KnownColor::ControlDarkDark, System::Drawing::KnownColor::ControlLight, System::Drawing::KnownColor::ControlLightLight, System::Drawing::KnownColor::ControlText, System::Drawing::KnownColor::Desktop, System::Drawing::KnownColor::GrayText, System::Drawing::KnownColor::Highlight, System::Drawing::KnownColor::HighlightText, System::Drawing::KnownColor::HotTrack, System::Drawing::KnownColor::InactiveBorder, System::Drawing::KnownColor::InactiveCaption, System::Drawing::KnownColor::InactiveCaptionText, System::Drawing::KnownColor::Info, System::Drawing::KnownColor::InfoText, System::Drawing::KnownColor::Menu, System::Drawing::KnownColor::MenuText, System::Drawing::KnownColor::ScrollBar, System::Drawing::KnownColor::Window, System::Drawing::KnownColor::WindowFrame, System::Drawing::KnownColor::WindowText, System::Drawing::KnownColor::Transparent, System::Drawing::KnownColor::AliceBlue, System::Drawing::KnownColor::AntiqueWhite, System::Drawing::KnownColor::Aqua, System::Drawing::KnownColor::Aquamarine, System::Drawing::KnownColor::Azure, System::Drawing::KnownColor::Beige, System::Drawing::KnownColor::Bisque, System::Drawing::KnownColor::Black, System::Drawing::KnownColor::BlanchedAlmond, System::Drawing::KnownColor::Blue, System::Drawing::KnownColor::BlueViolet, System::Drawing::KnownColor::Brown, System::Drawing::KnownColor::BurlyWood, System::Drawing::KnownColor::CadetBlue, System::Drawing::KnownColor::Chartreuse, System::Drawing::KnownColor::Chocolate, System::Drawing::KnownColor::Coral, System::Drawing::KnownColor::CornflowerBlue, System::Drawing::KnownColor::Cornsilk, System::Drawing::KnownColor::Crimson, System::Drawing::KnownColor::Cyan, System::Drawing::KnownColor::DarkBlue, System::Drawing::KnownColor::DarkCyan, System::Drawing::KnownColor::DarkGoldenrod, System::Drawing::KnownColor::DarkGray, System::Drawing::KnownColor::DarkGreen, System::Drawing::KnownColor::DarkKhaki, System::Drawing::KnownColor::DarkMagenta, System::Drawing::KnownColor::DarkOliveGreen, System::Drawing::KnownColor::DarkOrange, System::Drawing::KnownColor::DarkOrchid, System::Drawing::KnownColor::DarkRed, System::Drawing::KnownColor::DarkSalmon, System::Drawing::KnownColor::DarkSeaGreen, System::Drawing::KnownColor::DarkSlateBlue, System::Drawing::KnownColor::DarkSlateGray, System::Drawing::KnownColor::DarkTurquoise, System::Drawing::KnownColor::DarkViolet, System::Drawing::KnownColor::DeepPink, System::Drawing::KnownColor::DeepSkyBlue, System::Drawing::KnownColor::DimGray, System::Drawing::KnownColor::DodgerBlue, System::Drawing::KnownColor::Firebrick, System::Drawing::KnownColor::FloralWhite, System::Drawing::KnownColor::ForestGreen, System::Drawing::KnownColor::Fuchsia, System::Drawing::KnownColor::Gainsboro, System::Drawing::KnownColor::GhostWhite, System::Drawing::KnownColor::Gold, System::Drawing::KnownColor::Goldenrod, System::Drawing::KnownColor::Gray, System::Drawing::KnownColor::Green, System::Drawing::KnownColor::GreenYellow, System::Drawing::KnownColor::Honeydew, System::Drawing::KnownColor::HotPink, System::Drawing::KnownColor::IndianRed, System::Drawing::KnownColor::Indigo, System::Drawing::KnownColor::Ivory, System::Drawing::KnownColor::Khaki, System::Drawing::KnownColor::Lavender, System::Drawing::KnownColor::LavenderBlush, System::Drawing::KnownColor::LawnGreen, System::Drawing::KnownColor::LemonChiffon, System::Drawing::KnownColor::LightBlue, System::Drawing::KnownColor::LightCoral, System::Drawing::KnownColor::LightCyan, System::Drawing::KnownColor::LightGoldenrodYellow, System::Drawing::KnownColor::LightGray, System::Drawing::KnownColor::LightGreen, System::Drawing::KnownColor::LightPink, System::Drawing::KnownColor::LightSalmon, System::Drawing::KnownColor::LightSeaGreen, System::Drawing::KnownColor::LightSkyBlue, System::Drawing::KnownColor::LightSlateGray, System::Drawing::KnownColor::LightSteelBlue, System::Drawing::KnownColor::LightYellow, System::Drawing::KnownColor::Lime, System::Drawing::KnownColor::LimeGreen, System::Drawing::KnownColor::Linen, System::Drawing::KnownColor::Magenta, System::Drawing::KnownColor::Maroon, System::Drawing::KnownColor::MediumAquamarine, System::Drawing::KnownColor::MediumBlue, System::Drawing::KnownColor::MediumOrchid, System::Drawing::KnownColor::MediumPurple, System::Drawing::KnownColor::MediumSeaGreen, System::Drawing::KnownColor::MediumSlateBlue, System::Drawing::KnownColor::MediumSpringGreen, System::Drawing::KnownColor::MediumTurquoise, System::Drawing::KnownColor::MediumVioletRed, System::Drawing::KnownColor::MidnightBlue, System::Drawing::KnownColor::MintCream, System::Drawing::KnownColor::MistyRose, System::Drawing::KnownColor::Moccasin, System::Drawing::KnownColor::NavajoWhite, System::Drawing::KnownColor::Navy, System::Drawing::KnownColor::OldLace, System::Drawing::KnownColor::Olive, System::Drawing::KnownColor::OliveDrab, System::Drawing::KnownColor::Orange, System::Drawing::KnownColor::OrangeRed, System::Drawing::KnownColor::Orchid, System::Drawing::KnownColor::PaleGoldenrod, System::Drawing::KnownColor::PaleGreen, System::Drawing::KnownColor::PaleTurquoise, System::Drawing::KnownColor::PaleVioletRed, System::Drawing::KnownColor::PapayaWhip, System::Drawing::KnownColor::PeachPuff, System::Drawing::KnownColor::Peru, System::Drawing::KnownColor::Pink, System::Drawing::KnownColor::Plum, System::Drawing::KnownColor::PowderBlue, System::Drawing::KnownColor::Purple, System::Drawing::KnownColor::Red, System::Drawing::KnownColor::RosyBrown, System::Drawing::KnownColor::RoyalBlue, System::Drawing::KnownColor::SaddleBrown, System::Drawing::KnownColor::Salmon, System::Drawing::KnownColor::SandyBrown, System::Drawing::KnownColor::SeaGreen, System::Drawing::KnownColor::SeaShell, System::Drawing::KnownColor::Sienna, System::Drawing::KnownColor::Silver, System::Drawing::KnownColor::SkyBlue, System::Drawing::KnownColor::SlateBlue, System::Drawing::KnownColor::SlateGray, System::Drawing::KnownColor::Snow, System::Drawing::KnownColor::SpringGreen, System::Drawing::KnownColor::SteelBlue, System::Drawing::KnownColor::Tan, System::Drawing::KnownColor::Teal, System::Drawing::KnownColor::Thistle, System::Drawing::KnownColor::Tomato, System::Drawing::KnownColor::Turquoise, System::Drawing::KnownColor::Violet, System::Drawing::KnownColor::Wheat, System::Drawing::KnownColor::White, System::Drawing::KnownColor::WhiteSmoke, System::Drawing::KnownColor::Yellow, System::Drawing::KnownColor::YellowGreen, System::Drawing::KnownColor::ButtonFace, System::Drawing::KnownColor::ButtonHighlight, System::Drawing::KnownColor::ButtonShadow, System::Drawing::KnownColor::GradientActiveCaption, System::Drawing::KnownColor::GradientInactiveCaption, System::Drawing::KnownColor::MenuBar, System::Drawing::KnownColor::MenuHighlight, System::Drawing::KnownColor::ActiveBorder, System::Drawing::KnownColor::ActiveCaption, System::Drawing::KnownColor::ActiveCaptionText, System::Drawing::KnownColor::AppWorkspace, System::Drawing::KnownColor::Control, System::Drawing::KnownColor::ControlDark, System::Drawing::KnownColor::ControlDarkDark, System::Drawing::KnownColor::ControlLight, System::Drawing::KnownColor::ControlLightLight, System::Drawing::KnownColor::ControlText, System::Drawing::KnownColor::Desktop, System::Drawing::KnownColor::GrayText, System::Drawing::KnownColor::Highlight, System::Drawing::KnownColor::HighlightText, System::Drawing::KnownColor::HotTrack, System::Drawing::KnownColor::InactiveBorder, System::Drawing::KnownColor::InactiveCaption, System::Drawing::KnownColor::InactiveCaptionText, System::Drawing::KnownColor::Info, System::Drawing::KnownColor::InfoText, System::Drawing::KnownColor::Menu, System::Drawing::KnownColor::MenuText, System::Drawing::KnownColor::ScrollBar, System::Drawing::KnownColor::Window, System::Drawing::KnownColor::WindowFrame, System::Drawing::KnownColor::WindowText, System::Drawing::KnownColor::Transparent, System::Drawing::KnownColor::AliceBlue, System::Drawing::KnownColor::AntiqueWhite, System::Drawing::KnownColor::Aqua, System::Drawing::KnownColor::Aquamarine, System::Drawing::KnownColor::Azure, System::Drawing::KnownColor::Beige, System::Drawing::KnownColor::Bisque, System::Drawing::KnownColor::Black, System::Drawing::KnownColor::BlanchedAlmond, System::Drawing::KnownColor::Blue, System::Drawing::KnownColor::BlueViolet, System::Drawing::KnownColor::Brown, System::Drawing::KnownColor::BurlyWood, System::Drawing::KnownColor::CadetBlue, System::Drawing::KnownColor::Chartreuse, System::Drawing::KnownColor::Chocolate, System::Drawing::KnownColor::Coral, System::Drawing::KnownColor::CornflowerBlue, System::Drawing::KnownColor::Cornsilk, System::Drawing::KnownColor::Crimson, System::Drawing::KnownColor::Cyan, System::Drawing::KnownColor::DarkBlue, System::Drawing::KnownColor::DarkCyan, System::Drawing::KnownColor::DarkGoldenrod, System::Drawing::KnownColor::DarkGray, System::Drawing::KnownColor::DarkGreen, System::Drawing::KnownColor::DarkKhaki, System::Drawing::KnownColor::DarkMagenta, System::Drawing::KnownColor::DarkOliveGreen, System::Drawing::KnownColor::DarkOrange, System::Drawing::KnownColor::DarkOrchid, System::Drawing::KnownColor::DarkRed, System::Drawing::KnownColor::DarkSalmon, System::Drawing::KnownColor::DarkSeaGreen, System::Drawing::KnownColor::DarkSlateBlue, System::Drawing::KnownColor::DarkSlateGray, System::Drawing::KnownColor::DarkTurquoise, System::Drawing::KnownColor::DarkViolet, System::Drawing::KnownColor::DeepPink, System::Drawing::KnownColor::DeepSkyBlue, System::Drawing::KnownColor::DimGray, System::Drawing::KnownColor::DodgerBlue, System::Drawing::KnownColor::Firebrick, System::Drawing::KnownColor::FloralWhite, System::Drawing::KnownColor::ForestGreen, System::Drawing::KnownColor::Fuchsia, System::Drawing::KnownColor::Gainsboro, System::Drawing::KnownColor::GhostWhite, System::Drawing::KnownColor::Gold, System::Drawing::KnownColor::Goldenrod, System::Drawing::KnownColor::Gray, System::Drawing::KnownColor::Green, System::Drawing::KnownColor::GreenYellow, System::Drawing::KnownColor::Honeydew, System::Drawing::KnownColor::HotPink, System::Drawing::KnownColor::IndianRed, System::Drawing::KnownColor::Indigo, System::Drawing::KnownColor::Ivory, System::Drawing::KnownColor::Khaki, System::Drawing::KnownColor::Lavender, System::Drawing::KnownColor::LavenderBlush, System::Drawing::KnownColor::LawnGreen, System::Drawing::KnownColor::LemonChiffon, System::Drawing::KnownColor::LightBlue, System::Drawing::KnownColor::LightCoral, System::Drawing::KnownColor::LightCyan, System::Drawing::KnownColor::LightGoldenrodYellow, System::Drawing::KnownColor::LightGray, System::Drawing::KnownColor::LightGreen, System::Drawing::KnownColor::LightPink, System::Drawing::KnownColor::LightSalmon, System::Drawing::KnownColor::LightSeaGreen, System::Drawing::KnownColor::LightSkyBlue, System::Drawing::KnownColor::LightSlateGray, System::Drawing::KnownColor::LightSteelBlue, System::Drawing::KnownColor::LightYellow, System::Drawing::KnownColor::Lime, System::Drawing::KnownColor::LimeGreen, System::Drawing::KnownColor::Linen, System::Drawing::KnownColor::Magenta, System::Drawing::KnownColor::Maroon, System::Drawing::KnownColor::MediumAquamarine, System::Drawing::KnownColor::MediumBlue, System::Drawing::KnownColor::MediumOrchid, System::Drawing::KnownColor::MediumPurple, System::Drawing::KnownColor::MediumSeaGreen, System::Drawing::KnownColor::MediumSlateBlue, System::Drawing::KnownColor::MediumSpringGreen, System::Drawing::KnownColor::MediumTurquoise, System::Drawing::KnownColor::MediumVioletRed, System::Drawing::KnownColor::MidnightBlue, System::Drawing::KnownColor::MintCream, System::Drawing::KnownColor::MistyRose, System::Drawing::KnownColor::Moccasin, System::Drawing::KnownColor::NavajoWhite, System::Drawing::KnownColor::Navy, System::Drawing::KnownColor::OldLace, System::Drawing::KnownColor::Olive, System::Drawing::KnownColor::OliveDrab, System::Drawing::KnownColor::Orange, System::Drawing::KnownColor::OrangeRed, System::Drawing::KnownColor::Orchid, System::Drawing::KnownColor::PaleGoldenrod, System::Drawing::KnownColor::PaleGreen, System::Drawing::KnownColor::PaleTurquoise, System::Drawing::KnownColor::PaleVioletRed, System::Drawing::KnownColor::PapayaWhip, System::Drawing::KnownColor::PeachPuff, System::Drawing::KnownColor::Peru, System::Drawing::KnownColor::Pink, System::Drawing::KnownColor::Plum, System::Drawing::KnownColor::PowderBlue, System::Drawing::KnownColor::Purple, System::Drawing::KnownColor::Red, System::Drawing::KnownColor::RosyBrown, System::Drawing::KnownColor::RoyalBlue, System::Drawing::KnownColor::SaddleBrown, System::Drawing::KnownColor::Salmon, System::Drawing::KnownColor::SandyBrown, System::Drawing::KnownColor::SeaGreen, System::Drawing::KnownColor::SeaShell, System::Drawing::KnownColor::Sienna, System::Drawing::KnownColor::Silver, System::Drawing::KnownColor::SkyBlue, System::Drawing::KnownColor::SlateBlue, System::Drawing::KnownColor::SlateGray, System::Drawing::KnownColor::Snow, System::Drawing::KnownColor::SpringGreen, System::Drawing::KnownColor::SteelBlue, System::Drawing::KnownColor::Tan, System::Drawing::KnownColor::Teal, System::Drawing::KnownColor::Thistle, System::Drawing::KnownColor::Tomato, System::Drawing::KnownColor::Turquoise, System::Drawing::KnownColor::Violet, System::Drawing::KnownColor::Wheat, System::Drawing::KnownColor::White, System::Drawing::KnownColor::WhiteSmoke, System::Drawing::KnownColor::Yellow, System::Drawing::KnownColor::YellowGreen, System::Drawing::KnownColor::ButtonFace, System::Drawing::KnownColor::ButtonHighlight, System::Drawing::KnownColor::ButtonShadow, System::Drawing::KnownColor::GradientActiveCaption, System::Drawing::KnownColor::GradientInactiveCaption, System::Drawing::KnownColor::MenuBar, System::Drawing::KnownColor::MenuHighlight, System::Drawing::KnownColor::ActiveBorder, System::Drawing::KnownColor::ActiveCaption, System::Drawing::KnownColor::ActiveCaptionText, System::Drawing::KnownColor::AppWorkspace, System::Drawing::KnownColor::Control, System::Drawing::KnownColor::ControlDark, System::Drawing::KnownColor::ControlDarkDark, System::Drawing::KnownColor::ControlLight, System::Drawing::KnownColor::ControlLightLight, System::Drawing::KnownColor::ControlText, System::Drawing::KnownColor::Desktop, System::Drawing::KnownColor::GrayText, System::Drawing::KnownColor::Highlight, System::Drawing::KnownColor::HighlightText, System::Drawing::KnownColor::HotTrack, System::Drawing::KnownColor::InactiveBorder, System::Drawing::KnownColor::InactiveCaption, System::Drawing::KnownColor::InactiveCaptionText, System::Drawing::KnownColor::Info, System::Drawing::KnownColor::InfoText, System::Drawing::KnownColor::Menu, System::Drawing::KnownColor::MenuText, System::Drawing::KnownColor::ScrollBar, System::Drawing::KnownColor::Window, System::Drawing::KnownColor::WindowFrame, System::Drawing::KnownColor::WindowText, System::Drawing::KnownColor::Transparent, System::Drawing::KnownColor::AliceBlue, System::Drawing::KnownColor::AntiqueWhite, System::Drawing::KnownColor::Aqua, System::Drawing::KnownColor::Aquamarine, System::Drawing::KnownColor::Azure, System::Drawing::KnownColor::Beige, System::Drawing::KnownColor::Bisque, System::Drawing::KnownColor::Black, System::Drawing::KnownColor::BlanchedAlmond, System::Drawing::KnownColor::Blue, System::Drawing::KnownColor::BlueViolet, System::Drawing::KnownColor::Brown, System::Drawing::KnownColor::BurlyWood, System::Drawing::KnownColor::CadetBlue, System::Drawing::KnownColor::Chartreuse, System::Drawing::KnownColor::Chocolate, System::Drawing::KnownColor::Coral, System::Drawing::KnownColor::CornflowerBlue, System::Drawing::KnownColor::Cornsilk, System::Drawing::KnownColor::Crimson, System::Drawing::KnownColor::Cyan, System::Drawing::KnownColor::DarkBlue, System::Drawing::KnownColor::DarkCyan, System::Drawing::KnownColor::DarkGoldenrod, System::Drawing::KnownColor::DarkGray, System::Drawing::KnownColor::DarkGreen, System::Drawing::KnownColor::DarkKhaki, System::Drawing::KnownColor::DarkMagenta, System::Drawing::KnownColor::DarkOliveGreen, System::Drawing::KnownColor::DarkOrange, System::Drawing::KnownColor::DarkOrchid, System::Drawing::KnownColor::DarkRed, System::Drawing::KnownColor::DarkSalmon, System::Drawing::KnownColor::DarkSeaGreen, System::Drawing::KnownColor::DarkSlateBlue, System::Drawing::KnownColor::DarkSlateGray, System::Drawing::KnownColor::DarkTurquoise, System::Drawing::KnownColor::DarkViolet, System::Drawing::KnownColor::DeepPink, System::Drawing::KnownColor::DeepSkyBlue, System::Drawing::KnownColor::DimGray, System::Drawing::KnownColor::DodgerBlue, System::Drawing::KnownColor::Firebrick, System::Drawing::KnownColor::FloralWhite, System::Drawing::KnownColor::ForestGreen, System::Drawing::KnownColor::Fuchsia, System::Drawing::KnownColor::Gainsboro, System::Drawing::KnownColor::GhostWhite, System::Drawing::KnownColor::Gold, System::Drawing::KnownColor::Goldenrod, System::Drawing::KnownColor::Gray, System::Drawing::KnownColor::Green, System::Drawing::KnownColor::GreenYellow, System::Drawing::KnownColor::Honeydew, System::Drawing::KnownColor::HotPink, System::Drawing::KnownColor::IndianRed, System::Drawing::KnownColor::Indigo, System::Drawing::KnownColor::Ivory, System::Drawing::KnownColor::Khaki, System::Drawing::KnownColor::Lavender, System::Drawing::KnownColor::LavenderBlush, System::Drawing::KnownColor::LawnGreen, System::Drawing::KnownColor::LemonChiffon, System::Drawing::KnownColor::LightBlue, System::Drawing::KnownColor::LightCoral, System::Drawing::KnownColor::LightCyan, System::Drawing::KnownColor::LightGoldenrodYellow, System::Drawing::KnownColor::LightGray, System::Drawing::KnownColor::LightGreen, System::Drawing::KnownColor::LightPink, System::Drawing::KnownColor::LightSalmon, System::Drawing::KnownColor::LightSeaGreen, System::Drawing::KnownColor::LightSkyBlue, System::Drawing::KnownColor::LightSlateGray, System::Drawing::KnownColor::LightSteelBlue, System::Drawing::KnownColor::LightYellow, System::Drawing::KnownColor::Lime, System::Drawing::KnownColor::LimeGreen, System::Drawing::KnownColor::Linen, System::Drawing::KnownColor::Magenta, System::Drawing::KnownColor::Maroon, System::Drawing::KnownColor::MediumAquamarine, System::Drawing::KnownColor::MediumBlue, System::Drawing::KnownColor::MediumOrchid, System::Drawing::KnownColor::MediumPurple, System::Drawing::KnownColor::MediumSeaGreen, System::Drawing::KnownColor::MediumSlateBlue, System::Drawing::KnownColor::MediumSpringGreen, System::Drawing::KnownColor::MediumTurquoise, System::Drawing::KnownColor::MediumVioletRed, System::Drawing::KnownColor::MidnightBlue, System::Drawing::KnownColor::MintCream, System::Drawing::KnownColor::MistyRose, System::Drawing::KnownColor::Moccasin, System::Drawing::KnownColor::NavajoWhite, System::Drawing::KnownColor::Navy, System::Drawing::KnownColor::OldLace, System::Drawing::KnownColor::Olive, System::Drawing::KnownColor::OliveDrab, System::Drawing::KnownColor::Orange, System::Drawing::KnownColor::OrangeRed, System::Drawing::KnownColor::Orchid, System::Drawing::KnownColor::PaleGoldenrod, System::Drawing::KnownColor::PaleGreen, System::Drawing::KnownColor::PaleTurquoise, System::Drawing::KnownColor::PaleVioletRed, System::Drawing::KnownColor::PapayaWhip, System::Drawing::KnownColor::PeachPuff, System::Drawing::KnownColor::Peru, System::Drawing::KnownColor::Pink, System::Drawing::KnownColor::Plum, System::Drawing::KnownColor::PowderBlue, System::Drawing::KnownColor::Purple, System::Drawing::KnownColor::Red, System::Drawing::KnownColor::RosyBrown, System::Drawing::KnownColor::RoyalBlue, System::Drawing::KnownColor::SaddleBrown, System::Drawing::KnownColor::Salmon, System::Drawing::KnownColor::SandyBrown, System::Drawing::KnownColor::SeaGreen, System::Drawing::KnownColor::SeaShell, System::Drawing::KnownColor::Sienna, System::Drawing::KnownColor::Silver, System::Drawing::KnownColor::SkyBlue, System::Drawing::KnownColor::SlateBlue, System::Drawing::KnownColor::SlateGray, System::Drawing::KnownColor::Snow, System::Drawing::KnownColor::SpringGreen, System::Drawing::KnownColor::SteelBlue, System::Drawing::KnownColor::Tan, System::Drawing::KnownColor::Teal, System::Drawing::KnownColor::Thistle, System::Drawing::KnownColor::Tomato, System::Drawing::KnownColor::Turquoise, System::Drawing::KnownColor::Violet, System::Drawing::KnownColor::Wheat, System::Drawing::KnownColor::White, System::Drawing::KnownColor::WhiteSmoke, System::Drawing::KnownColor::Yellow, System::Drawing::KnownColor::YellowGreen, System::Drawing::KnownColor::ButtonFace, System::Drawing::KnownColor::ButtonHighlight, System::Drawing::KnownColor::ButtonShadow, System::Drawing::KnownColor::GradientActiveCaption, System::Drawing::KnownColor::GradientInactiveCaption, System::Drawing::KnownColor::MenuBar, System::Drawing::KnownColor::MenuHighlight, System::Drawing::Color::Empty});
			this->cddBaseColor->Location = System::Drawing::Point(108, 50);
			this->cddBaseColor->Name = "cddBaseColor";
			this->cddBaseColor->Size = System::Drawing::Size(174, 22);
			this->cddBaseColor->TabIndex = 3;
			this->cddBaseColor->Value = System::Drawing::Color::Empty;
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->label2->Location = System::Drawing::Point(105, 34);
			this->label2->Name = "label2";
			this->label2->Size = System::Drawing::Size(93, 13);
			this->label2->TabIndex = 2;
			this->label2->Text = "or select by name:";
			// 
			// llBaseColor
			// 
			this->llBaseColor->AutoSize = true;
			this->llBaseColor->Location = System::Drawing::Point(105, 18);
			this->llBaseColor->Name = "llBaseColor";
			this->llBaseColor->Size = System::Drawing::Size(124, 13);
			this->llBaseColor->TabIndex = 0;
			this->llBaseColor->TabStop = true;
			this->llBaseColor->Text = "Select from color palette";
			this->llBaseColor->VisitedLinkColor = System::Drawing::Color::Blue;
			this->llBaseColor->Click += gcnew System::EventHandler(this, &RampColorDialog::llBaseColor_Click);
			// 
			// lblBaseColor
			// 
			this->lblBaseColor->BackColor = System::Drawing::Color::White;
			this->lblBaseColor->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;
			this->lblBaseColor->Location = System::Drawing::Point(26, 28);
			this->lblBaseColor->Name = "lblBaseColor";
			this->lblBaseColor->Size = System::Drawing::Size(42, 39);
			this->lblBaseColor->TabIndex = 1;
			// 
			// dialogButtons1
			// 
			this->dialogButtons1->Anchor = System::Windows::Forms::AnchorStyles::Right;
			this->dialogButtons1->AutoSize = true;
			this->tableLayoutPanel1->SetColumnSpan(this->dialogButtons1, 2);
			this->dialogButtons1->Location = System::Drawing::Point(179, 322);
			this->dialogButtons1->Name = "dialogButtons1";
			this->dialogButtons1->Size = System::Drawing::Size(259, 29);
			this->dialogButtons1->TabIndex = 4;
			// 
			// tableLayoutPanel1
			// 
			this->tableLayoutPanel1->ColumnCount = 2;
			this->tableLayoutPanel1->ColumnStyles->Add(gcnew System::Windows::Forms::ColumnStyle(System::Windows::Forms::SizeType::Percent, 100.0F));
			this->tableLayoutPanel1->ColumnStyles->Add(gcnew System::Windows::Forms::ColumnStyle());
			this->tableLayoutPanel1->Controls->Add(this->grpPreview, 1, 0);
			this->tableLayoutPanel1->Controls->Add(this->tabRampStyle, 0, 2);
			this->tableLayoutPanel1->Controls->Add(this->dialogButtons1, 0, 3);
			this->tableLayoutPanel1->Controls->Add(this->chkContinuous, 0, 1);
			this->tableLayoutPanel1->Controls->Add(this->panel1, 0, 0);
			this->tableLayoutPanel1->Dock = System::Windows::Forms::DockStyle::Fill;
			this->tableLayoutPanel1->Location = System::Drawing::Point(0, 0);
			this->tableLayoutPanel1->Name = "tableLayoutPanel1";
			this->tableLayoutPanel1->RowCount = 4;
			this->tableLayoutPanel1->RowStyles->Add(gcnew System::Windows::Forms::RowStyle());
			this->tableLayoutPanel1->RowStyles->Add(gcnew System::Windows::Forms::RowStyle());
			this->tableLayoutPanel1->RowStyles->Add(gcnew System::Windows::Forms::RowStyle(System::Windows::Forms::SizeType::Percent, 100.0F));
			this->tableLayoutPanel1->RowStyles->Add(gcnew System::Windows::Forms::RowStyle());
			this->tableLayoutPanel1->Size = System::Drawing::Size(441, 354);
			this->tableLayoutPanel1->TabIndex = 0;
			// 
			// panel1
			// 
			this->panel1->AutoSize = true;
			this->panel1->Controls->Add(this->txtNumBreaks);
			this->panel1->Controls->Add(this->lblNumBreaks);
			this->panel1->Location = System::Drawing::Point(3, 3);
			this->panel1->Name = "panel1";
			this->panel1->Size = System::Drawing::Size(208, 26);
			this->panel1->TabIndex = 0;
			// 
			// RampColorDialog
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(441, 354);
			this->Controls->Add(this->tableLayoutPanel1);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->HelpButton = true;
			this->Icon = (safe_cast<System::Drawing::Icon^>(resources->GetObject("$this.Icon")));
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = "RampColorDialog";
			this->ShowInTaskbar = false;
			this->Text = "Choose Colors";
			this->grpLowColor->ResumeLayout(false);
			this->grpLowColor->PerformLayout();
			this->grpHighColor->ResumeLayout(false);
			this->grpHighColor->PerformLayout();
			this->grpPreview->ResumeLayout(false);
			this->tabRampStyle->ResumeLayout(false);
			this->tabTwoColorPage->ResumeLayout(false);
			this->tabHSB->ResumeLayout(false);
			this->tabHSB->PerformLayout();
			this->grbOrder->ResumeLayout(false);
			this->grbOrder->PerformLayout();
			this->grpBaseColor->ResumeLayout(false);
			this->grpBaseColor->PerformLayout();
			this->tableLayoutPanel1->ResumeLayout(false);
			this->tableLayoutPanel1->PerformLayout();
			this->panel1->ResumeLayout(false);
			this->panel1->PerformLayout();
			this->ResumeLayout(false);

		}

		Color RampColorDialog::HighColor::get()
		{
			return lblHighColor->BackColor;
		}

		void RampColorDialog::HighColor::set(Color value)
		{
			lblHighColor->BackColor = value;
			if (Visible)
			{
				UpdatePreview();
			}
		}

		Color RampColorDialog::LowColor::get()
		{
			return lblLowColor->BackColor;
		}

		void RampColorDialog::LowColor::set(Color value)
		{
			lblLowColor->BackColor = value;
			if (Visible)
			{
				UpdatePreview();
			}
		}

		IColorRampBuilder ^RampColorDialog::ColorRampBuilder::get()
		{
			return _colorRampBuilder;
		}

		void RampColorDialog::ColorRampBuilder::set(IColorRampBuilder ^value)
		{
			_colorRampBuilder = value;
		}

		bool RampColorDialog::IsHueSatBright::get()
		{
			if (tabRampStyle->SelectedIndex == 0)
			{
				return false;
			}
			return true;
		}

		void RampColorDialog::btnCancel_Click(Object ^sender, EventArgs ^e)
		{
			DialogResult = System::Windows::Forms::DialogResult::Cancel;
			Close();
		}

		void RampColorDialog::btnOk_Click(Object ^sender, EventArgs ^e)
		{
			DialogResult = System::Windows::Forms::DialogResult::OK;
			Close();
		}

		void RampColorDialog::cddHighColor_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
		   lblHighColor->BackColor = Color::FromKnownColor(safe_cast<KnownColor>(cddHighColor->SelectedItem));
		   UpdatePreview();
		}

		void RampColorDialog::cddLowColor_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
		   lblLowColor->BackColor = Color::FromKnownColor(safe_cast<KnownColor>(cddLowColor->SelectedItem));
		   UpdatePreview();
		}

		void RampColorDialog::CddBaseColorSelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
			lblBaseColor->BackColor = Color::FromKnownColor(safe_cast<KnownColor>(cddBaseColor->SelectedItem));
			UpdatePreview();
		}

		void RampColorDialog::lblBaseColor_Click(Object ^sender, EventArgs ^e)
		{
			ColorDialog ^dlg = gcnew ColorDialog();
			dlg->Color = lblBaseColor->BackColor;
			dlg->AllowFullOpen = true;
			if (dlg->ShowDialog() == System::Windows::Forms::DialogResult::OK)
			{
				lblBaseColor->BackColor = dlg->Color;
				UpdatePreview();
			}
		}

		void RampColorDialog::lblHighColor_Click(Object ^sender, EventArgs ^e)
		{
			ColorDialog ^dlg = gcnew ColorDialog();
			dlg->Color = lblHighColor->BackColor;
			dlg->AllowFullOpen = true;
			if (dlg->ShowDialog() == System::Windows::Forms::DialogResult::OK)
			{
				lblHighColor->BackColor = dlg->Color;
				UpdatePreview();
			}
		}

		void RampColorDialog::lblPreview_Paint(Object ^sender, PaintEventArgs ^e)
		{
			UpdatePreview();
		}

		void RampColorDialog::lblLowColor_Click(Object ^sender, EventArgs ^e)
		{
			ColorDialog ^dlg = gcnew ColorDialog();
			dlg->Color = lblLowColor->BackColor;
			dlg->AllowFullOpen = true;
			if (dlg->ShowDialog() == System::Windows::Forms::DialogResult::OK)
			{
				lblLowColor->BackColor = dlg->Color;
				UpdatePreview();
			}
		}

		void RampColorDialog::llBaseColor_Click(Object ^sender, EventArgs ^e)
		{
			lblLowColor_Click(sender, gcnew EventArgs());
		}

		void RampColorDialog::llLowColor_LinkClicked(Object ^sender, LinkLabelLinkClickedEventArgs ^e)
		{
			lblLowColor_Click(sender, gcnew EventArgs());
		}

		void RampColorDialog::llHighColor_LinkClicked(Object ^sender, LinkLabelLinkClickedEventArgs ^e)
		{
			lblHighColor_Click(sender, gcnew EventArgs());
		}

		void RampColorDialog::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void RampColorDialog::UpdatePreview()
		{
			Graphics ^g = lblPreview->CreateGraphics();
			if (_colorRampBuilder == nullptr)
			{
				g->FillRectangle(Brushes::White, lblPreview->ClientRectangle);
				return;
			}
			if (_colorRampBuilder->ColorBreaks->Count == 0)
			{
				g->FillRectangle(Brushes::White, lblPreview->ClientRectangle);
				return;
			}
			Brush ^cbBrush;
			int i = 0;
			for each (IColorCategory ^cb in _colorRampBuilder->ColorBreaks)
			{
				double verticalStep = (safe_cast<double>(lblPreview->ClientRectangle.Height)) / _colorRampBuilder->ColorBreaks->Count;
				Rectangle brkRect = Rectangle(lblPreview->ClientRectangle.X, lblPreview->ClientRectangle.Top + Convert::ToInt32(verticalStep * i), lblPreview->ClientRectangle.Width, Convert::ToInt32(verticalStep));
				if (cb->IsBiValue)
				{
					cbBrush = gcnew System::Drawing::Drawing2D::LinearGradientBrush(brkRect, cb->LowColor, cb->HighColor, System::Drawing::Drawing2D::LinearGradientMode::Vertical);
				}
				else
				{
					cbBrush = gcnew SolidBrush(cb->LowColor);
				}
				g->FillRectangle(cbBrush, brkRect);
				i++;
				// only dispose the brush here because we are creating a new instance of one.  
				if (cbBrush != nullptr)
				{
					delete cbBrush;
				}
			}

			// don't dispose cbBrush here because it is an existing system brush.

			delete g;


		}

		void RampColorDialog::btnApply_Click(Object ^sender, EventArgs ^e)
		{
			int numBreaks;
			// Validate NumBreaks
			if (Global::IsInteger(txtNumBreaks->Text))
			{
				numBreaks = Global::GetInteger(txtNumBreaks->Text);
			}
			else
			{
				// For logging purposes only.  At this level, go ahead and handle the exception.
				NonNumericLogException ^ex = gcnew NonNumericLogException("NumBreaks");
				LogManager::DefaultLogManager::LogMessageBox(this, "The value given as count could not be read as an integer.  Please try using values like '5'.", "Invalid Number", MessageBoxButtons::OK, MessageBoxIcon::Exclamation);
				return;
			}


			if (IsHueSatBright)
			{
				if (radBrightness->Checked)
				{
					_colorRampBuilder->CreateShadingRamp(numBreaks, lblBaseColor->BackColor, chkContinuous->Checked, radAscending->Checked);
				}
				else if (radHue->Checked)
				{
					_colorRampBuilder->CreateHueRamp(numBreaks, lblBaseColor->BackColor, chkContinuous->Checked, radAscending->Checked);
				}
				else
				{
					_colorRampBuilder->CreateSaturationRamp(numBreaks, lblBaseColor->BackColor, chkContinuous->Checked, radAscending->Checked);
				}
			}
			else
			{
				_colorRampBuilder->CreateRamp(numBreaks, LowColor, HighColor, chkContinuous->Checked);
			}
		}
	}
}
