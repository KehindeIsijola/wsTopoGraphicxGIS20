#include "DynamicVisibilityEditor.h"

using namespace MapWindow::Components;
using namespace MapWindow::Drawing;
namespace MapWindow
{
	namespace Forms
	{

		DynamicVisibilityEditor::DynamicVisibilityEditor()
		{

		}

		std::any DynamicVisibilityEditor::EditValue(ITypeDescriptorContext *context, IServiceProvider *provider, std::any value)
		{
			_layer = dynamic_cast<ILayer*>(context->Instance);
			IWindowsFormsEditorService *dialogProvider;
			dialogProvider = dynamic_cast<IWindowsFormsEditorService*>(provider->GetService(IWindowsFormsEditorService::typeid));
			DynamicVisibilityControl *dvc = new DynamicVisibilityControl(dialogProvider, _layer);
			dialogProvider->DropDownControl(dvc);
			_layer->Invalidate();
			return dvc->UseDynamicVisibility;
		}

		UITypeEditorEditStyle *DynamicVisibilityEditor::GetEditStyle(ITypeDescriptorContext *context)
		{

			return UITypeEditorEditStyle::DropDown;
		}
	}
}
