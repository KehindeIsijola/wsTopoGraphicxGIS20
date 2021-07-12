using namespace System;

#include "SweeplineNestedRingTester.h"
#include "IsValidOp.h"

using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace MapWindow::Geometries;
using namespace MapWindow::GeometriesGraph;
using namespace MapWindow::Analysis::Topology::Algorithm;
using namespace MapWindow::Analysis::Topology::Index::Sweepline;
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

					SweeplineNestedRingTester::SweeplineNestedRingTester(GeometryGraph ^graph)
					{
						_graph = graph;
					}

					Coordinate ^SweeplineNestedRingTester::NestedPoint::get()
					{
						return _nestedPt;
					}

					void SweeplineNestedRingTester::Add(LinearRing ^ring)
					{
						_rings->Add(ring);
					}

					bool SweeplineNestedRingTester::IsNonNested()
					{
						BuildIndex();
						OverlapAction ^action = gcnew OverlapAction(this);
						_sweepLine->ComputeOverlaps(action);
						return action->IsNonNested;
					}

					void SweeplineNestedRingTester::BuildIndex()
					{
						_sweepLine = gcnew SweepLineIndex();
						for (int i = 0; i < _rings->Count; i++)
						{
							LinearRing ^ring = safe_cast<LinearRing^>(_rings[i]);
							IEnvelope ^env = ring->EnvelopeInternal;
							SweepLineInterval ^sweepInt = gcnew SweepLineInterval(env->Minimum.X, env->Maximum.X, ring);
							_sweepLine->Add(sweepInt);
						}
					}

					bool SweeplineNestedRingTester::IsInside(ILinearRing ^innerRing, ILinearRing ^searchRing)
					{
						IList<Coordinate^> ^innerRingPts = innerRing->Coordinates;
						IList<Coordinate^> ^searchRingPts = searchRing->Coordinates;
						if (!innerRing->EnvelopeInternal.Intersects(searchRing->EnvelopeInternal))
						{
							return false;
						}
						Coordinate ^innerRingPt = IsValidOp::FindPointNotNode(innerRingPts, searchRing, _graph);
						Assert::IsTrue(innerRingPt != nullptr, "Unable to find a ring point not a node of the search ring");
						bool isInside = CGAlgorithms::IsPointInRing(innerRingPt, searchRingPts);
						if (isInside)
						{
							_nestedPt = gcnew Coordinate(innerRingPt);
							return true;
						}
						return false;
					}

					bool SweeplineNestedRingTester::OverlapAction::IsNonNested::get()
					{
						return _isNonNested;
					}

					SweeplineNestedRingTester::OverlapAction::OverlapAction(SweeplineNestedRingTester ^container)
					{
						_container = container;
					}

					void SweeplineNestedRingTester::OverlapAction::Overlap(SweepLineInterval ^s0, SweepLineInterval ^s1)
					{
						LinearRing ^innerRing = safe_cast<LinearRing^>(s0->Item);
						LinearRing ^searchRing = safe_cast<LinearRing^>(s1->Item);
						if (innerRing == searchRing)
						{
							return;
						}
						if (_container->IsInside(innerRing, searchRing))
						{
							_isNonNested = false;
						}
					}
				}
			}
		}
	}
}
