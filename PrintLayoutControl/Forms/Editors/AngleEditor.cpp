#include "AngleEditor.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing::Design;
using namespace System::Windows::Forms::Design;
using namespace TopoGraphicxGIS::Components;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		AngleEditor::AngleEditor()
		{

		}

		Object ^AngleEditor::EditValue(ITypeDescriptorContext ^context, IServiceProvider ^provider, Object ^value)
		{
			_dialogProvider = dynamic_cast<IWindowsFormsEditorService^>(provider->GetService(IWindowsFormsEditorService::typeid));
			AngleControl ^ac = gcnew AngleControl();
			ac->Angle = Convert::ToInt32(value);
			ac->AngleChosen += gcnew EventHandler(this, &AngleEditor::ac_AngleChosen);
			_dialogProvider->DropDownControl(dynamic_cast<System::Windows::Forms::Control^>(ac));
			return safe_cast<Object^>(safe_cast<double>(ac->Angle));
		}

		void AngleEditor::ac_AngleChosen(Object ^sender, EventArgs ^e)
		{
			_dialogProvider->CloseDropDown();
		}

		UITypeEditorEditStyle AngleEditor::GetEditStyle(ITypeDescriptorContext ^context)
		{
			return UITypeEditorEditStyle::DropDown;
		}

		bool AngleEditor::IsDropDownResizable::get()
		{
			return true;
		}
	}
}
