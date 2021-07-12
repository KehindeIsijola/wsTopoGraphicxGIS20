#include "LineFeatureTypeException.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		LineFeatureTypeException::LineFeatureTypeException() : ArgumentException(MessageStrings::LineFeatureTypeException)
		{

		}

		LineFeatureTypeException::LineFeatureTypeException(String ^message) : ArgumentException(message)
		{

		}
	}
}
