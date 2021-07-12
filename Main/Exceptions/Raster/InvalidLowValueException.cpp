#include "InvalidLowValueException.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS::Components;
namespace TopoGraphicxGIS
{
	namespace Main
	{

		InvalidLowValueException::InvalidLowValueException() : InvalidOperationException(ExceptionMessages::Raster_InvalidLowValue)
		{
			Log();
		}

		void InvalidLowValueException::Log()
		{
			LogManager::DefaultLogManager::Exception(this);
		}
	}
}
