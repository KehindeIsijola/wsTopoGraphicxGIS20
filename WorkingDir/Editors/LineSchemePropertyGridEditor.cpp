#include "LineSchemePropertyGridEditor.h"
#include "../CollectionPropertyGrid.h"

using namespace MapWindow::Drawing;
using namespace MapWindow::Main;
namespace MapWindow
{
	namespace Forms
	{

		std::any LineSchemePropertyGridEditor::EditValue(System::ComponentModel::ITypeDescriptorContext *context, IServiceProvider *provider, std::any value)
		{
			_original = dynamic_cast<ILineScheme*>(value);
			_editCopy = _original->Copy();

			IWindowsFormsEditorService *dialogProvider = static_cast<IWindowsFormsEditorService*>(provider->GetService(IWindowsFormsEditorService::typeid));
			NamedList<ILineCategory*> *cats = new NamedList<ILineCategory*>(_editCopy->Categories, L"Category");
			CollectionPropertyGrid *frm = new CollectionPropertyGrid(cats);
			frm->ChangesApplied->addListener(L"frm_ChangesApplied", [&] (std::any sender, System::EventArgs e) {frm_ChangesApplied(sender, e);});
			frm->AddItemClicked->addListener(L"frm_AddItemClicked", [&] (std::any sender, System::EventArgs e) {frm_AddItemClicked(sender, e);});
			dialogProvider->ShowDialog(frm);
			return _original; // don't bother swapping out the edit copy, just store copies of the categories when changes are applied.
		}

		void LineSchemePropertyGridEditor::frm_AddItemClicked(std::any sender, EventArgs *e)
		{
			LineCategory tempVar();
			_editCopy->Categories->Add(&tempVar);
		}

		void LineSchemePropertyGridEditor::frm_ChangesApplied(std::any sender, EventArgs *e)
		{
			_original->Categories = _editCopy->Categories.Copy();
		}

		UITypeEditorEditStyle *LineSchemePropertyGridEditor::GetEditStyle(System::ComponentModel::ITypeDescriptorContext *context)
		{

			return UITypeEditorEditStyle::Modal;
		}
	}
}
