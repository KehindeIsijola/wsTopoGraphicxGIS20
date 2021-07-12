#include "EntityArgs.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Text;
using namespace System::Windows::Forms;
namespace TopoGraphicxGIS
{
	namespace Main
	{

		EntityArgs::EntityArgs(Object ^inEntity, MouseEventArgs ^inMouseArgs)
		{
			_entity = inEntity;
			_mouseArgs = inMouseArgs;
		}

		Object ^EntityArgs::Entity::get()
		{
			return _entity;
		}

		void EntityArgs::Entity::set(Object ^value)
		{
			_entity = value;
		}

		MouseEventArgs ^EntityArgs::MouseArgs::get()
		{
			return _mouseArgs;
		}

		void EntityArgs::MouseArgs::set(MouseEventArgs ^value)
		{
			_mouseArgs = value;
		}
	}
}
