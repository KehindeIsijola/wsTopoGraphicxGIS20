#include "ShapeRange.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{

	ShapeRange::ShapeRange(array<array<double>^> ^allVertices, int startIndex) : VertexRange(allVertices, startIndex)
	{

	}
}
