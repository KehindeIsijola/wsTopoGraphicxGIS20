#include "PolygonSchemePropertyGridEditor.h"
#include "../CollectionPropertyGrid.h"

using namespace MapWindow;
using namespace MapWindow::Main;
using namespace MapWindow::Data;
using namespace MapWindow::Drawing;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Forms
	{

		std::any PolygonSchemePropertyGridEditor::EditValue(System::ComponentModel::ITypeDescriptorContext *context, IServiceProvider *provider, std::any value)
		{
			_context = context;
			_original = dynamic_cast<IPolygonScheme*>(value);
			_editCopy = _original->Copy();


			IWindowsFormsEditorService *dialogProvider = static_cast<IWindowsFormsEditorService*>(provider->GetService(IWindowsFormsEditorService::typeid));
			NamedList<IPolygonCategory*> *cats = new NamedList<IPolygonCategory*>(_editCopy->Categories, L"Category");
			CollectionPropertyGrid *frm = new CollectionPropertyGrid(cats);
			frm->ChangesApplied->addListener(L"frm_ChangesApplied", [&] (std::any sender, System::EventArgs e) {frm_ChangesApplied(sender, e);});
			frm->AddItemClicked->addListener(L"frm_AddItemClicked", [&] (std::any sender, System::EventArgs e) {frm_AddItemClicked(sender, e);});
			dialogProvider->ShowDialog(frm);
			return _original; // don't bother swapping out the edit copy, just store copies of the categories when changes are applied.
		}

		void PolygonSchemePropertyGridEditor::frm_AddItemClicked(std::any sender, EventArgs *e)
		{
			PolygonCategory tempVar();
			_editCopy->Categories->Add(&tempVar);
		}

		void PolygonSchemePropertyGridEditor::frm_ChangesApplied(std::any sender, EventArgs *e)
		{
			// the scheme is a reference copy to the original layer.  This way,
			// applying the scheme here should also update the map.
			_original->CopyProperties(_editCopy);
		}

		UITypeEditorEditStyle *PolygonSchemePropertyGridEditor::GetEditStyle(System::ComponentModel::ITypeDescriptorContext *context)
		{

			return UITypeEditorEditStyle::Modal;
		}
	}
}
