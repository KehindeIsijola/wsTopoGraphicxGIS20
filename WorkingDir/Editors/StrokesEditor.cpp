#include "StrokesEditor.h"
#include "../Symbology/DetailedLineSymbolDialog.h"

using namespace MapWindow;
using namespace MapWindow::Main;
using namespace MapWindow::Data;
using namespace MapWindow::Drawing;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Forms
	{

		StrokesEditor::StrokesEditor()
		{

		}

		std::any StrokesEditor::EditValue(System::ComponentModel::ITypeDescriptorContext *context, IServiceProvider *provider, std::any value)
		{
			original = dynamic_cast<ILineSymbolizer*>(context->Instance);
			IWindowsFormsEditorService *dialogProvider = static_cast<IWindowsFormsEditorService*>(provider->GetService(IWindowsFormsEditorService::typeid));
			editCopy = original->Copy();
			DetailedLineSymbolDialog *dialog = new DetailedLineSymbolDialog(editCopy);
			dialog->ChangesApplied->addListener(L"dialog_ChangesApplied", [&] (std::any sender, System::EventArgs e) {dialog_ChangesApplied(sender, e);});
			if (dialogProvider->ShowDialog(dialog) != System::Windows::Forms::DialogResult::OK)
			{
				return original->Strokes;
			}
			else
			{
				return editCopy->Strokes;
			}
		}

		void StrokesEditor::dialog_ChangesApplied(std::any sender, EventArgs *e)
		{
			original->CopyProperties(editCopy);
		}

		UITypeEditorEditStyle *StrokesEditor::GetEditStyle(System::ComponentModel::ITypeDescriptorContext *context)
		{
			return UITypeEditorEditStyle::Modal;
		}
	}
}
