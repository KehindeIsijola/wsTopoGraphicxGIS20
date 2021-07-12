#include "LabelAlignmentControl.h"
#include "LabelAlignmentPicker.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Windows::Forms;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		LabelAlignmentControl::LabelAlignmentControl()
		{
			InitializeComponent();
			Height = 25;
			labelAlignmentPicker1->Visible = false;
			labelAlignmentPicker1->ValueChanged += gcnew System::EventHandler(this, &LabelAlignmentControl::labelAlignmentPicker1_ValueChanged);
		}

		void LabelAlignmentControl::labelAlignmentPicker1_ValueChanged(Object ^sender, EventArgs ^e)
		{
			lblAlignmentText->Text = labelAlignmentPicker1->Value->ToString();
			Height = 25;
			labelAlignmentPicker1->Visible = false;
			OnValueChanged(sender, e);
		}

		void LabelAlignmentControl::OnValueChanged(Object ^sender, EventArgs ^e)
		{
			ValueChanged(sender, e);
		}

		ContentAlignment ^LabelAlignmentControl::Value::get()
		{
			if (labelAlignmentPicker1 == nullptr)
			{
				return ContentAlignment::MiddleCenter;
			}
			return labelAlignmentPicker1->Value;
		}

		void LabelAlignmentControl::Value::set(ContentAlignment ^value)
		{
			labelAlignmentPicker1->Value = value;
			lblAlignmentText->Text = value->ToString();
		}

		void LabelAlignmentControl::InitializeComponent()
		{
			System::ComponentModel::ComponentResourceManager ^resources = gcnew System::ComponentModel::ComponentResourceManager(LabelAlignmentControl::typeid);
			this->btnDrop = gcnew System::Windows::Forms::Button();
			this->lblAlignmentText = gcnew System::Windows::Forms::Label();
			this->labelAlignmentPicker1 = gcnew TopoGraphicxGIS::Components::LabelAlignmentPicker();
			this->SuspendLayout();
			// 
			// btnDrop
			// 
			this->btnDrop->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles^>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right)));
			this->btnDrop->Image = (safe_cast<System::Drawing::Image^>(resources->GetObject("btnDrop.Image")));
			this->btnDrop->Location = gcnew System::Drawing::Point(136, 3);
			this->btnDrop->Name = "btnDrop";
			this->btnDrop->Size = gcnew System::Drawing::Size(28, 21);
			this->btnDrop->TabIndex = 1;
			this->btnDrop->UseVisualStyleBackColor = true;
			this->btnDrop->Click += gcnew System::EventHandler(this, &LabelAlignmentControl::btnDrop_Click);
			// 
			// lblAlignmentText
			// 
			this->lblAlignmentText->BackColor = System::Drawing::Color::White;
			this->lblAlignmentText->BorderStyle = System::Windows::Forms::BorderStyle::Fixed3D;
			this->lblAlignmentText->Location = gcnew System::Drawing::Point(3, 1);
			this->lblAlignmentText->Name = "lblAlignmentText";
			this->lblAlignmentText->Size = gcnew System::Drawing::Size(131, 22);
			this->lblAlignmentText->TabIndex = 3;
			this->lblAlignmentText->Text = "MiddleCenter";
			this->lblAlignmentText->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			// 
			// labelAlignmentPicker1
			// 
			this->labelAlignmentPicker1->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles^>(((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->labelAlignmentPicker1->Location = gcnew System::Drawing::Point(3, 29);
			this->labelAlignmentPicker1->Name = "labelAlignmentPicker1";
			this->labelAlignmentPicker1->Size = gcnew System::Drawing::Size(161, 80);
			this->labelAlignmentPicker1->TabIndex = 2;
			this->labelAlignmentPicker1->Text = "labelAlignmentPicker1";
			this->labelAlignmentPicker1->Value = System::Drawing::ContentAlignment::MiddleCenter;
			// 
			// LabelAlignmentControl
			// 
			this->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->Controls->Add(this->lblAlignmentText);
			this->Controls->Add(this->labelAlignmentPicker1);
			this->Controls->Add(this->btnDrop);
			this->Name = "LabelAlignmentControl";
			this->Size = gcnew System::Drawing::Size(167, 112);
			this->ResumeLayout(false);

		}

		void LabelAlignmentControl::btnDrop_Click(Object ^sender, EventArgs ^e)
		{
			labelAlignmentPicker1->Visible = true;
			Height = 112;
		}
	}
}
