#include "LineSchemePropertyGridEditor.h"
#include "../CollectionPropertyGrid.h"

using namespace System;
using namespace System::Drawing::Design;
using namespace System::Windows::Forms::Design;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		Object ^LineSchemePropertyGridEditor::EditValue(System::ComponentModel::ITypeDescriptorContext ^context, IServiceProvider ^provider, Object ^value)
		{
			_original = dynamic_cast<ILineScheme^>(value);
			_editCopy = _original->Copy();

			IWindowsFormsEditorService ^dialogProvider = safe_cast<IWindowsFormsEditorService^>(provider->GetService(IWindowsFormsEditorService::typeid));
			NamedList<ILineCategory^> ^cats = gcnew NamedList<ILineCategory^>(_editCopy->Categories, "Category");
			CollectionPropertyGrid ^frm = gcnew CollectionPropertyGrid(cats);
			frm->ChangesApplied += gcnew System::EventHandler(this, &LineSchemePropertyGridEditor::frm_ChangesApplied);
			frm->AddItemClicked += gcnew System::EventHandler(this, &LineSchemePropertyGridEditor::frm_AddItemClicked);
			dialogProvider->ShowDialog(frm);
			return _original; // don't bother swapping out the edit copy, just store copies of the categories when changes are applied.
		}

		void LineSchemePropertyGridEditor::frm_AddItemClicked(Object ^sender, EventArgs ^e)
		{
			_editCopy->Categories->Add(gcnew LineCategory());
		}

		void LineSchemePropertyGridEditor::frm_ChangesApplied(Object ^sender, EventArgs ^e)
		{
			_original->Categories = _editCopy->Categories->Copy();
		}

		UITypeEditorEditStyle LineSchemePropertyGridEditor::GetEditStyle(System::ComponentModel::ITypeDescriptorContext ^context)
		{

			return UITypeEditorEditStyle::Modal;
		}
	}
}
