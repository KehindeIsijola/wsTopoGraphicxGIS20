#include "BoundingBox.h"

BoundingBox::BoundingBox(double minX, double maxX, double minY, double maxY)
{
	xMin = minX;
	yMin = minY;
	xMax = maxX;
	yMax = maxY;
}