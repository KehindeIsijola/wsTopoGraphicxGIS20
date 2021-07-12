#include "RangeRequiredBivalueException.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS::Components;
namespace TopoGraphicxGIS
{
	namespace Main
	{

		RangeRequiredBivalueException::RangeRequiredBivalueException() : InvalidOperationException(ExceptionMessages::Raster_RangeRequiresBivalue)
		{

		}

		void RangeRequiredBivalueException::Log()
		{
			LogManager::DefaultLogManager::Exception(this);
		}
	}
}
