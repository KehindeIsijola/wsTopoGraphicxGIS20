#include "TopoGraphicxGIS.Components.FontFamilyControl.h"
#include "FontFamilyDropDown.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Data;
using namespace System::Linq;
using namespace System::Text;
using namespace System::Windows::Forms;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		FontFamilyControl::FontFamilyControl()
		{
			InitializeComponent();
			for each (FontFamily ^family in FontFamily::Families)
			{
				ffdNames->Items->Add(family->Name);
			}
			ffdNames->SelectedItem = "Arial";
			ffdNames->SelectedValueChanged += gcnew EventHandler(this, &FontFamilyControl::ffdNames_SelectedValueChanged);
		}

		String ^FontFamilyControl::SelectedFamily::get()
		{
			return ffdNames->SelectedItem.ToString();
		}

		void FontFamilyControl::SelectedFamily::set(String ^value)
		{
			ffdNames->SelectedItem = value;
		}

		FontFamily ^FontFamilyControl::GetSelectedFamily()
		{
			return gcnew FontFamily(ffdNames->SelectedItem.ToString());
		}

		void FontFamilyControl::ffdNames_SelectedValueChanged(Object ^sender, EventArgs ^e)
		{
			OnSelectedItemChanged();
		}

		void FontFamilyControl::OnSelectedItemChanged()
		{
			SelectedItemChanged(this, gcnew EventArgs());
		}

		void FontFamilyControl::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void FontFamilyControl::InitializeComponent()
		{
			this->ffdNames = gcnew TopoGraphicxGIS::Components::FontFamilyDropDown();
			this->SuspendLayout();
			// 
			// ffdNames
			// 
			this->ffdNames->Dock = System::Windows::Forms::DockStyle::Fill;
			this->ffdNames->DrawMode = System::Windows::Forms::DrawMode::OwnerDrawFixed;
			this->ffdNames->FormattingEnabled = true;
			this->ffdNames->Location = gcnew System::Drawing::Point(0, 0);
			this->ffdNames->Name = "ffdNames";
			this->ffdNames->Size = gcnew System::Drawing::Size(302, 21);
			this->ffdNames->TabIndex = 0;
			// 
			// FontFamilyControl
			// 
			this->AutoScaleDimensions = gcnew System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->Controls->Add(this->ffdNames);
			this->Name = "FontFamilyControl";
			this->Size = gcnew System::Drawing::Size(302, 20);
			this->ResumeLayout(false);

		}
	}
}
