#include "AzimuthAngleEditor.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing::Design;
using namespace System::Windows::Forms::Design;
using namespace TopoGraphicxGIS::Components;
using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		AzimuthAngleEditor::AzimuthAngleEditor()
		{

		}

		Object ^AzimuthAngleEditor::EditValue(ITypeDescriptorContext ^context, IServiceProvider ^provider, Object ^value)
		{
			_dialogProvider = dynamic_cast<IWindowsFormsEditorService^>(provider->GetService(IWindowsFormsEditorService::typeid));
			AngleControl ^ac = gcnew AngleControl();
			ac->StartAngle = 90;
			ac->Clockwise = true;
			ac->Angle = Convert::ToInt32(value);
			ac->AngleChosen += gcnew EventHandler(this, &AzimuthAngleEditor::ac_AngleChosen);
			_dialogProvider->DropDownControl(dynamic_cast<System::Windows::Forms::Control^>(ac));
			return safe_cast<Object^>(safe_cast<double>(ac->Angle));
		}

		void AzimuthAngleEditor::ac_AngleChosen(Object ^sender, EventArgs ^e)
		{
			_dialogProvider->CloseDropDown();
		}

		UITypeEditorEditStyle AzimuthAngleEditor::GetEditStyle(ITypeDescriptorContext ^context)
		{
			return UITypeEditorEditStyle::DropDown;
		}

		bool AzimuthAngleEditor::IsDropDownResizable::get()
		{
			return true;
		}
	}
}
