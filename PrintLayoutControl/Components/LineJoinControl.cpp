#include "LineJoinControl.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		LineJoinControl::LineJoinControl()
		{
			InitializeComponent();
		}

		void LineJoinControl::InitializeComponent()
		{
			this->grpLineJoins = gcnew System::Windows::Forms::GroupBox();
			this->radBevel = gcnew System::Windows::Forms::RadioButton();
			this->radRound = gcnew System::Windows::Forms::RadioButton();
			this->radMiter = gcnew System::Windows::Forms::RadioButton();
			this->grpLineJoins->SuspendLayout();
			this->SuspendLayout();
			// 
			// grpLineJoins
			// 
			this->grpLineJoins->Controls->Add(this->radBevel);
			this->grpLineJoins->Controls->Add(this->radRound);
			this->grpLineJoins->Controls->Add(this->radMiter);
			this->grpLineJoins->Dock = System::Windows::Forms::DockStyle::Fill;
			this->grpLineJoins->Location = gcnew System::Drawing::Point(0, 0);
			this->grpLineJoins->Name = "grpLineJoins";
			this->grpLineJoins->Size = gcnew System::Drawing::Size(76, 97);
			this->grpLineJoins->TabIndex = 0;
			this->grpLineJoins->TabStop = false;
			this->grpLineJoins->Text = "Line Joins";
			// 
			// radBevel
			// 
			this->radBevel->AutoSize = true;
			this->radBevel->Location = gcnew System::Drawing::Point(12, 69);
			this->radBevel->Name = "radBevel";
			this->radBevel->Size = gcnew System::Drawing::Size(52, 17);
			this->radBevel->TabIndex = 2;
			this->radBevel->Text = "&Bevel";
			this->radBevel->UseVisualStyleBackColor = true;
			this->radBevel->CheckedChanged += gcnew System::EventHandler(this, &LineJoinControl::radBevel_CheckedChanged);
			// 
			// radRound
			// 
			this->radRound->AutoSize = true;
			this->radRound->Checked = true;
			this->radRound->Location = gcnew System::Drawing::Point(12, 46);
			this->radRound->Name = "radRound";
			this->radRound->Size = gcnew System::Drawing::Size(57, 17);
			this->radRound->TabIndex = 1;
			this->radRound->TabStop = true;
			this->radRound->Text = "&Round";
			this->radRound->UseVisualStyleBackColor = true;
			this->radRound->CheckedChanged += gcnew System::EventHandler(this, &LineJoinControl::radRound_CheckedChanged);
			// 
			// radMiter
			// 
			this->radMiter->AutoSize = true;
			this->radMiter->Location = gcnew System::Drawing::Point(12, 23);
			this->radMiter->Name = "radMiter";
			this->radMiter->Size = gcnew System::Drawing::Size(48, 17);
			this->radMiter->TabIndex = 0;
			this->radMiter->Text = "&Miter";
			this->radMiter->UseVisualStyleBackColor = true;
			this->radMiter->CheckedChanged += gcnew System::EventHandler(this, &LineJoinControl::radMiter_CheckedChanged);
			// 
			// LineJoinControl
			// 
			this->Controls->Add(this->grpLineJoins);
			this->Name = "LineJoinControl";
			this->Size = gcnew System::Drawing::Size(76, 97);
			this->grpLineJoins->ResumeLayout(false);
			this->grpLineJoins->PerformLayout();
			this->ResumeLayout(false);

		}

		String ^LineJoinControl::Text::get()
		{
			if (grpLineJoins != nullptr)
			{
				return grpLineJoins->Text;
			}
			return nullptr;
		}

		void LineJoinControl::Text::set(String ^value)
		{
			if (grpLineJoins != nullptr)
			{
				grpLineJoins->Text = value;
			}
		}

		LineJoinTypes ^LineJoinControl::Value::get()
		{
			return _joinType;
		}

		void LineJoinControl::Value::set(LineJoinTypes ^value)
		{
			_joinType = value;
			switch (value)
			{
				case LineJoinTypes::Bevel:
					radBevel->Checked = true;
					break;
				case LineJoinTypes::Mitre:
					radMiter->Checked = true;
					break;
				case LineJoinTypes::Round:
					radRound->Checked = true;
					break;
			}
		}

		void LineJoinControl::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void LineJoinControl::OnValueChanged()
		{
			ValueChanged(this, gcnew EventArgs());
		}

		void LineJoinControl::radMiter_CheckedChanged(Object ^sender, EventArgs ^e)
		{
			if (radMiter->Checked && _joinType != LineJoinTypes::Mitre)
			{
				_joinType = LineJoinTypes::Mitre;
				OnValueChanged();
			}
		}

		void LineJoinControl::radRound_CheckedChanged(Object ^sender, EventArgs ^e)
		{
			if (radRound->Checked && _joinType != LineJoinTypes::Round)
			{
				_joinType = LineJoinTypes::Round;
				OnValueChanged();
			}
		}

		void LineJoinControl::radBevel_CheckedChanged(Object ^sender, EventArgs ^e)
		{
			if (radBevel->Checked && _joinType != LineJoinTypes::Bevel)
			{
				_joinType = LineJoinTypes::Bevel;
				OnValueChanged();
			}
		}
	}
}
