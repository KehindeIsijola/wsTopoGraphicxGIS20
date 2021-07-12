#include "PolygonSymbolizerEditor.h"
#include "../Symbology/DetailedPolygonSymbolDialog.h"

using namespace System;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Drawing;
using namespace System::Drawing::Design;
using namespace System::Windows::Forms::Design;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		PolygonSymbolizerEditor::PolygonSymbolizerEditor()
		{

		}

		Object ^PolygonSymbolizerEditor::EditValue(System::ComponentModel::ITypeDescriptorContext ^context, IServiceProvider ^provider, Object ^value)
		{
			_original = dynamic_cast<IPolygonSymbolizer^>(value);
			if (_original == nullptr)
			{
				return value;
			}
			_copy = _original->Copy();
			IWindowsFormsEditorService ^dialogProvider = safe_cast<IWindowsFormsEditorService^>(provider->GetService(IWindowsFormsEditorService::typeid));
			DetailedPolygonSymbolDialog ^dialog = gcnew DetailedPolygonSymbolDialog(_copy);
			dialog->ChangesApplied += gcnew System::EventHandler(this, &PolygonSymbolizerEditor::dialog_ChangesApplied);
			if (dialogProvider->ShowDialog(dialog) != DialogResult::OK)
			{
				return _original;
			}
			_original->CopyProperties(_copy);
			return value;
		}

		void PolygonSymbolizerEditor::dialog_ChangesApplied(Object ^sender, EventArgs ^e)
		{
			_original->CopyProperties(_copy);
		}

		UITypeEditorEditStyle PolygonSymbolizerEditor::GetEditStyle(System::ComponentModel::ITypeDescriptorContext ^context)
		{
			return UITypeEditorEditStyle::Modal;
		}
	}
}
