#include "LineSymbolizerEditor.h"
#include "../Symbology/DetailedLineSymbolDialog.h"

using namespace System;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Drawing;
using namespace System::Drawing::Design;
using namespace System::Windows::Forms::Design;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		LineSymbolizerEditor::LineSymbolizerEditor()
		{

		}

		Object ^LineSymbolizerEditor::EditValue(System::ComponentModel::ITypeDescriptorContext ^context, IServiceProvider ^provider, Object ^value)
		{
			_original = dynamic_cast<ILineSymbolizer^>(value);
			if (_original == nullptr)
			{
				return value;
			}
			_copy = _original->Copy();
			IWindowsFormsEditorService ^dialogProvider = safe_cast<IWindowsFormsEditorService^>(provider->GetService(IWindowsFormsEditorService::typeid));
			DetailedLineSymbolDialog ^dialog = gcnew DetailedLineSymbolDialog(_copy);
			dialog->ChangesApplied += gcnew System::EventHandler(this, &LineSymbolizerEditor::dialog_ChangesApplied);
			if (dialogProvider->ShowDialog(dialog) != DialogResult::OK)
			{
				return _original;
			}
			_original->CopyProperties(_copy);
			return value;
		}

		void LineSymbolizerEditor::dialog_ChangesApplied(Object ^sender, EventArgs ^e)
		{
			_original->CopyProperties(_copy);
		}

		UITypeEditorEditStyle LineSymbolizerEditor::GetEditStyle(System::ComponentModel::ITypeDescriptorContext ^context)
		{
			return UITypeEditorEditStyle::Modal;
		}
	}
}
