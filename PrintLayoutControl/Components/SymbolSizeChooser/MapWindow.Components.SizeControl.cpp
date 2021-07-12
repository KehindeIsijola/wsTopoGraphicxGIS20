#include "TopoGraphicxGIS.Components.SizeControl.h"
#include "SymbolSizeChooser.h"
#include "Size2DDialog.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Data;
using namespace System::Linq;
using namespace System::Text;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		SizeControl::SizeControl()
		{
			InitializeComponent();
			_editDialog = gcnew Size2DDialog();
			_editDialog->ChangesApplied += gcnew System::EventHandler(this, &SizeControl::_editDialog_ChangesApplied);
			scSizes->SelectedSizeChanged += gcnew System::EventHandler(this, &SizeControl::scSizes_SelectedSizeChanged);
		}

		void SizeControl::InitializeComponent()
		{
			this->grpSize = gcnew System::Windows::Forms::GroupBox();
			this->scSizes = gcnew TopoGraphicxGIS::Components::SymbolSizeChooser();
			this->btnEdit = gcnew System::Windows::Forms::Button();
			this->grpSize->SuspendLayout();
			(safe_cast<System::ComponentModel::ISupportInitialize^>(this->scSizes))->BeginInit();
			this->SuspendLayout();
			// 
			// grpSize
			// 
			this->grpSize->Controls->Add(this->scSizes);
			this->grpSize->Controls->Add(this->btnEdit);
			this->grpSize->Dock = System::Windows::Forms::DockStyle::Fill;
			this->grpSize->Location = gcnew System::Drawing::Point(0, 0);
			this->grpSize->Name = "grpSize";
			this->grpSize->Size = gcnew System::Drawing::Size(199, 64);
			this->grpSize->TabIndex = 0;
			this->grpSize->TabStop = false;
			this->grpSize->Text = "Symbol Size:";
			// 
			// scSizes
			// 
			this->scSizes->BoxBackColor = System::Drawing::SystemColors::Control;
			this->scSizes->BoxSelectionColor = System::Drawing::SystemColors::Highlight;
			this->scSizes->BoxSize = gcnew System::Drawing::Size(36, 36);
			this->scSizes->Location = gcnew System::Drawing::Point(9, 18);
			this->scSizes->Name = "scSizes";
			this->scSizes->NumBoxes = 4;
			this->scSizes->Orientation = System::Windows::Forms::Orientation::Horizontal;
			this->scSizes->RoundingRadius = 6;
			this->scSizes->Size = gcnew System::Drawing::Size(159, 45);
			this->scSizes->TabIndex = 0;
			this->scSizes->Text = "symbolSizeChooser1";
			// 
			// btnEdit
			// 
			this->btnEdit->Location = gcnew System::Drawing::Point(168, 25);
			this->btnEdit->Name = "btnEdit";
			this->btnEdit->Size = gcnew System::Drawing::Size(25, 23);
			this->btnEdit->TabIndex = 1;
			this->btnEdit->Text = "...";
			this->btnEdit->TextAlign = System::Drawing::ContentAlignment::TopCenter;
			this->btnEdit->UseVisualStyleBackColor = true;
			this->btnEdit->Click += gcnew System::EventHandler(this, &SizeControl::btnEdit_Click);
			// 
			// SizeControl
			// 
			this->AutoScaleDimensions = gcnew System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->Controls->Add(this->grpSize);
			this->Name = "SizeControl";
			this->Size = gcnew System::Drawing::Size(199, 64);
			this->grpSize->ResumeLayout(false);
			(safe_cast<System::ComponentModel::ISupportInitialize^>(this->scSizes))->EndInit();
			this->ResumeLayout(false);

		}

		ISymbol ^SizeControl::Symbol::get()
		{
			return scSizes->Symbol;
		}

		void SizeControl::Symbol::set(ISymbol ^value)
		{
			scSizes->Symbol = value;
			_editDialog->Symbol = value;
		}

		void SizeControl::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void SizeControl::OnSelectedSizeChanged()
		{
			SelectedSizeChanged(this, gcnew EventArgs());
		}

		void SizeControl::btnEdit_Click(Object ^sender, EventArgs ^e)
		{
			_editDialog->ShowDialog();
		}

		void SizeControl::_editDialog_ChangesApplied(Object ^sender, EventArgs ^e)
		{
			scSizes->Invalidate();
			OnSelectedSizeChanged();
		}

		void SizeControl::scSizes_SelectedSizeChanged(Object ^sender, EventArgs ^e)
		{
			// Even though this is a reference type, and the "symbol" property is
			// up to date on the edit dialog, we need to force it to regenerate 
			// the actual text values in the text boxes.
			_editDialog->Symbol = scSizes->Symbol;
			OnSelectedSizeChanged();
		}
	}
}
