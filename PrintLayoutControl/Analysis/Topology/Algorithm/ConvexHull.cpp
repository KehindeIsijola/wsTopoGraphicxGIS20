#include "ConvexHull.h"
#include "CGAlgorithms.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace Iesi::Collections::Generic;
using namespace MapWindow::Analysis::Topology::Utilities;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Algorithm
			{

				ConvexHull::ConvexHull(IGeometry ^geometry) : ConvexHull(ExtractCoordinates(geometry), geometry->Factory)
				{
				}

				ConvexHull::ConvexHull(array<Coordinate^> ^pts, IGeometryFactory ^geomFactory)
				{
					_inputPts = pts;
					_geomFactory = geomFactory;
				}

				array<Coordinate^> ^ConvexHull::ExtractCoordinates(IGeometry ^geom)
				{
					UniqueCoordinateArrayFilter ^filter = gcnew UniqueCoordinateArrayFilter();
					geom->Apply(filter);
					return filter->Coordinates;
				}

				IGeometry ^ConvexHull::GetConvexHull()
				{
					if (_inputPts->Length == 0)
					{
						return _geomFactory->CreateGeometryCollection(nullptr);
					}

					if (_inputPts->Length == 1)
					{
						return _geomFactory->CreatePoint(_inputPts[0]);
					}

					if (_inputPts->Length == 2)
					{
						return _geomFactory->CreateLineString(_inputPts);
					}


					array<Coordinate^> ^reducedPts = _inputPts;
					// use heuristic to reduce points, if large
					if (_inputPts->Length > 50)
					{
						reducedPts = Reduce(_inputPts);
					}

					// sort points for Graham scan.
					array<Coordinate^> ^sortedPts = PreSort(reducedPts);

					// Use Graham scan to find convex hull.
					Stack<Coordinate^> ^cHs = GrahamScan(sortedPts);

					// Convert stack to an array.
					array<Coordinate^> ^cH = cHs->ToArray();

					// Convert array to appropriate output geometry.
					return LineOrPolygon(cH);
				}

				array<Coordinate^> ^ConvexHull::Reduce(array<Coordinate^> ^pts)
				{
					array<Coordinate^> ^polyPts = ComputeOctRing(_inputPts);

					// unable to compute interior polygon for some reason
					if (polyPts == nullptr)
					{
						return _inputPts;
					}

					// add points defining polygon
					SortedSet<Coordinate^> ^reducedSet = gcnew SortedSet<Coordinate^>();
					for (int i = 0; i < polyPts->Length; i++)
					{
						reducedSet->Add(polyPts[i]);
					}

					/*
					 * Add all unique points not in the interior poly.
					 * CGAlgorithms.IsPointInRing is not defined for points actually on the ring,
					 * but this doesn't matter since the points of the interior polygon
					 * are forced to be in the reduced set.
					 */
					for (int i = 0; i < _inputPts->Length; i++)
					{
						if (!CGAlgorithms::IsPointInRing(_inputPts[i], polyPts))
						{
							reducedSet->Add(_inputPts[i]);
						}
					}

					array<Coordinate^> ^arr = gcnew array<Coordinate^>(reducedSet->Count);
					reducedSet->CopyTo(arr, 0);
					return arr;
				}

				array<Coordinate^> ^ConvexHull::PreSort(array<Coordinate^> ^pts)
				{
					// find the lowest point in the set. If two or more points have
					// the same minimum y coordinate choose the one with the minimu x.
					// This focal point is put in array location pts[0].
					for (int i = 1; i < pts->Length; i++)
					{
						if ((pts[i]->Y < pts[0]->Y) || ((pts[i]->Y == pts[0]->Y) && (pts[i]->X < pts[0]->X)))
						{
							Coordinate ^t = pts[0];
							pts[0] = pts[i];
							pts[i] = t;
						}
					}

					// sort the points radially around the focal point.
					Array::Sort(pts, 1, pts->Length - 1, gcnew RadialComparator(pts[0]));
					return pts;
				}

				Stack<Coordinate^> ^ConvexHull::GrahamScan(array<Coordinate^> ^c)
				{
					Stack<Coordinate^> ^ps = gcnew Stack<Coordinate^>(c->Length);
					ps->Push(c[0]);
					ps->Push(c[1]);
					ps->Push(c[2]);
					for (int i = 3; i < c->Length; i++)
					{
						Coordinate ^p = ps->Pop();
						while (CGAlgorithms::ComputeOrientation(ps->Peek(), p, c[i]) > 0)
						{
							p = ps->Pop();
						}
						ps->Push(p);
						ps->Push(c[i]);
					}
					ps->Push(c[0]);
					return ps;
				}

				Stack<Coordinate^> ^ConvexHull::ReverseStack(Stack<Coordinate^> ^ps)
				{
					// Do a manual reverse of the stack
					int size = ps->Count;
					array<Coordinate^> ^tempArray = gcnew array<Coordinate^>(size);
					for (int i = 0; i < size; i++)
					{
						tempArray[i] = ps->Pop();
					}
					Stack<Coordinate^> ^returnStack = gcnew Stack<Coordinate^>(size);
					for each (Coordinate ^obj in tempArray)
					{
						returnStack->Push(obj);
					}
					return returnStack;
				}

				bool ConvexHull::IsBetween(Coordinate ^c1, Coordinate ^c2, Coordinate ^c3)
				{
					if (CGAlgorithms::ComputeOrientation(c1, c2, c3) != 0)
					{
						return false;
					}
					if (c1->X != c3->X)
					{
						if (c1->X <= c2->X && c2->X <= c3->X)
						{
							return true;
						}
						if (c3->X <= c2->X && c2->X <= c1->X)
						{
							return true;
						}
					}
					if (c1->Y != c3->Y)
					{
						if (c1->Y <= c2->Y && c2->Y <= c3->Y)
						{
							return true;
						}
						if (c3->Y <= c2->Y && c2->Y <= c1->Y)
						{
							return true;
						}
					}
					return false;
				}

				array<Coordinate^> ^ConvexHull::ComputeOctRing(array<Coordinate^> ^inputPts)
				{
					array<Coordinate^> ^octPts = ComputeOctPts(inputPts);
					CoordinateList ^coordList = gcnew CoordinateList();
					coordList->Add(octPts, false);

					// points must all lie in a line
					if (coordList->Count < 3)
					{
						return nullptr;
					}

					coordList->CloseRing();
					return coordList->ToCoordinateArray();
				}

				array<Coordinate^> ^ConvexHull::ComputeOctPts(array<Coordinate^> ^inputPts)
				{
					array<Coordinate^> ^pts = gcnew array<Coordinate^>(8);
					for (int j = 0; j < pts->Length; j++)
					{
						pts[j] = inputPts[0];
					}

					for (int i = 1; i < inputPts->Length; i++)
					{
						if (inputPts[i]->X < pts[0]->X)
						{
							pts[0] = inputPts[i];
						}

						if (inputPts[i]->X - inputPts[i]->Y < pts[1]->X - pts[1]->Y)
						{
							pts[1] = inputPts[i];
						}

						if (inputPts[i]->Y > pts[2]->Y)
						{
							pts[2] = inputPts[i];
						}

						if (inputPts[i]->X + inputPts[i]->Y > pts[3]->X + pts[3]->Y)
						{
							pts[3] = inputPts[i];
						}

						if (inputPts[i]->X > pts[4]->X)
						{
							pts[4] = inputPts[i];
						}

						if (inputPts[i]->X - inputPts[i]->Y > pts[5]->X - pts[5]->Y)
						{
							pts[5] = inputPts[i];
						}

						if (inputPts[i]->Y < pts[6]->Y)
						{
							pts[6] = inputPts[i];
						}

						if (inputPts[i]->X + inputPts[i]->Y < pts[7]->X + pts[7]->Y)
						{
							pts[7] = inputPts[i];
						}
					}
					return pts;

				}

				IGeometry ^ConvexHull::LineOrPolygon(array<Coordinate^> ^coordinates)
				{
					coordinates = CleanRing(coordinates);
					if (coordinates->Length == 3)
					{
						return _geomFactory->CreateLineString(gcnew array<Coordinate^> {coordinates[0], coordinates[1]});
					}
					ILinearRing ^linearRing = _geomFactory->CreateLinearRing(coordinates);
					return _geomFactory->CreatePolygon(linearRing, nullptr);
				}

				array<Coordinate^> ^ConvexHull::CleanRing(array<Coordinate^> ^original)
				{
					Equals(original[0], original[original->Length - 1]);
					List<Coordinate^> ^cleanedRing = gcnew List<Coordinate^>();
					Coordinate ^previousDistinctCoordinate = Coordinate::Empty;
					for (int i = 0; i <= original->Length - 2; i++)
					{
						Coordinate ^currentCoordinate = original[i];
						Coordinate ^nextCoordinate = original[i + 1];
						if (currentCoordinate->Equals(nextCoordinate))
						{
							continue;
						}

						if (!previousDistinctCoordinate->IsEmpty() && IsBetween(previousDistinctCoordinate, currentCoordinate, nextCoordinate))
						{
							continue;
						}
						cleanedRing->Add(currentCoordinate);
						previousDistinctCoordinate = currentCoordinate;
					}
					cleanedRing->Add(original[original->Length - 1]);
					return cleanedRing->ToArray();
				}

				ConvexHull::RadialComparator::RadialComparator(Coordinate ^origin)
				{
					_origin = origin;
				}

				int ConvexHull::RadialComparator::Compare(Coordinate ^p1, Coordinate ^p2)
				{
					return PolarCompare(_origin, p1, p2);
				}

				int ConvexHull::RadialComparator::PolarCompare(Coordinate ^o, Coordinate ^p, Coordinate ^q)
				{
					double dxp = p->X - o->X;
					double dyp = p->Y - o->Y;
					double dxq = q->X - o->X;
					double dyq = q->Y - o->Y;

					int orient = CGAlgorithms::ComputeOrientation(o, p, q);

					if (orient == CGAlgorithms::CounterClockwise)
					{
						return 1;
					}
					if (orient == CGAlgorithms::Clockwise)
					{
						return -1;
					}

					// points are collinear - check distance
					double op = dxp * dxp + dyp * dyp;
					double oq = dxq * dxq + dyq * dyq;
					if (op < oq)
					{
						return -1;
					}
					if (op > oq)
					{
						return 1;
					}
					return 0;
				}
			}
		}
	}
}
