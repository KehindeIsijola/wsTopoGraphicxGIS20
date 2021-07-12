#include "PartRange.h"
#include "HoleRange.h"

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
	namespace Data
	{

		PartRange::PartRange(array<array<double>^> ^allVertices, int startIndex) : VertexRange(allVertices, startIndex)
		{

		}
	}
}
