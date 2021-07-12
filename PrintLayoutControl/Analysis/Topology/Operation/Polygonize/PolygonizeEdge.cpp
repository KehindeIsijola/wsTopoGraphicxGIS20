#include "PolygonizeEdge.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace MapWindow::Geometries;
using namespace MapWindow::Analysis::Topology::Planargraph;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Polygonize
				{

					PolygonizeEdge::PolygonizeEdge(LineString ^line)
					{
						this->line = line;
					}

					LineString ^PolygonizeEdge::Line::get()
					{
						return line;
					}
				}
			}
		}
	}
}
