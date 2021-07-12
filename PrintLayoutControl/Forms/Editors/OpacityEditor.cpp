#include "OpacityEditor.h"

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Design;
using namespace System::ComponentModel;
using namespace TopoGraphicxGIS::Components;
using namespace System::Windows::Forms::Design;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		Object ^OpacityEditor::EditValue(ITypeDescriptorContext ^context, IServiceProvider ^provider, Object ^value)
		{
			_dialogProvider = dynamic_cast<IWindowsFormsEditorService^>(provider->GetService(IWindowsFormsEditorService::typeid));
			RampSlider ^rs = gcnew RampSlider();
			rs->Maximum = 1;
			rs->Minimum = 0;
			rs->MaximumColor = Color::SteelBlue;
			rs->MinimumColor = Color::Transparent;
			rs->RampText = "Opacity";
			rs->RampTextBehindRamp = true;
			rs->Value = Convert::ToDouble(value);
			rs->ValueChanged += rs_ValueChanged;
			rs->ShowValue = false;
			rs->Width = 75;
			rs->Height = 50;
			if (_dialogProvider != nullptr)
			{
				_dialogProvider->DropDownControl(rs);
			}
			return safe_cast<float>(rs->Value);
		}

		void OpacityEditor::rs_ValueChanged(Object ^sender, EventArgs ^e)
		{
			_dialogProvider->CloseDropDown();
		}

		UITypeEditorEditStyle OpacityEditor::GetEditStyle(ITypeDescriptorContext ^context)
		{
			return UITypeEditorEditStyle::DropDown;
		}

		bool OpacityEditor::IsDropDownResizable::get()
		{
			return true;
		}
	}
}
