#include "PolygonSymbolizerEditor.h"
#include "../Symbology/DetailedPolygonSymbolDialog.h"

using namespace MapWindow::Drawing;
namespace MapWindow
{
	namespace Forms
	{

		PolygonSymbolizerEditor::PolygonSymbolizerEditor()
		{

		}

		std::any PolygonSymbolizerEditor::EditValue(System::ComponentModel::ITypeDescriptorContext *context, IServiceProvider *provider, std::any value)
		{
			_original = dynamic_cast<IPolygonSymbolizer*>(value);
			if (_original == nullptr)
			{
				return value;
			}
			_copy = _original->Copy();
			IWindowsFormsEditorService *dialogProvider = static_cast<IWindowsFormsEditorService*>(provider->GetService(IWindowsFormsEditorService::typeid));
			DetailedPolygonSymbolDialog *dialog = new DetailedPolygonSymbolDialog(_copy);
			dialog->ChangesApplied->addListener(L"dialog_ChangesApplied", [&] (std::any sender, System::EventArgs e) {dialog_ChangesApplied(sender, e);});
			if (dialogProvider->ShowDialog(dialog) != DialogResult::OK)
			{
				return _original;
			}
			_original->CopyProperties(_copy);
			return value;
		}

		void PolygonSymbolizerEditor::dialog_ChangesApplied(std::any sender, EventArgs *e)
		{
			_original->CopyProperties(_copy);
		}

		UITypeEditorEditStyle *PolygonSymbolizerEditor::GetEditStyle(System::ComponentModel::ITypeDescriptorContext *context)
		{
			return UITypeEditorEditStyle::Modal;
		}
	}
}
