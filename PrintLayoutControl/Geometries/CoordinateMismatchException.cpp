#include "CoordinateMismatchException.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{

		CoordinateMismatchException::CoordinateMismatchException() : ArgumentException(MessageStrings::CoordinateMismatchException)
		{

		}
	}
}
