#include "InsufficientDimensionsException.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{

		InsufficientDimensionsException::InsufficientDimensionsException() : ArgumentException(MessageStrings::InsufficientDimensions_S->Replace("%S","at least one argument"))
		{

		}

		InsufficientDimensionsException::InsufficientDimensionsException(String ^argumentName) : ArgumentException(MessageStrings::InsufficientDimensions_S->Replace("%S",argumentName))
		{
		}
	}
}
