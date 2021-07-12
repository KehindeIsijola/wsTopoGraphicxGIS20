#include "Polygonizer.h"
#include "LineStringAdder.h"
#include "PolygonizeGraph.h"
#include "EdgeRing.h"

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
				namespace Polygonize
				{

					Polygonizer::Polygonizer()
					{
						_lineStringAdder = gcnew LineStringAdder(this);
					}

					void Polygonizer::Add(IList ^geomList)
					{
						for (IEnumerator ^i = geomList->GetEnumerator(); i->MoveNext();)
						{
							Geometry ^geometry = safe_cast<Geometry^>(i->Current);
							Add(geometry);
						}
					}

					void Polygonizer::Add(IGeometry ^g)
					{
						g->Apply(_lineStringAdder);
					}

					void Polygonizer::Add(LineString ^line)
					{
						// create a new graph using the factory from the input Geometry
						if (_graph == nullptr)
						{
							_graph = gcnew PolygonizeGraph(line->Factory);
						}
						_graph->AddEdge(line);
					}

					IList ^Polygonizer::Polygons::get()
					{
						Polygonize();
						return _polyList;
					}

					IList ^Polygonizer::Dangles::get()
					{
						Polygonize();
						return _dangles;
					}

					void Polygonizer::Dangles::set(IList ^value)
					{
						_dangles = value;
					}

					IList ^Polygonizer::CutEdges::get()
					{
						Polygonize();
						return _cutEdges;
					}

					void Polygonizer::CutEdges::set(IList ^value)
					{
						_cutEdges = value;
					}

					IList ^Polygonizer::InvalidRingLines::get()
					{
						Polygonize();
						return _invalidRingLines;
					}

					void Polygonizer::InvalidRingLines::set(IList ^value)
					{
						_invalidRingLines = value;
					}

					void Polygonizer::Polygonize()
					{
						// check if already computed
						if (_polyList != nullptr)
						{
							return;
						}
						_polyList = gcnew ArrayList();

						// if no geometries were supplied it's possible graph could be null
						if (_graph == nullptr)
						{
							return;
						}

						_dangles = _graph->DeleteDangles();
						_cutEdges = _graph->DeleteCutEdges();
						IList ^edgeRingList = _graph->GetEdgeRings();

						IList ^validEdgeRingList = gcnew ArrayList();
						_invalidRingLines = gcnew ArrayList();
						FindValidRings(edgeRingList, validEdgeRingList, _invalidRingLines);

						FindShellsAndHoles(validEdgeRingList);
						AssignHolesToShells(_holeList, _shellList);

						_polyList = gcnew ArrayList();
						for (IEnumerator ^i = _shellList->GetEnumerator(); i->MoveNext();)
						{
							EdgeRing ^er = safe_cast<EdgeRing^>(i->Current);
							_polyList->Add(er->Polygon);
						}
					}

					void Polygonizer::FindValidRings(IList ^edgeRingList, IList ^validEdgeRingList, IList ^invalidRingList)
					{
						for (IEnumerator ^i = edgeRingList->GetEnumerator(); i->MoveNext();)
						{
							EdgeRing ^er = safe_cast<EdgeRing^>(i->Current);
							if (er->IsValid)
							{
								 validEdgeRingList->Add(er);
							}
							else
							{
								invalidRingList->Add(er->LineString);
							}
						}
					}

					void Polygonizer::FindShellsAndHoles(IList ^edgeRingList)
					{
						_holeList = gcnew ArrayList();
						_shellList = gcnew ArrayList();
						for (IEnumerator ^i = edgeRingList->GetEnumerator(); i->MoveNext();)
						{
							EdgeRing ^er = safe_cast<EdgeRing^>(i->Current);
							if (er->IsHole)
							{
								 _holeList->Add(er);
							}
							else
							{
								_shellList->Add(er);
							}

						}
					}

					void Polygonizer::AssignHolesToShells(IList ^holeList, IList ^shellList)
					{
						for (IEnumerator ^i = holeList->GetEnumerator(); i->MoveNext();)
						{
							EdgeRing ^holeER = safe_cast<EdgeRing^>(i->Current);
							AssignHoleToShell(holeER, shellList);
						}
					}

					void Polygonizer::AssignHoleToShell(EdgeRing ^holeER, IList ^shellList)
					{
						EdgeRing ^shell = EdgeRing::FindEdgeRingContaining(holeER, shellList);
						if (shell != nullptr)
						{
							shell->AddHole(holeER->Ring);
						}
					}
				}
			}
		}
	}
}
