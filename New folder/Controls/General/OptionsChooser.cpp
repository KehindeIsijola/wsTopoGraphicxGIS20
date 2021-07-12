#include "OptionsChooser.h"
#include "MapWindow.Controls.OptionsChooser.h"

namespace MapWindow
{
	namespace Controls
	{

		int Dialogs::ChooseOptions(ArrayList *list, int selectedIndex, const std::wstring &message, const std::wstring &caption)
		{
			if (list->Count == 0)
			{
				throw std::runtime_error("List of options must not be empty");
			}

			OptionsChooser *form = new OptionsChooser();
			form->Text = caption;
			form->getLabel()->Text = message;
			form->getListBox()->DataSource = list;
			if (selectedIndex > 0 && selectedIndex < form->getListBox()->Items->Count)
			{
				form->getListBox()->SelectedIndex = selectedIndex;
			}

			int index = (form->ShowDialog() == DialogResult::OK) ? form->getListBox()->SelectedIndex : -1;
			delete form;
			return index;
		}
	}
}
