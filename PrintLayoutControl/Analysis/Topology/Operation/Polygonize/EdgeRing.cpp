using namespace System;

#include "EdgeRing.h"
#include "PolygonizeEdge.h"

using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace MapWindow::Geometries;
using namespace MapWindow::Analysis::Topology::Planargraph;
using namespace MapWindow::Analysis::Topology::Algorithm;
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

					EdgeRing ^EdgeRing::FindEdgeRingContaining(EdgeRing ^testEr, IList ^shellList)
					{
						ILinearRing ^teString = testEr->Ring;
						IEnvelope ^testEnv = teString->EnvelopeInternal;

						EdgeRing ^minShell = nullptr;
						IEnvelope ^minEnv = nullptr;
						for (IEnumerator ^it = shellList->GetEnumerator(); it->MoveNext();)
						{
							EdgeRing ^tryShell = safe_cast<EdgeRing^>(it->Current);
							ILinearRing ^tryRing = tryShell->Ring;
							IEnvelope ^tryEnv = tryRing->EnvelopeInternal;
							if (minShell != nullptr)
							{
								minEnv = minShell->Ring->EnvelopeInternal;
							}
							bool isContained = false;
							// the hole envelope cannot equal the shell envelope
							if (tryEnv->Equals(testEnv))
							{
								continue;
							}

							Coordinate ^testPt = PtNotInList(teString->Coordinates, tryRing->Coordinates);
							if (tryEnv->Contains(testEnv) && CGAlgorithms::IsPointInRing(testPt, tryRing->Coordinates))
							{
								isContained = true;
							}
							// check if this new containing ring is smaller than the current minimum ring
							if (isContained)
							{
								if (minShell == nullptr || minEnv->Contains(tryEnv))
								{
									minShell = tryShell;
								}
							}
						}
						return minShell;
					}

					Coordinate ^EdgeRing::PtNotInList(IList<Coordinate^> ^testPts, IList<Coordinate^> ^pts)
					{
						for (int i = 0; i < testPts->Count; i++)
						{
							if (IsInList(testPts[i], pts) == false)
							{
								return gcnew Coordinate(testPts[i]);
							}
						}
						return nullptr;
					}

					bool EdgeRing::IsInList(Coordinate ^pt, IList<Coordinate^> ^pts)
					{
						for (int i = 0; i < pts->Count; i++)
						{
							if ((gcnew Coordinate(pt))->Equals(pts[i]))
							{
								return true;
							}
						}
						return false;
					}

					EdgeRing::EdgeRing(IGeometryFactory ^factory)
					{
						_factory = factory;
					}

					void EdgeRing::Add(DirectedEdge ^de)
					{
						_deList->Add(de);
					}

					bool EdgeRing::IsHole::get()
					{
						return CGAlgorithms::IsCounterClockwise(Ring->Coordinates);
					}

					void EdgeRing::AddHole(ILinearRing ^hole)
					{
						if (_holes == nullptr)
						{
							_holes = gcnew ArrayList();
						}
						_holes->Add(hole);
					}

					IPolygon ^EdgeRing::Polygon::get()
					{
						array<ILinearRing^> ^holeLR = nullptr;
						if (_holes != nullptr)
						{
							holeLR = gcnew array<ILinearRing^>(_holes->Count);
							for (int i = 0; i < _holes->Count; i++)
							{
								holeLR[i] = safe_cast<ILinearRing^>(_holes[i]);
							}
						}
						IPolygon ^poly = _factory->CreatePolygon(_ring, holeLR);
						return poly;
					}

					bool EdgeRing::IsValid::get()
					{
						EnsureCoordinates();
						if (_ringPts->Count <= 3)
						{
							return false;
						}
						EnsureRing();
						return _ring->IsValid;
					}

					IList<Coordinate^> ^EdgeRing::Coordinates::get()
					{
						EnsureCoordinates();
						return _ringPts;
					}

					void EdgeRing::EnsureCoordinates()
					{
						if (_ringPts != nullptr)
						{
							return;
						}
						CoordinateList ^coordList = gcnew CoordinateList();
						for (IEnumerator ^i = _deList->GetEnumerator(); i->MoveNext();)
						{
							DirectedEdge ^de = safe_cast<DirectedEdge^>(i->Current);
							PolygonizeEdge ^edge = safe_cast<PolygonizeEdge^>(de->Edge);
							AddEdge(edge->Line->Coordinates, de->EdgeDirection, coordList);
						}
						_ringPts = coordList;
					}

					ILineString ^EdgeRing::LineString::get()
					{
						return _factory->CreateLineString(Coordinates);
					}

					ILinearRing ^EdgeRing::Ring::get()
					{
						EnsureRing();
						return _ring;
					}

					void EdgeRing::EnsureRing()
					{
						if (_ring != nullptr)
						{
							return;
						}
						_ring = _factory->CreateLinearRing(Coordinates);
					}

					void EdgeRing::AddEdge(IList<Coordinate^> ^coords, bool isForward, CoordinateList ^coordList)
					{
						if (isForward)
						{
							for (int i = 0; i < coords->Count; i++)
							{
								coordList->Add(coords[i], false);
							}
						}
						else
						{
							for (int i = coords->Count - 1; i >= 0; i--)
							{
								coordList->Add(coords[i], false);
							}
						}
					}
				}
			}
		}
	}
}
