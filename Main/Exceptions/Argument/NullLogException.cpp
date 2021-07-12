#include "NullLogException.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS::Components;
namespace TopoGraphicxGIS
{
	namespace Main
	{

		NullLogException::NullLogException()
		{
		}

		NullLogException::NullLogException(String ^parameterName) : ArgumentNullException(ExceptionMessages::Argument_Null_S->Replace("%S", parameterName))
		{
			Log();
		}

		void NullLogException::Log()
		{
			LogManager::DefaultLogManager::Exception(this);
		}
	}
}
