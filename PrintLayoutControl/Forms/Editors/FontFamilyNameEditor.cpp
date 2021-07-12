#include "FontFamilyNameEditor.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace System::Drawing::Design;
using namespace System::ComponentModel;
using namespace System::Windows::Forms::Design;
using namespace System::Windows::Forms;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		Object ^FontFamilyNameEditor::EditValue(ITypeDescriptorContext ^context, IServiceProvider ^provider, Object ^value)
		{

			_dialogProvider = dynamic_cast<IWindowsFormsEditorService^>(provider->GetService(IWindowsFormsEditorService::typeid));
			ListBox ^cmb = gcnew ListBox();
			array<FontFamily^> ^fams = FontFamily::Families;
			cmb->SuspendLayout();
			for each (FontFamily ^fam in fams)
			{
				cmb->Items->Add(fam->Name);
			}
			cmb->SelectedValueChanged += gcnew System::EventHandler(this, &FontFamilyNameEditor::cmb_SelectedValueChanged);
			cmb->ResumeLayout();
			_dialogProvider->DropDownControl(cmb);
			String ^test = safe_cast<String^>(cmb->SelectedItem);
			return test;
		}

		void FontFamilyNameEditor::cmb_SelectedValueChanged(Object ^sender, EventArgs ^e)
		{
			_dialogProvider->CloseDropDown();

		}

		UITypeEditorEditStyle FontFamilyNameEditor::GetEditStyle(ITypeDescriptorContext ^context)
		{
			return UITypeEditorEditStyle::DropDown;
		}

		bool FontFamilyNameEditor::IsDropDownResizable::get()
		{
			return true;
		}
	}
}
