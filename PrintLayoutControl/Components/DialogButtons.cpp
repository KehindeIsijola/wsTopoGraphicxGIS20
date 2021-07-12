#include "DialogButtons.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Windows::Forms;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		DialogButtons::DialogButtons()
		{
			InitializeComponent();
		}

		void DialogButtons::InitializeComponent()
		{
			this->btnOK = gcnew System::Windows::Forms::Button();
			this->btnCancel = gcnew System::Windows::Forms::Button();
			this->btnApply = gcnew System::Windows::Forms::Button();
			this->helpProvider1 = gcnew System::Windows::Forms::HelpProvider();
			this->SuspendLayout();
			// 
			// btnOK
			// 
			this->btnOK->Anchor = System::Windows::Forms::AnchorStyles::Right;
			this->btnOK->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->btnOK->Font = gcnew System::Drawing::Font("Tahoma", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->btnOK->Location = gcnew System::Drawing::Point(4, 7);
			this->btnOK->Name = "btnOK";
			this->btnOK->Size = gcnew System::Drawing::Size(75, 23);
			this->btnOK->TabIndex = 0;
			this->btnOK->Text = "OK";
			this->btnOK->UseVisualStyleBackColor = true;
			this->btnOK->Click += gcnew System::EventHandler(this, &DialogButtons::btnOK_Click);
			// 
			// btnCancel
			// 
			this->btnCancel->Anchor = System::Windows::Forms::AnchorStyles::Right;
			this->btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnCancel->Font = gcnew System::Drawing::Font("Tahoma", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->btnCancel->Location = gcnew System::Drawing::Point(85, 7);
			this->btnCancel->Name = "btnCancel";
			this->btnCancel->Size = gcnew System::Drawing::Size(75, 23);
			this->btnCancel->TabIndex = 1;
			this->btnCancel->Text = "Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += gcnew System::EventHandler(this, &DialogButtons::btnCancel_Click);
			// 
			// btnApply
			// 
			this->btnApply->Anchor = System::Windows::Forms::AnchorStyles::Right;
			this->btnApply->Font = gcnew System::Drawing::Font("Tahoma", 8.25F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (safe_cast<System::Byte>(0)));
			this->helpProvider1->SetHelpString(this->btnApply, "Click this button to apply the settings without closing the form");
			this->btnApply->Location = gcnew System::Drawing::Point(166, 7);
			this->btnApply->Name = "btnApply";
			this->helpProvider1->SetShowHelp(this->btnApply, true);
			this->btnApply->Size = gcnew System::Drawing::Size(75, 23);
			this->btnApply->TabIndex = 2;
			this->btnApply->Text = "&Apply";
			this->btnApply->UseVisualStyleBackColor = true;
			this->btnApply->Click += gcnew System::EventHandler(this, &DialogButtons::btnApply_Click);
			// 
			// DialogButtons
			// 
			this->Controls->Add(this->btnApply);
			this->Controls->Add(this->btnOK);
			this->Controls->Add(this->btnCancel);
			this->Name = "DialogButtons";
			this->Size = gcnew System::Drawing::Size(244, 36);
			this->ResumeLayout(false);

		}

		void DialogButtons::btnOK_Click(Object ^sender, System::EventArgs ^e)
		{
			OnOKClicked();
		}

		void DialogButtons::btnCancel_Click(Object ^sender, EventArgs ^e)
		{
			OnCancelClicked();
		}

		void DialogButtons::btnApply_Click(Object ^sender, EventArgs ^e)
		{
			OnApplyClicked();
		}

		void DialogButtons::OnOKClicked()
		{
			OkClicked(this, gcnew EventArgs());
		}

		void DialogButtons::OnCancelClicked()
		{
			CancelClicked(this, gcnew EventArgs());
		}

		void DialogButtons::OnApplyClicked()
		{
			ApplyClicked(this, gcnew EventArgs());
		}
	}
}
