#include "RelateNode.h"
#include "EdgeEndBundleStar.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace MapWindow::GeometriesGraph;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Relate
				{

					RelateNode::RelateNode(Coordinate ^coord, EdgeEndStar ^edges) : Node(coord, edges)
					{
					}

					void RelateNode::ComputeIM(IntersectionMatrix ^im)
					{
						im->SetAtLeastIfValid(Label->GetLocation(0), Label->GetLocation(1), Dimensions::Point);
					}

					void RelateNode::UpdateIMFromEdges(IntersectionMatrix ^im)
					{
						(safe_cast<EdgeEndBundleStar^>(Edges))->UpdateIM(im);
					}
				}
			}
		}
	}
}
