using namespace System;

#include "ImageProjection.h"

using namespace System::Drawing;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		ImageProjection::ImageProjection(IEnvelope ^inExtent, Rectangle ^inDestRectangle)
		{
			_extents = inExtent;
			_destRectangle = inDestRectangle;
		}

		Rectangle ^ImageProjection::ImageRectangle::get()
		{
			return _destRectangle;
		}

		IEnvelope ^ImageProjection::GeographicExtents::get()
		{
			return _extents;
		}
	}
}
