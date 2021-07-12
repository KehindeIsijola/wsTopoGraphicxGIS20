#include "TaggedLineSegment.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Simplify
			{

				TaggedLineSegment::TaggedLineSegment(Coordinate ^p0, Coordinate ^p1, IGeometry ^parent, int index) : LineSegment(p0, p1)
				{
					this->parent = parent;
					this->index = index;
				}

				TaggedLineSegment::TaggedLineSegment(Coordinate ^p0, Coordinate ^p1) : TaggedLineSegment(p0, p1, nullptr, -1)
				{
				}

				IGeometry ^TaggedLineSegment::Parent::get()
				{
					return parent;
				}

				int TaggedLineSegment::Index::get()
				{
					return index;
				}
			}
		}
	}
}
