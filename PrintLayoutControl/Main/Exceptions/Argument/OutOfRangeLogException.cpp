#include "OutOfRangeLogException.h"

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

		OutOfRangeLogException::OutOfRangeLogException()
		{
		}

		OutOfRangeLogException::OutOfRangeLogException(String ^parameterName) : ArgumentOutOfRangeException(ExceptionMessages::Argument_OutOfRange_S->Replace("%S", parameterName))
		{
			Log();
		}

		void OutOfRangeLogException::Log()
		{
			LogManager::DefaultLogManager::Exception(this);
		}
	}
}
