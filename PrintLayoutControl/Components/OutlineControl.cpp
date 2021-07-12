#include "OutlineControl.h"
#include "ColorControls/ColorButton.h"
#include "RampSlider.h"
#include "DoubleBox.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Data;
using namespace System::Linq;
using namespace System::Text;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Forms;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		void OutlineControl::InitializeComponent()
		{
			this->grpOutline = gcnew System::Windows::Forms::GroupBox();
			this->btnEditOutline = gcnew System::Windows::Forms::Button();
			this->cbOutlineColor = gcnew TopoGraphicxGIS::Components::ColorButton();
			this->sldOutlineOpacity = gcnew TopoGraphicxGIS::Components::RampSlider();
			this->label2 = gcnew System::Windows::Forms::Label();
			this->dbxOutlineWidth = gcnew TopoGraphicxGIS::Components::DoubleBox();
			this->chkUseOutline = gcnew System::Windows::Forms::CheckBox();
			this->grpOutline->SuspendLayout();
			this->SuspendLayout();
			// 
			// grpOutline
			// 
			this->grpOutline->Controls->Add(this->btnEditOutline);
			this->grpOutline->Controls->Add(this->cbOutlineColor);
			this->grpOutline->Controls->Add(this->sldOutlineOpacity);
			this->grpOutline->Controls->Add(this->label2);
			this->grpOutline->Controls->Add(this->dbxOutlineWidth);
			this->grpOutline->Controls->Add(this->chkUseOutline);
			this->grpOutline->Location = gcnew System::Drawing::Point(3, 3);
			this->grpOutline->Name = "grpOutline";
			this->grpOutline->Size = gcnew System::Drawing::Size(199, 219);
			this->grpOutline->TabIndex = 0;
			this->grpOutline->TabStop = false;
			this->grpOutline->Text = "Outline";
			// 
			// btnEditOutline
			// 
			this->btnEditOutline->Location = gcnew System::Drawing::Point(105, 19);
			this->btnEditOutline->Name = "btnEditOutline";
			this->btnEditOutline->Size = gcnew System::Drawing::Size(75, 23);
			this->btnEditOutline->TabIndex = 1;
			this->btnEditOutline->Text = "&Edit...";
			this->btnEditOutline->UseVisualStyleBackColor = true;
			this->btnEditOutline->Click += gcnew System::EventHandler(this, &OutlineControl::btnEditOutline_Click);
			// 
			// cbOutlineColor
			// 
			this->cbOutlineColor->BevelRadius = 4;
			this->cbOutlineColor->Color = System::Drawing::Color::Blue;
			this->cbOutlineColor->LaunchDialogOnClick = true;
			this->cbOutlineColor->Location = gcnew System::Drawing::Point(35, 136);
			this->cbOutlineColor->Name = "cbOutlineColor";
			this->cbOutlineColor->RoundingRadius = 10;
			this->cbOutlineColor->Size = gcnew System::Drawing::Size(47, 36);
			this->cbOutlineColor->TabIndex = 4;
			this->cbOutlineColor->Text = "colorButton1";
			this->cbOutlineColor->ColorChanged += gcnew System::EventHandler(this, &OutlineControl::cbOutlineColor_ColorChanged);
			// 
			// sldOutlineOpacity
			// 
			this->sldOutlineOpacity->FlipRamp = false;
			this->sldOutlineOpacity->FlipText = false;
			this->sldOutlineOpacity->InvertRamp = false;
			this->sldOutlineOpacity->Location = gcnew System::Drawing::Point(99, 136);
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
			this->sldOutlineOpacity->TabIndex = 5;
			this->sldOutlineOpacity->Text = "rampSlider1";
			this->sldOutlineOpacity->TickColor = System::Drawing::Color::DarkGray;
			this->sldOutlineOpacity->TickSpacing = 5.0F;
			this->sldOutlineOpacity->Value = 0;
			this->sldOutlineOpacity->ValueChanged += gcnew System::EventHandler(this, &OutlineControl::sldOutlineOpacity_ValueChanged);
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Location = gcnew System::Drawing::Point(12, 107);
			this->label2->Name = "label2";
			this->label2->Size = gcnew System::Drawing::Size(70, 13);
			this->label2->TabIndex = 3;
			this->label2->Text = "Outline Color:";
			// 
			// dbxOutlineWidth
			// 
			this->dbxOutlineWidth->BackColorInvalid = System::Drawing::Color::Salmon;
			this->dbxOutlineWidth->BackColorRegular = System::Drawing::Color::Empty;
			this->dbxOutlineWidth->Caption = "Outline &Width:";
			this->dbxOutlineWidth->InvalidHelp = "The value entered could not be correctly parsed into a valid double precision flo" +
				"ating point value.";
			this->dbxOutlineWidth->IsValid = true;
			this->dbxOutlineWidth->Location = gcnew System::Drawing::Point(6, 54);
			this->dbxOutlineWidth->Name = "dbxOutlineWidth";
			this->dbxOutlineWidth->RegularHelp = "Enter a double precision floating point value.";
			this->dbxOutlineWidth->Size = gcnew System::Drawing::Size(177, 27);
			this->dbxOutlineWidth->TabIndex = 2;
			this->dbxOutlineWidth->Value = 0;
			this->dbxOutlineWidth->TextChanged += gcnew System::EventHandler(this, &OutlineControl::dbxOutlineWidth_TextChanged);
			// 
			// chkUseOutline
			// 
			this->chkUseOutline->AutoSize = true;
			this->chkUseOutline->Location = gcnew System::Drawing::Point(6, 23);
			this->chkUseOutline->Name = "chkUseOutline";
			this->chkUseOutline->Size = gcnew System::Drawing::Size(81, 17);
			this->chkUseOutline->TabIndex = 0;
			this->chkUseOutline->Text = "&Use Outline";
			this->chkUseOutline->UseVisualStyleBackColor = true;
			this->chkUseOutline->CheckedChanged += gcnew System::EventHandler(this, &OutlineControl::chkUseOutline_CheckedChanged);
			// 
			// OutlineControl
			// 
			this->AutoScaleDimensions = gcnew System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->Controls->Add(this->grpOutline);
			this->Name = "OutlineControl";
			this->Size = gcnew System::Drawing::Size(207, 229);
			this->grpOutline->ResumeLayout(false);
			this->grpOutline->PerformLayout();
			this->ResumeLayout(false);

		}

		OutlineControl::OutlineControl()
		{
			InitializeComponent();
		}

		OutlineControl::OutlineControl(IPattern ^pattern)
		{
			_pattern = pattern;
		}

		OutlineControl::OutlineControl(IPattern ^original, IPattern ^display)
		{
			_original = original;
			_pattern = display;
		}

		IPattern ^OutlineControl::Pattern::get()
		{
			return _pattern;
		}

		void OutlineControl::Pattern::set(IPattern ^value)
		{
			_pattern = value;
			UpdateOutlineControls();
		}

		void OutlineControl::UpdateOutlineControls()
		{
			_ignoreChanges = true;
			if (_pattern != nullptr)
			{
				chkUseOutline->Checked = _pattern->UseOutline;
				if (_pattern->Outline != nullptr)
				{
					cbOutlineColor->Color = _pattern->Outline.GetFillColor();
					sldOutlineOpacity->MaximumColor = cbOutlineColor->Color->ToOpaque();
					sldOutlineOpacity->Value = cbOutlineColor->Color->GetOpacity();
					dbxOutlineWidth->Value = _pattern->Outline.GetWidth();
				}
			}
			_ignoreChanges = false;
		}

		void OutlineControl::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void OutlineControl::OnOutlineChanged()
		{
			OutlineChanged(this, gcnew EventArgs());
		}

		void OutlineControl::OnChangesApplied()
		{
			ChangesApplied(this, gcnew EventArgs());
		}

		void OutlineControl::chkUseOutline_CheckedChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			if (_pattern != nullptr)
			{
				_pattern->UseOutline = chkUseOutline->Checked;
			}
			OutlineChanged(this, gcnew EventArgs());
		}

		void OutlineControl::btnEditOutline_Click(Object ^sender, EventArgs ^e)
		{
			DetailedLineSymbolDialog ^dlg;
			if (_original != nullptr)
			{
				dlg = gcnew DetailedLineSymbolDialog(_pattern->Outline);
			}
			else if (_pattern != nullptr)
			{
				dlg = gcnew DetailedLineSymbolDialog(_pattern->Outline);
			}
			else
			{
				return;
			}
			dlg->ChangesApplied += gcnew EventHandler(this, &OutlineControl::dlg_ChangesApplied);
			dlg->ShowDialog();
		}

		void OutlineControl::dlg_ChangesApplied(Object ^sender, EventArgs ^e)
		{
			UpdateOutlineControls();
			OnChangesApplied();
			OnOutlineChanged();
		}

		void OutlineControl::dbxOutlineWidth_TextChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			if (_pattern != nullptr)
			{
				if (_pattern->Outline == nullptr)
				{
					_pattern->Outline = gcnew LineSymbolizer(cbOutlineColor->Color, dbxOutlineWidth->Value);
				}
				else
				{
					_pattern->Outline.SetWidth(dbxOutlineWidth->Value);
				}
			}

			OnOutlineChanged();
		}

		void OutlineControl::sldOutlineOpacity_ValueChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			if (_pattern != nullptr)
			{
				_pattern->Outline.SetFillColor(_pattern->Outline.GetFillColor().ToTransparent(safe_cast<float>(sldOutlineOpacity->Value)));
			}
			cbOutlineColor->Color = sldOutlineOpacity->MaximumColor->ToTransparent(safe_cast<float>(sldOutlineOpacity->Value));
			OnOutlineChanged();
		}

		void OutlineControl::cbOutlineColor_ColorChanged(Object ^sender, EventArgs ^e)
		{
			if (_ignoreChanges)
			{
				return;
			}
			if (_pattern != nullptr)
			{
				_pattern->Outline.SetFillColor(cbOutlineColor->Color);
			}
			sldOutlineOpacity->Value = cbOutlineColor->Color->GetOpacity();
			sldOutlineOpacity->MaximumColor = cbOutlineColor->Color->ToOpaque();
			OnOutlineChanged();
		}
	}
}
