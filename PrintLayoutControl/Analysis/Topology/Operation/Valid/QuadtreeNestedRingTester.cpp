using namespace System;

#include "QuadtreeNestedRingTester.h"
#include "IsValidOp.h"

using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace MapWindow::Analysis::Topology::Algorithm;
using namespace MapWindow::Geometries;
using namespace MapWindow::GeometriesGraph;
using namespace MapWindow::Analysis::Topology::Index::Quadtree;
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

					QuadtreeNestedRingTester::QuadtreeNestedRingTester(GeometryGraph ^graph)
					{
						_graph = graph;
					}

					Coordinate ^QuadtreeNestedRingTester::NestedPoint::get()
					{
						return _nestedPt;
					}

					void QuadtreeNestedRingTester::Add(LinearRing ^ring)
					{
						_rings->Add(ring);
						_totalEnv->ExpandToInclude(ring->EnvelopeInternal);
					}

					bool QuadtreeNestedRingTester::IsNonNested()
					{
						BuildQuadtree();

						for (int i = 0; i < _rings->Count; i++)
						{
							LinearRing ^innerRing = safe_cast<LinearRing^>(_rings[i]);
							IList<Coordinate^> ^innerRingPts = innerRing->Coordinates;

							IList ^results = _quadtree->Query(innerRing->EnvelopeInternal);
							for (int j = 0; j < results->Count; j++)
							{
								LinearRing ^searchRing = safe_cast<LinearRing^>(results[j]);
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

					void QuadtreeNestedRingTester::BuildQuadtree()
					{
						_quadtree = gcnew Quadtree();

						for (int i = 0; i < _rings->Count; i++)
						{
							LinearRing ^ring = safe_cast<LinearRing^>(_rings[i]);
							IEnvelope ^env = ring->EnvelopeInternal;
							_quadtree->Insert(env, ring);
						}
					}
				}
			}
		}
	}
}
