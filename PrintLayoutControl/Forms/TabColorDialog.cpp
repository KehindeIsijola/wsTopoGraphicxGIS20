#include "TabColorDialog.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Components;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		void TabColorDialog::InitializeComponent()
		{
			this->panel1 = gcnew System::Windows::Forms::Panel();
			this->btnApply = gcnew System::Windows::Forms::Button();
			this->btnCancel = gcnew System::Windows::Forms::Button();
			this->cmdOk = gcnew System::Windows::Forms::Button();
			this->tabColorControl1 = gcnew TopoGraphicxGIS::Components->TabColorControl();
			this->panel1->SuspendLayout();
			this->SuspendLayout();
			// 
			// panel1
			// 
			this->panel1->Controls->Add(this->btnApply);
			this->panel1->Controls->Add(this->btnCancel);
			this->panel1->Controls->Add(this->cmdOk);
			this->panel1->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->panel1->Location = System::Drawing::Point(0, 238);
			this->panel1->Name = "panel1";
			this->panel1->Size = System::Drawing::Size(246, 51);
			this->panel1->TabIndex = 0;
			// 
			// btnApply
			// 
			this->btnApply->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnApply->Location = System::Drawing::Point(73, 16);
			this->btnApply->Name = "btnApply";
			this->btnApply->Size = System::Drawing::Size(57, 23);
			this->btnApply->TabIndex = 2;
			this->btnApply->Text = "Apply";
			this->btnApply->UseVisualStyleBackColor = true;
			this->btnApply->Click += gcnew System::EventHandler(this, &TabColorDialog::btnApply_Click);
			// 
			// btnCancel
			// 
			this->btnCancel->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnCancel->Location = System::Drawing::Point(136, 16);
			this->btnCancel->Name = "btnCancel";
			this->btnCancel->Size = System::Drawing::Size(50, 23);
			this->btnCancel->TabIndex = 1;
			this->btnCancel->Text = "Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += gcnew System::EventHandler(this, &TabColorDialog::btnCancel_Click);
			// 
			// cmdOk
			// 
			this->cmdOk->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
			this->cmdOk->DialogResult = System::Windows::Forms::DialogResult::OK;
			this->cmdOk->Location = System::Drawing::Point(192, 16);
			this->cmdOk->Name = "cmdOk";
			this->cmdOk->Size = System::Drawing::Size(40, 23);
			this->cmdOk->TabIndex = 0;
			this->cmdOk->Text = "Ok";
			this->cmdOk->UseVisualStyleBackColor = true;
			this->cmdOk->Click += gcnew System::EventHandler(this, &TabColorDialog::cmdOk_Click);
			// 
			// tabColorControl1
			// 
			this->tabColorControl1->EndColor = System::Drawing::Color::Empty;
			this->tabColorControl1->HueShift = 0;
			this->tabColorControl1->Location = System::Drawing::Point(12, 12);
			this->tabColorControl1->Name = "tabColorControl1";
			this->tabColorControl1->Size = System::Drawing::Size(227, 219);
			this->tabColorControl1->StartColor = System::Drawing::Color::Empty;
			this->tabColorControl1->TabIndex = 1;
			this->tabColorControl1->UseRangeChecked = true;
			// 
			// TabColorDialog
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(246, 289);
			this->Controls->Add(this->tabColorControl1);
			this->Controls->Add(this->panel1);
			this->Name = "TabColorDialog";
			this->ShowIcon = false;
			this->ShowInTaskbar = false;
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = "CollectionPropertyGrid";
			this->panel1->ResumeLayout(false);
			this->ResumeLayout(false);

		}

		TabColorDialog::TabColorDialog()
		{
			InitializeComponent();
		}

		Color TabColorDialog::StartColor::get()
		{
			return tabColorControl1->StartColor;
		}

		void TabColorDialog::StartColor::set(Color value)
		{
			tabColorControl1->StartColor = value;
		}

		Color TabColorDialog::EndColor::get()
		{
			return tabColorControl1->EndColor;
		}

		void TabColorDialog::EndColor::set(Color value)
		{
			tabColorControl1->EndColor = value;
		}

		void TabColorDialog::btnApply_Click(Object ^sender, EventArgs ^e)
		{
			OnApplyChanges();
		}

		void TabColorDialog::btnCancel_Click(Object ^sender, EventArgs ^e)
		{
			Close();
		}

		void TabColorDialog::cmdOk_Click(Object ^sender, EventArgs ^e)
		{
			OnApplyChanges();
			Close();
		}

		void TabColorDialog::DisposeObject(bool disposing)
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
			ChangesApplied(this, gcnew EventArgs());
		}
	}
}
