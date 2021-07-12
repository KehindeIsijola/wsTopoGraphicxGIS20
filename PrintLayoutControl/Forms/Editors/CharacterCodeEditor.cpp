#include "CharacterCodeEditor.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing::Design;
using namespace System::Windows::Forms::Design;
using namespace TopoGraphicxGIS::Components;
using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		CharacterCodeEditor::CharacterCodeEditor()
		{

		}

		Object ^CharacterCodeEditor::EditValue(ITypeDescriptorContext ^context, IServiceProvider ^provider, Object ^value)
		{
			ICharacterSymbol ^symbol = dynamic_cast<ICharacterSymbol^>(context->Instance);
			IWindowsFormsEditorService ^dialogProvider;
			dialogProvider = dynamic_cast<IWindowsFormsEditorService^>(provider->GetService(IWindowsFormsEditorService::typeid));
			CharacterControl ^cc = gcnew CharacterControl(dialogProvider, symbol);
			dialogProvider->DropDownControl(cc);
			return cc->SelectedChar;
		}

		UITypeEditorEditStyle CharacterCodeEditor::GetEditStyle(ITypeDescriptorContext ^context)
		{
			return UITypeEditorEditStyle::DropDown;
		}

		bool CharacterCodeEditor::IsDropDownResizable::get()
		{
			return true;
		}
	}
}
