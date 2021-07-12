#include "TopoGraphicxGISDialog.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::Text;
using namespace System::Windows::Forms;
using namespace System::Linq;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Components;

namespace $rootnamespace$
{

	void $safeitemname$::InitializeComponent()
	{
		this->panel1 = gcnew System::Windows::Forms::Panel();
		this->btnApply = gcnew System::Windows::Forms::Button();
		this->btnCancel = gcnew System::Windows::Forms::Button();
		this->cmdOk = gcnew System::Windows::Forms::Button();
		this->panel1->SuspendLayout();
		this->SuspendLayout();
		// 
		// panel1
		// 
		this->panel1->Controls->Add(this->btnApply);
		this->panel1->Controls->Add(this->btnCancel);
		this->panel1->Controls->Add(this->cmdOk);
		this->panel1->Dock = System::Windows::Forms::DockStyle::Bottom;
		this->panel1->Location = System::Drawing::Point(0, 458);
		this->panel1->Name = "panel1";
		this->panel1->Size = System::Drawing::Size(444, 51);
		this->panel1->TabIndex = 0;
		// 
		// btnApply
		// 
		this->btnApply->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
		this->btnApply->Location = System::Drawing::Point(271, 16);
		this->btnApply->Name = "btnApply";
		this->btnApply->Size = System::Drawing::Size(57, 23);
		this->btnApply->TabIndex = 2;
		this->btnApply->Text = "Apply";
		this->btnApply->UseVisualStyleBackColor = true;
		this->btnApply->Click += gcnew System::EventHandler(this, &$safeitemname$::btnApply_Click);
		// 
		// btnCancel
		// 
		this->btnCancel->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
		this->btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;
		this->btnCancel->Location = System::Drawing::Point(334, 16);
		this->btnCancel->Name = "btnCancel";
		this->btnCancel->Size = System::Drawing::Size(50, 23);
		this->btnCancel->TabIndex = 1;
		this->btnCancel->Text = "Cancel";
		this->btnCancel->UseVisualStyleBackColor = true;
		this->btnCancel->Click += gcnew System::EventHandler(this, &$safeitemname$::btnCancel_Click);
		// 
		// cmdOk
		// 
		this->cmdOk->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles>((System::Windows::Forms::AnchorStyles::Bottom | System::Windows::Forms::AnchorStyles::Right)));
		this->cmdOk->DialogResult = System::Windows::Forms::DialogResult::OK;
		this->cmdOk->Location = System::Drawing::Point(390, 16);
		this->cmdOk->Name = "cmdOk";
		this->cmdOk->Size = System::Drawing::Size(40, 23);
		this->cmdOk->TabIndex = 0;
		this->cmdOk->Text = "Ok";
		this->cmdOk->UseVisualStyleBackColor = true;
		this->cmdOk->Click += gcnew System::EventHandler(this, &$safeitemname$::cmdOk_Click);
		// 
		// CollectionPropertyGrid
		// 
		this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
		this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
		this->ClientSize = System::Drawing::Size(444, 509);
		this->Controls->Add(this->panel1);
		this->Name = "CollectionPropertyGrid";
		this->ShowIcon = false;
		this->ShowInTaskbar = false;
		this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
		this->Text = "CollectionPropertyGrid";
		this->panel1->ResumeLayout(false);
		this->ResumeLayout(false);

	}

	$safeitemname$::$safeitemname$()
	{
		InitializeComponent();
	}

	void $safeitemname$::btnApply_Click(Object ^sender, EventArgs ^e)
	{
		OnApplyChanges();
	}

	void $safeitemname$::btnCancel_Click(Object ^sender, EventArgs ^e)
	{
		Close();
	}

	void $safeitemname$::cmdOk_Click(Object ^sender, EventArgs ^e)
	{
		OnApplyChanges();
		Close();
	}

	void $safeitemname$::DisposeObject(bool disposing)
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
		ChangesApplied(this, gcnew EventArgs());
	}
}
