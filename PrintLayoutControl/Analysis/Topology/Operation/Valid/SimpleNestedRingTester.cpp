using namespace System;

#include "SimpleNestedRingTester.h"
#include "IsValidOp.h"

using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace MapWindow::Geometries;
using namespace MapWindow::GeometriesGraph;
using namespace MapWindow::Analysis::Topology::Algorithm;
using namespace MapWindow::Analysis::Topology::Utilities;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Valid
				{

					SimpleNestedRingTester::SimpleNestedRingTester(GeometryGraph ^graph)
					{
						_graph = graph;
					}

					void SimpleNestedRingTester::Add(LinearRing ^ring)
					{
						_rings->Add(ring);
					}

					Coordinate ^SimpleNestedRingTester::NestedPoint::get()
					{
						return _nestedPt;
					}

					bool SimpleNestedRingTester::IsNonNested()
					{
						for (int i = 0; i < _rings->Count; i++)
						{
							LinearRing ^innerRing = safe_cast<LinearRing^>(_rings[i]);
							IList<Coordinate^> ^innerRingPts = innerRing->Coordinates;

							for (int j = 0; j < _rings->Count; j++)
							{
								LinearRing ^searchRing = safe_cast<LinearRing^>(_rings[j]);
								IList<Coordinate^> ^searchRingPts = searchRing->Coordinates;

								if (innerRing == searchRing)
								{
									continue;
								}

								if (!innerRing->EnvelopeInternal.Intersects(searchRing->EnvelopeInternal))
								{
									continue;
								}

								Coordinate ^innerRingPt = IsValidOp::FindPointNotNode(innerRingPts, searchRing, _graph);
								Assert::IsTrue(innerRingPt != nullptr, "Unable to find a ring point not a node of the search ring");

								bool isInside = CGAlgorithms::IsPointInRing(innerRingPt, searchRingPts);
								if (isInside)
								{
									_nestedPt = innerRingPt;
									return false;
								}
							}
						}
						return true;
					}
				}
			}
		}
	}
}
