#include "AngleControl.h"
#include "AnglePicker.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Data;
using namespace System::Linq;
using namespace System::Text;
using namespace System::Windows::Forms;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		void AngleControl::InitializeComponent()
		{
			this->lblText = gcnew System::Windows::Forms::Label();
			this->nudAngle = gcnew System::Windows::Forms::NumericUpDown();
			this->anglePicker1 = gcnew TopoGraphicxGIS::Components::AnglePicker();
			(safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudAngle))->BeginInit();
			this->SuspendLayout();
			// 
			// lblText
			// 
			this->lblText->AutoSize = true;
			this->lblText->Location = gcnew System::Drawing::Point(3, 0);
			this->lblText->Name = "lblText";
			this->lblText->Size = gcnew System::Drawing::Size(37, 13);
			this->lblText->TabIndex = 0;
			this->lblText->Text = "&Angle:";
			// 
			// nudAngle
			// 
			this->nudAngle->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles^>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->nudAngle->Font = gcnew System::Drawing::Font("Microsoft Sans Serif", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->nudAngle->Location = gcnew System::Drawing::Point(115, 19);
			this->nudAngle->Maximum = System::Decimal(gcnew array<int>(4) {360, 0, 0, 0});
			this->nudAngle->Minimum = System::Decimal(gcnew array<int>(4) {-360, 0, 0, -2147483648});
			this->nudAngle->Name = "nudAngle";
			this->nudAngle->Size = gcnew System::Drawing::Size(55, 20);
			this->nudAngle->TabIndex = 4;
			this->nudAngle->TextAlign = System::Windows::Forms::HorizontalAlignment::Right;
			this->nudAngle->ValueChanged += gcnew System::EventHandler(this, &AngleControl::nudAngle_ValueChanged);
			// 
			// anglePicker1
			// 
			this->anglePicker1->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles^>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->anglePicker1->Angle = 0;
			this->anglePicker1->BorderStyle = System::Windows::Forms::BorderStyle::None;
			this->anglePicker1->CircleBorderColor = System::Drawing::Color::LightGray;
			this->anglePicker1->CircleBorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;
			this->anglePicker1->CircleFillColor = System::Drawing::Color::LightGray;
			this->anglePicker1->Clockwise = false;
			this->anglePicker1->KnobColor = System::Drawing::Color::Green;
			this->anglePicker1->KnobVisible = true;
			this->anglePicker1->Location = gcnew System::Drawing::Point(45, 0);
			this->anglePicker1->Name = "anglePicker1";
			this->anglePicker1->PieFillColor = System::Drawing::Color::SteelBlue;
			this->anglePicker1->Size = gcnew System::Drawing::Size(61, 60);
			this->anglePicker1->Snap = 3;
			this->anglePicker1->StartAngle = 0;
			this->anglePicker1->TabIndex = 1;
			this->anglePicker1->Text = "anglePicker1";
			this->anglePicker1->TextAlignment = System::Drawing::ContentAlignment::BottomCenter;
			this->anglePicker1->AngleChanged += gcnew System::EventHandler(this, &AngleControl::anglePicker1_AngleChanged);
			// 
			// AngleControl
			// 
			this->AutoScaleDimensions = gcnew System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::SystemColors::Control;
			this->Controls->Add(this->nudAngle);
			this->Controls->Add(this->anglePicker1);
			this->Controls->Add(this->lblText);
			this->Name = "AngleControl";
			this->Size = gcnew System::Drawing::Size(181, 63);
			(safe_cast<System::ComponentModel::ISupportInitialize^>(this->nudAngle))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}

		AngleControl::AngleControl()
		{
			InitializeComponent();
			Configure();
		}

		void AngleControl::Configure()
		{
			anglePicker1->AngleChosen += gcnew System::EventHandler(this, &AngleControl::anglePicker1_AngleChosen);
		}

		void AngleControl::anglePicker1_AngleChosen(Object ^sender, EventArgs ^e)
		{
			OnAngleChosen();
		}

		int AngleControl::Angle::get()
		{
			return anglePicker1->Angle;
		}

		void AngleControl::Angle::set(int value)
		{
			anglePicker1->Angle = value;
			nudAngle->Value = value;
		}

		bool AngleControl::Clockwise::get()
		{
			return anglePicker1->Clockwise;
		}

		void AngleControl::Clockwise::set(bool value)
		{
			anglePicker1->Clockwise = value;
		}

		Color ^AngleControl::KnobColor::get()
		{
			return anglePicker1->KnobColor;
		}

		void AngleControl::KnobColor::set(Color ^value)
		{
			anglePicker1->KnobColor = value;
		}

		int AngleControl::StartAngle::get()
		{
			return anglePicker1->StartAngle;
		}

		void AngleControl::StartAngle::set(int value)
		{
			anglePicker1->StartAngle = value;
		}

		String ^AngleControl::Caption::get()
		{
			return lblText->Text;
		}

		void AngleControl::Caption::set(String ^value)
		{
			lblText->Text = value;
		}

		void AngleControl::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void AngleControl::OnAngleChanged()
		{
			AngleChanged(this, gcnew EventArgs());
		}

		void AngleControl::OnAngleChosen()
		{
			AngleChosen(this, gcnew EventArgs());
		}

		void AngleControl::nudAngle_ValueChanged(Object ^sender, EventArgs ^e)
		{
			if (anglePicker1->Angle != nudAngle->Value)
			{
				anglePicker1->Angle = safe_cast<int>(nudAngle->Value);
				OnAngleChanged();
			}
		}

		void AngleControl::anglePicker1_AngleChanged(Object ^sender, EventArgs ^e)
		{
			if (nudAngle->Value != anglePicker1->Angle)
			{
				nudAngle->Value = anglePicker1->Angle;
				OnAngleChanged();
			}
		}
	}
}
