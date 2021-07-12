#include "NonNumericLogException.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Components;
namespace TopoGraphicxGIS
{
	namespace Main
	{

		NonNumericLogException::NonNumericLogException(String ^invalidVariable) : InvalidOperationException(ExceptionMessages::NotNumeric_S->Replace("%S", invalidVariable))
		{
			Log();
		}

		void NonNumericLogException::Log()
		{
			LogManager::DefaultLogManager::Exception(this);
		}
	}
}
