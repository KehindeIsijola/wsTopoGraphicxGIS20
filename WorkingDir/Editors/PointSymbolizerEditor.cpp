#include "PointSymbolizerEditor.h"
#include "../Symbology/DetailedPointSymbolDialog.h"

using namespace MapWindow::Drawing;
namespace MapWindow
{
	namespace Forms
	{

		PointSymbolizerEditor::PointSymbolizerEditor()
		{

		}

		std::any PointSymbolizerEditor::EditValue(System::ComponentModel::ITypeDescriptorContext *context, IServiceProvider *provider, std::any value)
		{
			_original = dynamic_cast<IPointSymbolizer*>(value);
			if (_original == nullptr)
			{
				return value;
			}
			_copy = _original->Copy();
			IWindowsFormsEditorService *dialogProvider = static_cast<IWindowsFormsEditorService*>(provider->GetService(IWindowsFormsEditorService::typeid));
			DetailedPointSymbolDialog *dialog = new DetailedPointSymbolDialog(_copy);
			dialog->ChangesApplied->addListener(L"dialog_ChangesApplied", [&] (std::any sender, System::EventArgs e) {dialog_ChangesApplied(sender, e);});
			if (dialogProvider->ShowDialog(dialog) != DialogResult::OK)
			{
				return value;
			}
			_original->CopyProperties(_copy);
			return value;
		}

		void PointSymbolizerEditor::dialog_ChangesApplied(std::any sender, EventArgs *e)
		{
			_original->CopyProperties(_copy);
		}

		UITypeEditorEditStyle *PointSymbolizerEditor::GetEditStyle(System::ComponentModel::ITypeDescriptorContext *context)
		{
			return UITypeEditorEditStyle::Modal;
		}
	}
}
