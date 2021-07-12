#include "AngleEditor.h"

using namespace MapWindow::Components;
namespace MapWindow
{
	namespace Forms
	{

		AngleEditor::AngleEditor()
		{

		}

		std::any AngleEditor::EditValue(ITypeDescriptorContext *context, IServiceProvider *provider, std::any value)
		{
			_dialogProvider = dynamic_cast<IWindowsFormsEditorService*>(provider->GetService(IWindowsFormsEditorService::typeid));
			AngleControl *ac = new AngleControl();
			ac->Angle = static_cast<int>(value);
			ac->AngleChosen += new EventHandler(ac_AngleChosen);
			_dialogProvider->DropDownControl(dynamic_cast<System::Windows::Forms::Control*>(ac));
			return static_cast<std::any>(static_cast<double>(ac->Angle));
		}

		void AngleEditor::ac_AngleChosen(std::any sender, EventArgs *e)
		{
			_dialogProvider->CloseDropDown();
		}

		UITypeEditorEditStyle *AngleEditor::GetEditStyle(ITypeDescriptorContext *context)
		{
			return UITypeEditorEditStyle::DropDown;
		}

		bool AngleEditor::getIsDropDownResizable() const
		{
			return true;
		}
	}
}
