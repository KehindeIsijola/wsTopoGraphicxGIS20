#include "ReadOnlyException.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Main
	{

		ReadOnlyException::ReadOnlyException() : ApplicationException(MessageStrings::ReadOnlyList)
		{

		}

		ReadOnlyException::ReadOnlyException(String ^message) : ApplicationException(message)
		{

		}
	}
}
