#include "CharacterCodeEditor.h"

using namespace MapWindow::Components;
using namespace MapWindow::Drawing;
namespace MapWindow
{
	namespace Forms
	{

		CharacterCodeEditor::CharacterCodeEditor()
		{

		}

		std::any CharacterCodeEditor::EditValue(ITypeDescriptorContext *context, IServiceProvider *provider, std::any value)
		{
			ICharacterSymbol *symbol = dynamic_cast<ICharacterSymbol*>(context->Instance);
			IWindowsFormsEditorService *dialogProvider;
			dialogProvider = dynamic_cast<IWindowsFormsEditorService*>(provider->GetService(IWindowsFormsEditorService::typeid));
			CharacterControl *cc = new CharacterControl(dialogProvider, symbol);
			dialogProvider->DropDownControl(cc);
			return cc->SelectedChar;
		}

		UITypeEditorEditStyle *CharacterCodeEditor::GetEditStyle(ITypeDescriptorContext *context)
		{
			return UITypeEditorEditStyle::DropDown;
		}

		bool CharacterCodeEditor::getIsDropDownResizable() const
		{
			return true;
		}
	}
}
