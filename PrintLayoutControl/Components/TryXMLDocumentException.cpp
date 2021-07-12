#include "TryXMLDocumentException.h"

using namespace System;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Components;
namespace TopoGraphicxGIS
{
	namespace Data
	{

		TryXMLDocumentException::TryXMLDocumentException(String ^exceptionText) : ApplicationException(exceptionText)
		{
			Log();
		}

		void TryXMLDocumentException::Log()
		{
			LogManager::DefaultLogManager->Exception(this);
		}
	}
}
