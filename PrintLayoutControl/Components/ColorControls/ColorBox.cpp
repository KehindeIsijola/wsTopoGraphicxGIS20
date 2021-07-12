#include "ColorBox.h"
#include "ColorDropDown.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace System::Windows::Forms;
using namespace System::ComponentModel;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		ColorBox::ColorBox()
		{
			InitializeComponent();
			cddColor->SelectedIndexChanged += gcnew EventHandler(this, &ColorBox::cddColor_SelectedIndexChanged);
		}

		void ColorBox::cddColor_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
			SelectedItemChanged(this, gcnew EventArgs());
		}

		void ColorBox::InitializeComponent()
		{
			this->lblColor = gcnew System::Windows::Forms::Label();
			this->cddColor = gcnew TopoGraphicxGIS::Components::ColorDropDown();
			this->cmdShowDialog = gcnew System::Windows::Forms::Button();
			this->SuspendLayout();
			// 
			// lblColor
			// 
			this->lblColor->AutoSize = true;
			this->lblColor->Location = gcnew System::Drawing::Point(0, 4);
			this->lblColor->Name = "lblColor";
			this->lblColor->Size = gcnew System::Drawing::Size(34, 13);
			this->lblColor->TabIndex = 0;
			this->lblColor->Text = "Color:";
			// 
			// cddColor
			// 
			this->cddColor->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles^>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->cddColor->DrawMode = System::Windows::Forms::DrawMode::OwnerDrawFixed;
			this->cddColor->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cddColor->FormattingEnabled = true;
			this->cddColor->Items->AddRange(gcnew array<System::Object^>(174) {System::Drawing::KnownColor::ActiveBorder, System::Drawing::KnownColor::ActiveCaption, System::Drawing::KnownColor::ActiveCaptionText, System::Drawing::KnownColor::AppWorkspace, System::Drawing::KnownColor::Control, System::Drawing::KnownColor::ControlDark, System::Drawing::KnownColor::ControlDarkDark, System::Drawing::KnownColor::ControlLight, System::Drawing::KnownColor::ControlLightLight, System::Drawing::KnownColor::ControlText, System::Drawing::KnownColor::Desktop, System::Drawing::KnownColor::GrayText, System::Drawing::KnownColor::Highlight, System::Drawing::KnownColor::HighlightText, System::Drawing::KnownColor::HotTrack, System::Drawing::KnownColor::InactiveBorder, System::Drawing::KnownColor::InactiveCaption, System::Drawing::KnownColor::InactiveCaptionText, System::Drawing::KnownColor::Info, System::Drawing::KnownColor::InfoText, System::Drawing::KnownColor::Menu, System::Drawing::KnownColor::MenuText, System::Drawing::KnownColor::ScrollBar, System::Drawing::KnownColor::Window, System::Drawing::KnownColor::WindowFrame, System::Drawing::KnownColor::WindowText, System::Drawing::KnownColor::Transparent, System::Drawing::KnownColor::AliceBlue, System::Drawing::KnownColor::AntiqueWhite, System::Drawing::KnownColor::Aqua, System::Drawing::KnownColor::Aquamarine, System::Drawing::KnownColor::Azure, System::Drawing::KnownColor::Beige, System::Drawing::KnownColor::Bisque, System::Drawing::KnownColor::Black, System::Drawing::KnownColor::BlanchedAlmond, System::Drawing::KnownColor::Blue, System::Drawing::KnownColor::BlueViolet, System::Drawing::KnownColor::Brown, System::Drawing::KnownColor::BurlyWood, System::Drawing::KnownColor::CadetBlue, System::Drawing::KnownColor::Chartreuse, System::Drawing::KnownColor::Chocolate, System::Drawing::KnownColor::Coral, System::Drawing::KnownColor::CornflowerBlue, System::Drawing::KnownColor::Cornsilk, System::Drawing::KnownColor::Crimson, System::Drawing::KnownColor::Cyan, System::Drawing::KnownColor::DarkBlue, System::Drawing::KnownColor::DarkCyan, System::Drawing::KnownColor::DarkGoldenrod, System::Drawing::KnownColor::DarkGray, System::Drawing::KnownColor::DarkGreen, System::Drawing::KnownColor::DarkKhaki, System::Drawing::KnownColor::DarkMagenta, System::Drawing::KnownColor::DarkOliveGreen, System::Drawing::KnownColor::DarkOrange, System::Drawing::KnownColor::DarkOrchid, System::Drawing::KnownColor::DarkRed, System::Drawing::KnownColor::DarkSalmon, System::Drawing::KnownColor::DarkSeaGreen, System::Drawing::KnownColor::DarkSlateBlue, System::Drawing::KnownColor::DarkSlateGray, System::Drawing::KnownColor::DarkTurquoise, System::Drawing::KnownColor::DarkViolet, System::Drawing::KnownColor::DeepPink, System::Drawing::KnownColor::DeepSkyBlue, System::Drawing::KnownColor::DimGray, System::Drawing::KnownColor::DodgerBlue, System::Drawing::KnownColor::Firebrick, System::Drawing::KnownColor::FloralWhite, System::Drawing::KnownColor::ForestGreen, System::Drawing::KnownColor::Fuchsia, System::Drawing::KnownColor::Gainsboro, System::Drawing::KnownColor::GhostWhite, System::Drawing::KnownColor::Gold, System::Drawing::KnownColor::Goldenrod, System::Drawing::KnownColor::Gray, System::Drawing::KnownColor::Green, System::Drawing::KnownColor::GreenYellow, System::Drawing::KnownColor::Honeydew, System::Drawing::KnownColor::HotPink, System::Drawing::KnownColor::IndianRed, System::Drawing::KnownColor::Indigo, System::Drawing::KnownColor::Ivory, System::Drawing::KnownColor::Khaki, System::Drawing::KnownColor::Lavender, System::Drawing::KnownColor::LavenderBlush, System::Drawing::KnownColor::LawnGreen, System::Drawing::KnownColor::LemonChiffon, System::Drawing::KnownColor::LightBlue, System::Drawing::KnownColor::LightCoral, System::Drawing::KnownColor::LightCyan, System::Drawing::KnownColor::LightGoldenrodYellow, System::Drawing::KnownColor::LightGray, System::Drawing::KnownColor::LightGreen, System::Drawing::KnownColor::LightPink, System::Drawing::KnownColor::LightSalmon, System::Drawing::KnownColor::LightSeaGreen, System::Drawing::KnownColor::LightSkyBlue, System::Drawing::KnownColor::LightSlateGray, System::Drawing::KnownColor::LightSteelBlue, System::Drawing::KnownColor::LightYellow, System::Drawing::KnownColor::Lime, System::Drawing::KnownColor::LimeGreen, System::Drawing::KnownColor::Linen, System::Drawing::KnownColor::Magenta, System::Drawing::KnownColor::Maroon, System::Drawing::KnownColor::MediumAquamarine, System::Drawing::KnownColor::MediumBlue, System::Drawing::KnownColor::MediumOrchid, System::Drawing::KnownColor::MediumPurple, System::Drawing::KnownColor::MediumSeaGreen, System::Drawing::KnownColor::MediumSlateBlue, System::Drawing::KnownColor::MediumSpringGreen, System::Drawing::KnownColor::MediumTurquoise, System::Drawing::KnownColor::MediumVioletRed, System::Drawing::KnownColor::MidnightBlue, System::Drawing::KnownColor::MintCream, System::Drawing::KnownColor::MistyRose, System::Drawing::KnownColor::Moccasin, System::Drawing::KnownColor::NavajoWhite, System::Drawing::KnownColor::Navy, System::Drawing::KnownColor::OldLace, System::Drawing::KnownColor::Olive, System::Drawing::KnownColor::OliveDrab, System::Drawing::KnownColor::Orange, System::Drawing::KnownColor::OrangeRed, System::Drawing::KnownColor::Orchid, System::Drawing::KnownColor::PaleGoldenrod, System::Drawing::KnownColor::PaleGreen, System::Drawing::KnownColor::PaleTurquoise, System::Drawing::KnownColor::PaleVioletRed, System::Drawing::KnownColor::PapayaWhip, System::Drawing::KnownColor::PeachPuff, System::Drawing::KnownColor::Peru, System::Drawing::KnownColor::Pink, System::Drawing::KnownColor::Plum, System::Drawing::KnownColor::PowderBlue, System::Drawing::KnownColor::Purple, System::Drawing::KnownColor::Red, System::Drawing::KnownColor::RosyBrown, System::Drawing::KnownColor::RoyalBlue, System::Drawing::KnownColor::SaddleBrown, System::Drawing::KnownColor::Salmon, System::Drawing::KnownColor::SandyBrown, System::Drawing::KnownColor::SeaGreen, System::Drawing::KnownColor::SeaShell, System::Drawing::KnownColor::Sienna, System::Drawing::KnownColor::Silver, System::Drawing::KnownColor::SkyBlue, System::Drawing::KnownColor::SlateBlue, System::Drawing::KnownColor::SlateGray, System::Drawing::KnownColor::Snow, System::Drawing::KnownColor::SpringGreen, System::Drawing::KnownColor::SteelBlue, System::Drawing::KnownColor::Tan, System::Drawing::KnownColor::Teal, System::Drawing::KnownColor::Thistle, System::Drawing::KnownColor::Tomato, System::Drawing::KnownColor::Turquoise, System::Drawing::KnownColor::Violet, System::Drawing::KnownColor::Wheat, System::Drawing::KnownColor::White, System::Drawing::KnownColor::WhiteSmoke, System::Drawing::KnownColor::Yellow, System::Drawing::KnownColor::YellowGreen, System::Drawing::KnownColor::ButtonFace, System::Drawing::KnownColor::ButtonHighlight, System::Drawing::KnownColor::ButtonShadow, System::Drawing::KnownColor::GradientActiveCaption, System::Drawing::KnownColor::GradientInactiveCaption, System::Drawing::KnownColor::MenuBar, System::Drawing::KnownColor::MenuHighlight});
			this->cddColor->Location = gcnew System::Drawing::Point(43, 0);
			this->cddColor->Name = "cddColor";
			this->cddColor->Size = gcnew System::Drawing::Size(288, 21);
			this->cddColor->TabIndex = 1;
			this->cddColor->Value = System::Drawing::Color::Empty;
			// 
			// cmdShowDialog
			// 
			this->cmdShowDialog->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles^>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right)));
			this->cmdShowDialog->Location = gcnew System::Drawing::Point(337, 0);
			this->cmdShowDialog->Name = "cmdShowDialog";
			this->cmdShowDialog->Size = gcnew System::Drawing::Size(30, 20);
			this->cmdShowDialog->TabIndex = 2;
			this->cmdShowDialog->Text = "...";
			this->cmdShowDialog->UseVisualStyleBackColor = true;
			this->cmdShowDialog->Click += gcnew System::EventHandler(this, &ColorBox::cmdShowDialog_Click);
			// 
			// ColorBox
			// 
			this->Controls->Add(this->cmdShowDialog);
			this->Controls->Add(this->cddColor);
			this->Controls->Add(this->lblColor);
			this->Name = "ColorBox";
			this->Size = gcnew System::Drawing::Size(370, 21);
			this->ResumeLayout(false);
			this->PerformLayout();

		}

		Color ^ColorBox::Value::get()
		{
			return cddColor->Value;
		}

		void ColorBox::Value::set(Color ^value)
		{
			cddColor->Value = value;
		}

		String ^ColorBox::LabelText::get()
		{
			return lblColor->Text;
		}

		void ColorBox::LabelText::set(String ^value)
		{
			lblColor->Text = value;
			Reset();
		}

		Font ^ColorBox::Font::get()
		{
			return lblColor->Font;
		}

		void ColorBox::Font::set(Font ^value)
		{
			lblColor->Font = value;
			Reset();
		}

		void ColorBox::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void ColorBox::cmdShowDialog_Click(Object ^sender, EventArgs ^e)
		{
			ColorDialog ^cdlg = gcnew ColorDialog();
			if (cdlg->ShowDialog(ParentForm) != DialogResult::OK)
			{
				return;
			}
			for each (Object ^item in cddColor->Items)
			{
				if (dynamic_cast<KnownColor^>(item) != nullptr)
				{
					KnownColor ^kn = safe_cast<KnownColor^>(item);
					if (Color::FromKnownColor(kn) == cdlg->Color)
					{
						cddColor->SelectedItem = kn;
						return;
					}
				}
			}
			if (cddColor->Items->Contains(cdlg->Color))
			{
				cddColor->SelectedItem = cdlg->Color;
				return;
			}
			else
			{
				cddColor->Items->Add(cdlg->Color);
				cddColor->SelectedIndex = cddColor->Items->Count - 1;
			}
		}

		void ColorBox::Reset()
		{
			cddColor->Left = lblColor->Width + 5;
			cddColor->Width = cmdShowDialog->Left - cddColor->Left - 10;
		}
	}
}
