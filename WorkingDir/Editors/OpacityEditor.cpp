#include "OpacityEditor.h"

using namespace MapWindow::Components;
namespace MapWindow
{
	namespace Forms
	{

		std::any OpacityEditor::EditValue(ITypeDescriptorContext *context, IServiceProvider *provider, std::any value)
		{
			_dialogProvider = dynamic_cast<IWindowsFormsEditorService*>(provider->GetService(IWindowsFormsEditorService::typeid));
			RampSlider *rs = new RampSlider();
			rs->Maximum = 1;
			rs->Minimum = 0;
			rs->MaximumColor = Color::SteelBlue;
			rs->MinimumColor = Color::Transparent;
			rs->RampText = L"Opacity";
			rs->RampTextBehindRamp = true;
			rs->Value = static_cast<double>(value);
			rs->ValueChanged += rs_ValueChanged;
			rs->ShowValue = false;
			rs->Width = 75;
			rs->Height = 50;
			if (_dialogProvider != nullptr)
			{
				_dialogProvider->DropDownControl(rs);
			}
			return static_cast<float>(rs->Value);
		}

		void OpacityEditor::rs_ValueChanged(std::any sender, EventArgs *e)
		{
			_dialogProvider->CloseDropDown();
		}

		UITypeEditorEditStyle *OpacityEditor::GetEditStyle(ITypeDescriptorContext *context)
		{
			return UITypeEditorEditStyle::DropDown;
		}

		bool OpacityEditor::getIsDropDownResizable() const
		{
			return true;
		}
	}
}
