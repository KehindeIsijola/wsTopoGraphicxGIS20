#include "GradientControl.h"
#include "ColorLever.h"
#include "GradientSlider.h"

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

		void GradientControl::InitializeComponent()
		{
			this->gradientSlider1 = gcnew TopoGraphicxGIS::Components::GradientSlider();
			this->leverMinimum = gcnew TopoGraphicxGIS::Components::ColorLever();
			this->leverMaximum = gcnew TopoGraphicxGIS::Components::ColorLever();
			this->SuspendLayout();
			// 
			// gradientSlider1
			// 
			this->gradientSlider1->LeftHandle->Color = System::Drawing::Color::SteelBlue;
			this->gradientSlider1->LeftHandle->Position = 0.2F;
			this->gradientSlider1->LeftHandle->RoundingRadius = 4;
			this->gradientSlider1->LeftHandle->Visible = true;
			this->gradientSlider1->LeftHandle->Width = 10;
			this->gradientSlider1->Location = gcnew System::Drawing::Point(52, 20);
			this->gradientSlider1->Maximum = 1.0F;
			this->gradientSlider1->MaximumColor = System::Drawing::Color::Blue;
			this->gradientSlider1->Minimum = 0.0F;
			this->gradientSlider1->MinimumColor = System::Drawing::Color::Lime;
			this->gradientSlider1->Name = "gradientSlider1";
			this->gradientSlider1->RightHandle->Color = System::Drawing::Color::SteelBlue;
			this->gradientSlider1->RightHandle->Position = 0.8F;
			this->gradientSlider1->RightHandle->RoundingRadius = 4;
			this->gradientSlider1->RightHandle->Visible = true;
			this->gradientSlider1->RightHandle->Width = 10;
			this->gradientSlider1->Size = gcnew System::Drawing::Size(100, 61);
			this->gradientSlider1->TabIndex = 3;
			this->gradientSlider1->Text = "gradientSlider1";
			this->gradientSlider1->PositionChanging += gcnew System::EventHandler(this, &GradientControl::gradientSlider1_PositionChanging);
			this->gradientSlider1->PositionChanged += gcnew System::EventHandler(this, &GradientControl::gradientSlider1_PositionChanged);
			// 
			// leverMinimum
			// 
			this->leverMinimum->Angle = 0;
			this->leverMinimum->BackColor = System::Drawing::SystemColors::Control;
			this->leverMinimum->BarLength = 5;
			this->leverMinimum->BarWidth = 5;
			this->leverMinimum->BorderWidth = 5;
			this->leverMinimum->Color = System::Drawing::Color::FromArgb((safe_cast<int>((safe_cast<System::Byte>(0)))), (safe_cast<int>((safe_cast<System::Byte>(0)))), (safe_cast<int>((safe_cast<System::Byte>(255)))), (safe_cast<int>((safe_cast<System::Byte>(0)))));
			this->leverMinimum->Flip = true;
			this->leverMinimum->KnobColor = System::Drawing::Color::SteelBlue;
			this->leverMinimum->KnobRadius = 7;
			this->leverMinimum->Location = gcnew System::Drawing::Point(3, 0);
			this->leverMinimum->Name = "leverMinimum";
			this->leverMinimum->Opacity = 0.0F;
			this->leverMinimum->Size = gcnew System::Drawing::Size(50, 100);
			this->leverMinimum->TabIndex = 2;
			this->leverMinimum->Text = "colorLever2";
			this->leverMinimum->ColorChanged += gcnew System::EventHandler(this, &GradientControl::leverMinimum_ColorChanged);
			this->leverMinimum->ColorChanging += gcnew System::EventHandler(this, &GradientControl::leverMinimum_ColorChanging);
			// 
			// leverMaximum
			// 
			this->leverMaximum->Angle = 0;
			this->leverMaximum->BackColor = System::Drawing::SystemColors::Control;
			this->leverMaximum->BarLength = 5;
			this->leverMaximum->BarWidth = 5;
			this->leverMaximum->BorderWidth = 5;
			this->leverMaximum->Color = System::Drawing::Color::FromArgb((safe_cast<int>((safe_cast<System::Byte>(0)))), (safe_cast<int>((safe_cast<System::Byte>(0)))), (safe_cast<int>((safe_cast<System::Byte>(255)))));
			this->leverMaximum->Flip = false;
			this->leverMaximum->KnobColor = System::Drawing::Color::SteelBlue;
			this->leverMaximum->KnobRadius = 7;
			this->leverMaximum->Location = gcnew System::Drawing::Point(150, 0);
			this->leverMaximum->Name = "leverMaximum";
			this->leverMaximum->Opacity = 1.0F;
			this->leverMaximum->Size = gcnew System::Drawing::Size(50, 100);
			this->leverMaximum->TabIndex = 0;
			this->leverMaximum->Text = "colorLever1";
			this->leverMaximum->ColorChanged += gcnew System::EventHandler(this, &GradientControl::leverMaximum_ColorChanged);
			this->leverMaximum->ColorChanging += gcnew System::EventHandler(this, &GradientControl::leverMaximum_ColorChanging);
			// 
			// GradientControl
			// 
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::None;
			this->Controls->Add(this->gradientSlider1);
			this->Controls->Add(this->leverMinimum);
			this->Controls->Add(this->leverMaximum);
			this->Name = "GradientControl";
			this->Size = gcnew System::Drawing::Size(203, 103);
			this->ResumeLayout(false);

		}

		GradientControl::GradientControl()
		{
			InitializeComponent();
		}

		float GradientControl::StartValue::get()
		{
			return gradientSlider1->LeftHandle->Position;
		}

		void GradientControl::StartValue::set(float value)
		{
			gradientSlider1->LeftHandle->Position = value;
		}

		float GradientControl::EndValue::get()
		{
			return gradientSlider1->RightHandle->Position;
		}

		void GradientControl::EndValue::set(float value)
		{
			gradientSlider1->RightHandle->Position = value;
		}

		Color ^GradientControl::MinimumColor::get()
		{
			return gradientSlider1->MinimumColor;
		}

		void GradientControl::MinimumColor::set(Color ^value)
		{
			gradientSlider1->MinimumColor = value;
			leverMinimum->Color = value;
		}

		Color ^GradientControl::MaximumColor::get()
		{
			return gradientSlider1->MaximumColor;
		}

		void GradientControl::MaximumColor::set(Color ^value)
		{
			gradientSlider1->MaximumColor = value;
			leverMaximum->Color = value;
		}

		bool GradientControl::SlidersEnabled::get()
		{
			return gradientSlider1->Enabled;
		}

		void GradientControl::SlidersEnabled::set(bool value)
		{
			if (value == false)
			{
				gradientSlider1->LeftHandle->Position = gradientSlider1->Minimum;
				gradientSlider1->RightHandle->Position = gradientSlider1->Maximum;
			}
			gradientSlider1->Enabled = value;
			Invalidate();
		}

		void GradientControl::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void GradientControl::OnGradientChanged()
		{
			GradientChanged(this, gcnew EventArgs());
		}

		void GradientControl::OnGradientChanging()
		{
			GradientChanging(this, gcnew EventArgs());
		}

		void GradientControl::leverMinimum_ColorChanging(Object ^sender, EventArgs ^e)
		{
			gradientSlider1->MinimumColor = leverMinimum->Color;
			OnGradientChanging();
		}

		void GradientControl::leverMaximum_ColorChanging(Object ^sender, EventArgs ^e)
		{
			gradientSlider1->MaximumColor = leverMaximum->Color;
			OnGradientChanging();
		}

		void GradientControl::leverMaximum_ColorChanged(Object ^sender, EventArgs ^e)
		{
			gradientSlider1->MaximumColor = leverMaximum->Color;
			OnGradientChanged();
		}

		void GradientControl::leverMinimum_ColorChanged(Object ^sender, EventArgs ^e)
		{
			gradientSlider1->MinimumColor = leverMinimum->Color;
			OnGradientChanged();
		}

		void GradientControl::gradientSlider1_PositionChanging(Object ^sender, EventArgs ^e)
		{
			OnGradientChanging();
		}

		void GradientControl::gradientSlider1_PositionChanged(Object ^sender, EventArgs ^e)
		{
			OnGradientChanged();
		}
	}
}
