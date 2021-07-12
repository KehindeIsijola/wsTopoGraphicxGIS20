#include "PropertyDialogProvider.h"
#include "ChangedObjectEventArgs.h"

using namespace System;
using namespace TopoGraphicxGIS::Forms;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		void PropertyDialogProvider::ShowDialog(Object ^editCopy)
		{
			_frmDialog = gcnew PropertyDialog();
			_frmDialog->PropertyGrid->SelectedObject = editCopy;
			_frmDialog->ChangesApplied += frmDialog_ChangesApplied;
			_frmDialog->ShowDialog();
		}

		void PropertyDialogProvider::frmDialog_ChangesApplied(Object ^sender, EventArgs ^e)
		{
			OnChangesApplied(_frmDialog->PropertyGrid.SelectedObject);
		}

		Object ^PropertyDialogProvider::ChangeItem::get()
		{
			return _frmDialog->PropertyGrid.SelectedObject;
		}

		void PropertyDialogProvider::OnChangesApplied(Object ^changedItem)
		{
			ChangesApplied(this, gcnew ChangedObjectEventArgs(changedItem));
		}
	}
}
