#include "EdgeString.h"
#include "LineMergeDirectedEdge.h"
#include "LineMergeEdge.h"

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
			namespace Operation
			{
				namespace Linemerge
				{

					EdgeString::EdgeString(IGeometryFactory ^factory)
					{
						this->factory = factory;
					}

					void EdgeString::Add(LineMergeDirectedEdge ^directedEdge)
					{
						directedEdges->Add(directedEdge);
					}

					array<Coordinate^> ^EdgeString::Coordinates::get()
					{
						if (coordinates == nullptr)
						{
							int forwardDirectedEdges = 0;
							int reverseDirectedEdges = 0;
							CoordinateList ^coordinateList = gcnew CoordinateList();
							IEnumerator ^i = directedEdges->GetEnumerator();
							while (i->MoveNext())
							{
								LineMergeDirectedEdge ^directedEdge = safe_cast<LineMergeDirectedEdge^>(i->Current);
								if (directedEdge->EdgeDirection)
								{
									 forwardDirectedEdges++;
								}
								else
								{
									reverseDirectedEdges++;
								}
								coordinateList->Add((safe_cast<LineMergeEdge^>(directedEdge->Edge))->Line->Coordinates, false, directedEdge->EdgeDirection);
							}
							coordinates = coordinateList->ToCoordinateArray();
							if (reverseDirectedEdges > forwardDirectedEdges)
							{
								CoordinateArrays::Reverse(coordinates);
							}
						}
						return coordinates;
					}

					ILineString ^EdgeString::ToLineString()
					{
						return factory->CreateLineString(Coordinates);
					}
				}
			}
		}
	}
}
