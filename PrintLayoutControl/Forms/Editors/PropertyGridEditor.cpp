#include "PropertyGridEditor.h"
#include "../PropertyDialog.h"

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
using namespace System::Windows::Forms::Design;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		Object ^PropertyGridEditor::EditValue(System::ComponentModel::ITypeDescriptorContext ^context, IServiceProvider ^provider, Object ^value)
		{
			Object ^_backup;
			ICloneable ^parent = dynamic_cast<ICloneable^>(value);
			if (parent != nullptr)
			{
				_backup = parent->Clone();
			}
			else
			{
				_backup = value;
			}

			IWindowsFormsEditorService ^dialogProvider = safe_cast<IWindowsFormsEditorService^>(provider->GetService(IWindowsFormsEditorService::typeid));
			PropertyDialog ^frm = gcnew PropertyDialog(dialogProvider);
			frm->PropertyGrid->SelectedObject = value;
			if (dialogProvider->ShowDialog(frm) == System::Windows::Forms::DialogResult::OK)
			{
				return value;
			}
			else
			{
				return _backup;
			}

		}

		UITypeEditorEditStyle PropertyGridEditor::GetEditStyle(System::ComponentModel::ITypeDescriptorContext ^context)
		{

			return UITypeEditorEditStyle::Modal;
		}
	}
}
