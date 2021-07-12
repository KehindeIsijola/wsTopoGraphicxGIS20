#include "AzimuthAngleEditor.h"

using namespace MapWindow::Components;
using namespace MapWindow::Drawing;
namespace MapWindow
{
	namespace Forms
	{

		AzimuthAngleEditor::AzimuthAngleEditor()
		{

		}

		std::any AzimuthAngleEditor::EditValue(ITypeDescriptorContext *context, IServiceProvider *provider, std::any value)
		{
			_dialogProvider = dynamic_cast<IWindowsFormsEditorService*>(provider->GetService(IWindowsFormsEditorService::typeid));
			AngleControl *ac = new AngleControl();
			ac->StartAngle = 90;
			ac->Clockwise = true;
			ac->Angle = static_cast<int>(value);
			ac->AngleChosen += new EventHandler(ac_AngleChosen);
			_dialogProvider->DropDownControl(dynamic_cast<System::Windows::Forms::Control*>(ac));
			return static_cast<std::any>(static_cast<double>(ac->Angle));
		}

		void AzimuthAngleEditor::ac_AngleChosen(std::any sender, EventArgs *e)
		{
			_dialogProvider->CloseDropDown();
		}

		UITypeEditorEditStyle *AzimuthAngleEditor::GetEditStyle(ITypeDescriptorContext *context)
		{
			return UITypeEditorEditStyle::DropDown;
		}

		bool AzimuthAngleEditor::getIsDropDownResizable() const
		{
			return true;
		}
	}
}
