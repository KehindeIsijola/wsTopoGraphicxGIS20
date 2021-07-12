#include "TabColorDialog.h"

using namespace MapWindow::Components;
namespace MapWindow
{
	namespace Forms
	{

		void TabColorDialog::InitializeComponent()
		{
			this->panel1 = new System::Windows::Forms::Panel();
			this->btnApply = new System::Windows::Forms::Button();
			this->btnCancel = new System::Windows::Forms::Button();
			this->cmdOk = new System::Windows::Forms::Button();
			this->tabColorControl1 = new MapWindow::Components->TabColorControl();
			this->panel1->SuspendLayout();
			this->SuspendLayout();
			// 
			// panel1
			// 
			this->panel1->Controls->Add(this->btnApply);
			this->panel1->Controls->Add(this->btnCancel);
			this->panel1->Controls->Add(this->cmdOk);
			this->panel1->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->panel1->Location = new System::Drawing::Point(0, 238);
			this->panel1->Name = L"panel1";
			this->panel1->Size = new System::Drawing::Size(246, 51);
			this->panel1->TabIndex = 0;
			// 
			// btnApply
			// 
			this->btnApply->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnApply->Location = new System::Drawing::Point(73, 16);
			this->btnApply->Name = L"btnApply";
			this->btnApply->Size = new System::Drawing::Size(57, 23);
			this->btnApply->TabIndex = 2;
			this->btnApply->Text = L"Apply";
			this->btnApply->UseVisualStyleBackColor = true;
			this->btnApply->Click += new System::EventHandler(this->btnApply_Click);
			// 
			// btnCancel
			// 
			this->btnCancel->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnCancel->Location = new System::Drawing::Point(136, 16);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = new System::Drawing::Size(50, 23);
			this->btnCancel->TabIndex = 1;
			this->btnCancel->Text = L"Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += new System::EventHandler(this->btnCancel_Click);
			// 
			// cmdOk
			// 
			this->cmdOk->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->cmdOk->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->cmdOk->Location = new System::Drawing::Point(192, 16);
			this->cmdOk->Name = L"cmdOk";
			this->cmdOk->Size = new System::Drawing::Size(40, 23);
			this->cmdOk->TabIndex = 0;
			this->cmdOk->Text = L"Ok";
			this->cmdOk->UseVisualStyleBackColor = true;
			this->cmdOk->Click += new System::EventHandler(this->cmdOk_Click);
			// 
			// tabColorControl1
			// 
			this->tabColorControl1->EndColor = System::Drawing::Color::Empty;
			this->tabColorControl1->HueShift = 0;
			this->tabColorControl1->Location = new System::Drawing::Point(12, 12);
			this->tabColorControl1->Name = L"tabColorControl1";
			this->tabColorControl1->Size = new System::Drawing::Size(227, 219);
			this->tabColorControl1->StartColor = System::Drawing::Color::Empty;
			this->tabColorControl1->TabIndex = 1;
			this->tabColorControl1->UseRangeChecked = true;
			// 
			// TabColorDialog
			// 
			this->AutoScaleDimensions = new System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = new System::Drawing::Size(246, 289);
			this->Controls->Add(this->tabColorControl1);
			this->Controls->Add(this->panel1);
			this->Name = L"TabColorDialog";
			this->ShowIcon = false;
			this->ShowInTaskbar = false;
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"CollectionPropertyGrid";
			this->panel1->ResumeLayout(false);
			this->ResumeLayout(false);

		}

		TabColorDialog::TabColorDialog()
		{
			InitializeComponent();
		}

		Color *TabColorDialog::getStartColor() const
		{
			return tabColorControl1->StartColor;
		}

		void TabColorDialog::setStartColor(Color *value)
		{
			tabColorControl1->StartColor = value;
		}

		Color *TabColorDialog::getEndColor() const
		{
			return tabColorControl1->EndColor;
		}

		void TabColorDialog::setEndColor(Color *value)
		{
			tabColorControl1->EndColor = value;
		}

		void TabColorDialog::btnApply_Click(std::any sender, EventArgs *e)
		{
			OnApplyChanges();
		}

		void TabColorDialog::btnCancel_Click(std::any sender, EventArgs *e)
		{
			Close();
		}

		void TabColorDialog::cmdOk_Click(std::any sender, EventArgs *e)
		{
			OnApplyChanges();
			Close();
		}

		void TabColorDialog::Dispose(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void TabColorDialog::OnApplyChanges()
		{
			if (ChangesApplied != nullptr)
			{
				for (auto listener : ChangesApplied->listeners())
				{
					listener(this, new EventArgs());
				}
			}
		}
	}
}
