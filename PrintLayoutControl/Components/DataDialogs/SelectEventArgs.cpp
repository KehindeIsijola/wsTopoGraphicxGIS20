#include "SelectEventArgs.h"

using namespace System;
using namespace System::Windows::Forms;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		SelectEventArgs::SelectEventArgs(bool isSelected)
		{
			_isSelected = isSelected;
			_modifiers = System::Windows::Forms::Control::ModifierKeys;
		}

		bool SelectEventArgs::IsSelected::get()
		{
			return _isSelected;
		}

		void SelectEventArgs::IsSelected::set(bool value)
		{
			_isSelected = value;
		}

		Keys ^SelectEventArgs::Modifiers::get()
		{
			return _modifiers;
		}

		void SelectEventArgs::Modifiers::set(Keys ^value)
		{
			_modifiers = value;
		}
	}
}
