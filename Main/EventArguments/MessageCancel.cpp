#include "MessageCancel.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Text;
using namespace System::Windows::Forms;
using namespace System::Drawing;
namespace TopoGraphicxGIS
{
	namespace Main
	{

		MessageCancel::MessageCancel(String ^message)
		{
			_cancel = false;
			_message = message;
		}

		bool MessageCancel::Cancel::get()
		{
			return _cancel;
		}

		void MessageCancel::Cancel::set(bool value)
		{
			_cancel = value;
		}

		String ^MessageCancel::Message::get()
		{
			return _message;
		}

		void MessageCancel::Message::set(String ^value)
		{
			_message = value;
		}
	}
}
