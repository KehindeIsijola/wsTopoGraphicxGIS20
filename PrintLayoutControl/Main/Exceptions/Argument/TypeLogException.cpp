#include "TypeLogException.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Components;
namespace TopoGraphicxGIS
{
	namespace Main
	{

		TypeLogException::TypeLogException()
		{

		}

		TypeLogException::TypeLogException(String ^invalidItem) : ArgumentException(ExceptionMessages::Argument_IncorrectType_S->Replace("%S", invalidItem))
		{

			Log();
		}

		TypeLogException::TypeLogException(String ^invalidItem, String ^forItem) : ArgumentException(ExceptionMessages::Argument_IncorrectType_S1_for_S2->Replace("%S1", invalidItem)->Replace("%S2", invalidItem))
		{
			Log();
		}

		void TypeLogException::Log()
		{
			LogManager::DefaultLogManager::Exception(this);
		}
	}
}
