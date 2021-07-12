#include "DynamicVisibilityEditor.h"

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

		DynamicVisibilityEditor::DynamicVisibilityEditor()
		{

		}

		Object ^DynamicVisibilityEditor::EditValue(ITypeDescriptorContext ^context, IServiceProvider ^provider, Object ^value)
		{
			_layer = dynamic_cast<ILayer^>(context->Instance);
			IWindowsFormsEditorService ^dialogProvider;
			dialogProvider = dynamic_cast<IWindowsFormsEditorService^>(provider->GetService(IWindowsFormsEditorService::typeid));
			DynamicVisibilityControl ^dvc = gcnew DynamicVisibilityControl(dialogProvider, _layer);
			dialogProvider->DropDownControl(dvc);
			_layer->Invalidate();
			return dvc->UseDynamicVisibility;
		}

		UITypeEditorEditStyle DynamicVisibilityEditor::GetEditStyle(ITypeDescriptorContext ^context)
		{

			return UITypeEditorEditStyle::DropDown;
		}
	}
}
