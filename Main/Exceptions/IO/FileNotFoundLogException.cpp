#include "FileNotFoundLogException.h"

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

		FileNotFoundLogException::FileNotFoundLogException()
		{

		}

		FileNotFoundLogException::FileNotFoundLogException(String ^filename) : System::IO::FileNotFoundException(ExceptionMessages::IO_FileNotFound_S->Replace("%S", filename))
		{
			Log();
		}

		void FileNotFoundLogException::Log()
		{
			LogManager::DefaultLogManager::Exception(this);
		}
	}
}
