#include "PolygonSchemePropertyGridEditor.h"
#include "../CollectionPropertyGrid.h"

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

		Object ^PolygonSchemePropertyGridEditor::EditValue(System::ComponentModel::ITypeDescriptorContext ^context, IServiceProvider ^provider, Object ^value)
		{
			_context = context;
			_original = dynamic_cast<IPolygonScheme^>(value);
			_editCopy = _original->Copy();


			IWindowsFormsEditorService ^dialogProvider = safe_cast<IWindowsFormsEditorService^>(provider->GetService(IWindowsFormsEditorService::typeid));
			NamedList<IPolygonCategory^> ^cats = gcnew NamedList<IPolygonCategory^>(_editCopy->Categories, "Category");
			CollectionPropertyGrid ^frm = gcnew CollectionPropertyGrid(cats);
			frm->ChangesApplied += gcnew System::EventHandler(this, &PolygonSchemePropertyGridEditor::frm_ChangesApplied);
			frm->AddItemClicked += gcnew System::EventHandler(this, &PolygonSchemePropertyGridEditor::frm_AddItemClicked);
			dialogProvider->ShowDialog(frm);
			return _original; // don't bother swapping out the edit copy, just store copies of the categories when changes are applied.
		}

		void PolygonSchemePropertyGridEditor::frm_AddItemClicked(Object ^sender, EventArgs ^e)
		{
			_editCopy->Categories->Add(gcnew PolygonCategory());
		}

		void PolygonSchemePropertyGridEditor::frm_ChangesApplied(Object ^sender, EventArgs ^e)
		{
			// the scheme is a reference copy to the original layer.  This way,
			// applying the scheme here should also update the map.
			_original->CopyProperties(_editCopy);
		}

		UITypeEditorEditStyle PolygonSchemePropertyGridEditor::GetEditStyle(System::ComponentModel::ITypeDescriptorContext ^context)
		{

			return UITypeEditorEditStyle::Modal;
		}
	}
}
