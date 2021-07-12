#include "PointSymbolizerEditor.h"
#include "../Symbology/DetailedPointSymbolDialog.h"

using namespace System;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Drawing;
using namespace System::Drawing::Design;
using namespace System::Windows::Forms::Design;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		PointSymbolizerEditor::PointSymbolizerEditor()
		{

		}

		Object ^PointSymbolizerEditor::EditValue(System::ComponentModel::ITypeDescriptorContext ^context, IServiceProvider ^provider, Object ^value)
		{
			_original = dynamic_cast<IPointSymbolizer^>(value);
			if (_original == nullptr)
			{
				return value;
			}
			_copy = _original->Copy();
			IWindowsFormsEditorService ^dialogProvider = safe_cast<IWindowsFormsEditorService^>(provider->GetService(IWindowsFormsEditorService::typeid));
			DetailedPointSymbolDialog ^dialog = gcnew DetailedPointSymbolDialog(_copy);
			dialog->ChangesApplied += gcnew System::EventHandler(this, &PointSymbolizerEditor::dialog_ChangesApplied);
			if (dialogProvider->ShowDialog(dialog) != DialogResult::OK)
			{
				return value;
			}
			_original->CopyProperties(_copy);
			return value;
		}

		void PointSymbolizerEditor::dialog_ChangesApplied(Object ^sender, EventArgs ^e)
		{
			_original->CopyProperties(_copy);
		}

		UITypeEditorEditStyle PointSymbolizerEditor::GetEditStyle(System::ComponentModel::ITypeDescriptorContext ^context)
		{
			return UITypeEditorEditStyle::Modal;
		}
	}
}
