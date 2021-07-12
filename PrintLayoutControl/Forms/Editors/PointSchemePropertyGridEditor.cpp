#include "PointSchemePropertyGridEditor.h"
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

		Object ^PointSchemePropertyGridEditor::EditValue(System::ComponentModel::ITypeDescriptorContext ^context, IServiceProvider ^provider, Object ^value)
		{
			_original = dynamic_cast<IPointScheme^>(value);
			_editCopy = _original->Copy();
			IWindowsFormsEditorService ^dialogProvider = safe_cast<IWindowsFormsEditorService^>(provider->GetService(IWindowsFormsEditorService::typeid));
			NamedList<IPointCategory^> ^cats = gcnew NamedList<IPointCategory^>(_editCopy->Categories, "Category");
			CollectionPropertyGrid ^frm = gcnew CollectionPropertyGrid(cats);
			frm->ChangesApplied += gcnew System::EventHandler(this, &PointSchemePropertyGridEditor::frm_ChangesApplied);
			frm->AddItemClicked += gcnew System::EventHandler(this, &PointSchemePropertyGridEditor::frm_AddItemClicked);
			dialogProvider->ShowDialog(frm);
			return _original; // don't bother swapping out the edit copy, just store copies of the categories when changes are applied.
		}

		void PointSchemePropertyGridEditor::frm_AddItemClicked(Object ^sender, EventArgs ^e)
		{
			_editCopy->Categories->Add(gcnew PointCategory());
		}

		void PointSchemePropertyGridEditor::frm_ChangesApplied(Object ^sender, EventArgs ^e)
		{
			_original->Categories = _editCopy->Categories->Copy();
		}

		UITypeEditorEditStyle PointSchemePropertyGridEditor::GetEditStyle(System::ComponentModel::ITypeDescriptorContext ^context)
		{

			return UITypeEditorEditStyle::Modal;
		}
	}
}
