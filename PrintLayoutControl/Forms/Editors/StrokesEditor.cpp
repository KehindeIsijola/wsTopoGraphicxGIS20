#include "StrokesEditor.h"
#include "../Symbology/DetailedLineSymbolDialog.h"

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

		StrokesEditor::StrokesEditor()
		{

		}

		Object ^StrokesEditor::EditValue(System::ComponentModel::ITypeDescriptorContext ^context, IServiceProvider ^provider, Object ^value)
		{
			original = dynamic_cast<ILineSymbolizer^>(context->Instance);
			IWindowsFormsEditorService ^dialogProvider = safe_cast<IWindowsFormsEditorService^>(provider->GetService(IWindowsFormsEditorService::typeid));
			editCopy = original->Copy();
			DetailedLineSymbolDialog ^dialog = gcnew DetailedLineSymbolDialog(editCopy);
			dialog->ChangesApplied += gcnew System::EventHandler(this, &StrokesEditor::dialog_ChangesApplied);
			if (dialogProvider->ShowDialog(dialog) != System::Windows::Forms::DialogResult::OK)
			{
				return original->Strokes;
			}
			else
			{
				return editCopy->Strokes;
			}
		}

		void StrokesEditor::dialog_ChangesApplied(Object ^sender, EventArgs ^e)
		{
			original->CopyProperties(editCopy);
		}

		UITypeEditorEditStyle StrokesEditor::GetEditStyle(System::ComponentModel::ITypeDescriptorContext ^context)
		{
			return UITypeEditorEditStyle::Modal;
		}
	}
}
