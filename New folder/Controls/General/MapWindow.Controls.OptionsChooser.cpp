#include "MapWindow.Controls.OptionsChooser.h"

namespace MapWindow
{
	namespace Controls
	{

		OptionsChooser::OptionsChooser()
		{
			InitializeComponent();
		}

		void OptionsChooser::listBox1_DoubleClick(std::any sender, EventArgs *e)
		{
			if (this->listBox1->SelectedIndex >= 0)
			{
				this->DialogResult = System::Windows::Forms::DialogResult::OK;
			}
		}

		ListBox *OptionsChooser::getListBox() const
		{
			return this->listBox1;
		}

		Label *OptionsChooser::getLabel() const
		{
			return this->lblMessage;
		}

		void OptionsChooser::Dispose(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void OptionsChooser::InitializeComponent()
		{
			this->lblMessage = new System::Windows::Forms::Label();
			this->listBox1 = new System::Windows::Forms::ListBox();
			this->btnOk = new System::Windows::Forms::Button();
			this->btnCancel = new System::Windows::Forms::Button();
			//this.chkUseAnswerLater = new System.Windows.Forms.CheckBox();
			this->SuspendLayout();
			// 
			// lblMessage
			// 
			this->lblMessage->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>(((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->lblMessage->Location = System::Drawing::Point(10, 15);
			this->lblMessage->Name = L"lblMessage";
			this->lblMessage->Size = System::Drawing::Size(341, 39);
			this->lblMessage->TabIndex = 0;
			this->lblMessage->Text = L"Message";
			// 
			// listBox1
			// 
			this->listBox1->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Bottom) | System::Windows::Forms::AnchorStyles::Left) | System::Windows::Forms::AnchorStyles::Right)));
			this->listBox1->Font = new System::Drawing::Font(L"Microsoft Sans Serif", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(204)));
			this->listBox1->FormattingEnabled = true;
			this->listBox1->ItemHeight = 16;
			this->listBox1->Location = System::Drawing::Point(12, 57);
			this->listBox1->Name = L"listBox1";
			this->listBox1->Size = System::Drawing::Size(349, 148);
			this->listBox1->TabIndex = 1;
			this->listBox1->DoubleClick += new System::EventHandler(this->listBox1_DoubleClick);
			// 
			// btnOk
			// 
			this->btnOk->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left)));
			this->btnOk->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->btnOk->Location = System::Drawing::Point(167, 213);
			this->btnOk->Name = L"btnOk";
			this->btnOk->Size = System::Drawing::Size(92, 26);
			this->btnOk->TabIndex = 2;
			this->btnOk->Text = L"Ok";
			this->btnOk->UseVisualStyleBackColor = true;
			// 
			// btnCancel
			// 
			this->btnCancel->Anchor = (static_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Left)));
			this->btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnCancel->Location = System::Drawing::Point(265, 213);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = System::Drawing::Size(92, 26);
			this->btnCancel->TabIndex = 3;
			this->btnCancel->Text = L"Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			// 
			// chkCustom
			// 
			//this.chkUseAnswerLater.Anchor = ((System.Windows.Forms.AnchorStyles)((System.Windows.Forms.AnchorStyles.Bottom | System.Windows.Forms.AnchorStyles.Left)));
			//this.chkUseAnswerLater.AutoSize = true;
			//this.chkUseAnswerLater.Location = new System.Drawing.Point(22, 218);
			//this.chkUseAnswerLater.Name = "chkCustom";
			//this.chkUseAnswerLater.Size = new System.Drawing.Size(129, 17);
			//this.chkUseAnswerLater.TabIndex = 4;
			//this.chkUseAnswerLater.Text = "Don\'t show this dialog";
			//this.chkUseAnswerLater.UseVisualStyleBackColor = true;
			// 
			// OptionsChooser
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->CancelButton = this->btnCancel;
			this->ClientSize = System::Drawing::Size(369, 247);
			//this.Controls.Add(this.chkUseAnswerLater);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->btnOk);
			this->Controls->Add(this->listBox1);
			this->Controls->Add(this->lblMessage);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->MinimizeBox = false;
			this->Name = L"OptionsChooser";
			this->ShowInTaskbar = false;
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Choose option";
			this->ResumeLayout(false);
			this->PerformLayout();

		}
	}
}
