#include "MapWindowDialog.h"

using namespace MapWindow::Data;
using namespace MapWindow::Drawing;
using namespace MapWindow::Components;

namespace $rootnamespace$
{

	void $safeitemname$::InitializeComponent()
	{
		this->panel1 = new System::Windows::Forms::Panel();
		this->btnApply = new System::Windows::Forms::Button();
		this->btnCancel = new System::Windows::Forms::Button();
		this->cmdOk = new System::Windows::Forms::Button();
		this->panel1->SuspendLayout();
		this->SuspendLayout();
		// 
		// panel1
		// 
		this->panel1->Controls->Add(this->btnApply);
		this->panel1->Controls->Add(this->btnCancel);
		this->panel1->Controls->Add(this->cmdOk);
		this->panel1->Dock = System::Windows::Forms::DockStyle::Bottom;
		this->panel1->Location = new System::Drawing::Point(0, 458);
		this->panel1->Name = L"panel1";
		this->panel1->Size = new System::Drawing::Size(444, 51);
		this->panel1->TabIndex = 0;
		// 
		// btnApply
		// 
		this->btnApply->Anchor = (static_cast<System::Windows::Forms::AnchorStyles*>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
		this->btnApply->Location = new System::Drawing::Point(271, 16);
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
		this->btnCancel->Location = new System::Drawing::Point(334, 16);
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
		this->cmdOk->Location = new System::Drawing::Point(390, 16);
		this->cmdOk->Name = L"cmdOk";
		this->cmdOk->Size = new System::Drawing::Size(40, 23);
		this->cmdOk->TabIndex = 0;
		this->cmdOk->Text = L"Ok";
		this->cmdOk->UseVisualStyleBackColor = true;
		this->cmdOk->Click += new System::EventHandler(this->cmdOk_Click);
		// 
		// CollectionPropertyGrid
		// 
		this->AutoScaleDimensions = new System::Drawing::SizeF(6.0F, 13.0F);
		this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
		this->ClientSize = new System::Drawing::Size(444, 509);
		this->Controls->Add(this->panel1);
		this->Name = L"CollectionPropertyGrid";
		this->ShowIcon = false;
		this->ShowInTaskbar = false;
		this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
		this->Text = L"CollectionPropertyGrid";
		this->panel1->ResumeLayout(false);
		this->ResumeLayout(false);

	}

	$safeitemname$::$safeitemname$()
	{
		InitializeComponent();
	}

	void $safeitemname$::btnApply_Click(std::any sender, EventArgs *e)
	{
		OnApplyChanges();
	}

	void $safeitemname$::btnCancel_Click(std::any sender, EventArgs *e)
	{
		Close();
	}

	void $safeitemname$::cmdOk_Click(std::any sender, EventArgs *e)
	{
		OnApplyChanges();
		Close();
	}

	void $safeitemname$::Dispose(bool disposing)
	{
		if (disposing && (components != nullptr))
		{
			delete components;
		}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//		base.Dispose(disposing);
	}

	void $safeitemname$::OnApplyChanges()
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
