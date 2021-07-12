#include "PropertyGridEditor.h"
#include "../PropertyDialog.h"

using namespace MapWindow;
using namespace MapWindow::Main;
using namespace MapWindow::Data;
using namespace MapWindow::Drawing;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Forms
	{

		std::any PropertyGridEditor::EditValue(System::ComponentModel::ITypeDescriptorContext *context, IServiceProvider *provider, std::any value)
		{
			std::any _backup;
			ICloneable *parent = dynamic_cast<ICloneable*>(value);
			if (parent != nullptr)
			{
				_backup = parent->Clone();
			}
			else
			{
				_backup = value;
			}

			IWindowsFormsEditorService *dialogProvider = static_cast<IWindowsFormsEditorService*>(provider->GetService(IWindowsFormsEditorService::typeid));
			PropertyDialog *frm = new PropertyDialog(dialogProvider);
			frm->getPropertyGrid()->SelectedObject = value;
			if (dialogProvider->ShowDialog(frm) == System::Windows::Forms::DialogResult::OK)
			{
				return value;
			}
			else
			{
				return _backup;
			}

		}

		UITypeEditorEditStyle *PropertyGridEditor::GetEditStyle(System::ComponentModel::ITypeDescriptorContext *context)
		{

			return UITypeEditorEditStyle::Modal;
		}
	}
}
