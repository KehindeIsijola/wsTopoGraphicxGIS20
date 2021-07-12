#include "LineSymbolizerEditor.h"
#include "../Symbology/DetailedLineSymbolDialog.h"

using namespace MapWindow::Drawing;
namespace MapWindow
{
	namespace Forms
	{

		LineSymbolizerEditor::LineSymbolizerEditor()
		{

		}

		std::any LineSymbolizerEditor::EditValue(System::ComponentModel::ITypeDescriptorContext *context, IServiceProvider *provider, std::any value)
		{
			_original = dynamic_cast<ILineSymbolizer*>(value);
			if (_original == nullptr)
			{
				return value;
			}
			_copy = _original->Copy();
			IWindowsFormsEditorService *dialogProvider = static_cast<IWindowsFormsEditorService*>(provider->GetService(IWindowsFormsEditorService::typeid));
			DetailedLineSymbolDialog *dialog = new DetailedLineSymbolDialog(_copy);
			dialog->ChangesApplied->addListener(L"dialog_ChangesApplied", [&] (std::any sender, System::EventArgs e) {dialog_ChangesApplied(sender, e);});
			if (dialogProvider->ShowDialog(dialog) != DialogResult::OK)
			{
				return _original;
			}
			_original->CopyProperties(_copy);
			return value;
		}

		void LineSymbolizerEditor::dialog_ChangesApplied(std::any sender, EventArgs *e)
		{
			_original->CopyProperties(_copy);
		}

		UITypeEditorEditStyle *LineSymbolizerEditor::GetEditStyle(System::ComponentModel::ITypeDescriptorContext *context)
		{
			return UITypeEditorEditStyle::Modal;
		}
	}
}
