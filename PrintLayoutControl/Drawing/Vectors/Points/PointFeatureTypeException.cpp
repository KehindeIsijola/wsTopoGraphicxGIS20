#include "PointFeatureTypeException.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		PointFeatureTypeException::PointFeatureTypeException() : ArgumentException(MessageStrings::PointFeatureTypeException)
		{

		}

		PointFeatureTypeException::PointFeatureTypeException(String ^message) : ArgumentException(message)
		{
		}
	}
}
