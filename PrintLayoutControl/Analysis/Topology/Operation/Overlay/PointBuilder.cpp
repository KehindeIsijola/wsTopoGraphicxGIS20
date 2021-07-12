#include "PointBuilder.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace MapWindow::GeometriesGraph;
using namespace MapWindow::Analysis::Topology::Algorithm;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Overlay
				{

					PointBuilder::PointBuilder(OverlayOp ^op, IGeometryFactory ^geometryFactory, PointLocator ^ptLocator)
					{
						this->op = op;
						this->geometryFactory = geometryFactory;
						this->ptLocator = ptLocator;
					}

					IList ^PointBuilder::Build(SpatialFunctions opCode)
					{
						IList ^nodeList = CollectNodes(opCode);
						IList ^resultPointList = SimplifyPoints(nodeList);
						return resultPointList;
					}

					IList ^PointBuilder::CollectNodes(SpatialFunctions opCode)
					{
						IList ^resultNodeList = gcnew ArrayList();
						// add nodes from edge intersections which have not already been included in the result
						IEnumerator ^nodeit = op->Graph->Nodes->GetEnumerator();
						while (nodeit->MoveNext())
						{
							Node ^n = safe_cast<Node^>(nodeit->Current);
							if (!n->IsInResult)
							{
								Label ^label = n->Label;
								if (OverlayOp::IsResultOfOp(label, opCode))
								{
									resultNodeList->Add(n);
								}
							}
						}
						return resultNodeList;
					}

					IList ^PointBuilder::SimplifyPoints(IList ^resultNodeList)
					{
						IList ^nonCoveredPointList = gcnew ArrayList();
						IEnumerator ^it = resultNodeList->GetEnumerator();
						while (it->MoveNext())
						{
							Node ^n = safe_cast<Node^>(it->Current);
							Coordinate ^coord = n->Coordinate;
							if (!op->IsCoveredByLA(coord))
							{
								IPoint ^pt = geometryFactory->CreatePoint(coord);
								nonCoveredPointList->Add(pt);
							}
						}
						return nonCoveredPointList;
					}
				}
			}
		}
	}
}
