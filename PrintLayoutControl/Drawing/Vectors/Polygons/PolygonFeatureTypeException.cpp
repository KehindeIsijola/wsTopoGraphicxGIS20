#include "PolygonFeatureTypeException.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		PolygonFeatureTypeException::PolygonFeatureTypeException() : ArgumentException(MessageStrings::PointFeatureTypeException)
		{

		}

		PolygonFeatureTypeException::PolygonFeatureTypeException(String ^message) : ArgumentException(message)
		{

		}
	}
}
