using namespace System;

#include "SimpleSnapRounder.h"
#include "../SegmentString.h"
#include "../IntersectionFinderAdder.h"
#include "../MCIndexNoder.h"
#include "../SinglePassNoder.h"
#include "HotPixel.h"

using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace MapWindow::Analysis::Topology::Algorithm;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Noding
			{
				namespace Snapround
				{

					SimpleSnapRounder::SimpleSnapRounder(PrecisionModel ^pm)
					{
						_li = gcnew RobustLineIntersector();
						_li->PrecisionModel = pm;
						_scaleFactor = pm->Scale;
					}

					IList ^SimpleSnapRounder::GetNodedSubstrings()
					{
						return SegmentString::GetNodedSubstrings(_nodedSegStrings);
					}

					void SimpleSnapRounder::ComputeNodes(IList ^inputSegmentStrings)
					{
						_nodedSegStrings = inputSegmentStrings;
						SnapRound(inputSegmentStrings, _li);
					}

					void SimpleSnapRounder::SnapRound(IList ^segStrings, LineIntersector ^li)
					{
						IList ^intersections = FindInteriorIntersections(segStrings, li);
						ComputeSnaps(segStrings, intersections);
						ComputeVertexSnaps(segStrings);
					}

					IList ^SimpleSnapRounder::FindInteriorIntersections(IList ^segStrings, LineIntersector ^li)
					{
						IntersectionFinderAdder ^intFinderAdder = gcnew IntersectionFinderAdder(li);
						SinglePassNoder ^noder = gcnew MCIndexNoder(intFinderAdder);
						noder->ComputeNodes(segStrings);
						return intFinderAdder->InteriorIntersections;
					}

					void SimpleSnapRounder::ComputeSnaps(IList ^segStrings, IList ^snapPts)
					{
						for each (Object ^obj in segStrings)
						{
							SegmentString ^ss = safe_cast<SegmentString^>(obj);
							ComputeSnaps(ss, snapPts);
						}
					}

					void SimpleSnapRounder::ComputeSnaps(SegmentString ^ss, IList ^snapPts)
					{
						for each (Object ^objo in snapPts)
						{
							Coordinate ^snapPt = safe_cast<Coordinate^>(objo);
							HotPixel ^hotPixel = gcnew HotPixel(snapPt, _scaleFactor, _li);
							for (int i = 0; i < ss->Count - 1; i++)
							{
								AddSnappedNode(hotPixel, ss, i);
							}
						}
					}

					void SimpleSnapRounder::ComputeVertexSnaps(IList ^edges)
					{
						for each (Object ^obj0 in edges)
						{
							SegmentString ^edge0 = safe_cast<SegmentString^>(obj0);
							for each (Object ^obj1 in edges)
							{
								SegmentString ^edge1 = safe_cast<SegmentString^>(obj1);
								ComputeVertexSnaps(edge0, edge1);
							}
						}
					}

					void SimpleSnapRounder::ComputeVertexSnaps(SegmentString ^e0, SegmentString ^e1)
					{
						IList<Coordinate^> ^pts0 = e0->Coordinates;
						IList<Coordinate^> ^pts1 = e1->Coordinates;
						for (int i0 = 0; i0 < pts0->Count - 1; i0++)
						{
							HotPixel ^hotPixel = gcnew HotPixel(pts0[i0], _scaleFactor, _li);
							for (int i1 = 0; i1 < pts1->Count - 1; i1++)
							{
								// don't snap a vertex to itself
								if (e0 == e1)
								{
									if (i0 == i1)
									{
										continue;
									}
								}

								bool isNodeAdded = AddSnappedNode(hotPixel, e1, i1);
								// if a node is created for a vertex, that vertex must be noded too
								if (isNodeAdded)
								{
									e0->AddIntersection(pts0[i0], i0);
								}
							}
						}
					}

					bool SimpleSnapRounder::AddSnappedNode(HotPixel ^hotPix, SegmentString ^segStr, int segIndex)
					{
						Coordinate ^p0 = segStr->GetCoordinate(segIndex);
						Coordinate ^p1 = segStr->GetCoordinate(segIndex + 1);

						if (hotPix->Intersects(p0, p1))
						{
							segStr->AddIntersection(hotPix->Coordinate, segIndex);
							return true;
						}
						return false;
					}
				}
			}
		}
	}
}
