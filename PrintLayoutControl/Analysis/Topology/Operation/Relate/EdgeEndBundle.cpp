#include "EdgeEndBundle.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace System::IO;
using namespace MapWindow::Geometries;
using namespace MapWindow::GeometriesGraph;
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

					EdgeEndBundle::EdgeEndBundle(EdgeEnd ^e) : EdgeEnd(e->Edge, e->Coordinate, e->DirectedCoordinate, gcnew Label(e->Label))
					{
						Insert(e);
					}

					IEnumerator ^EdgeEndBundle::GetEnumerator()
					{
						return edgeEnds->GetEnumerator();
					}

					IList ^EdgeEndBundle::EdgeEnds::get()
					{
						return edgeEnds;
					}

					void EdgeEndBundle::Insert(EdgeEnd ^e)
					{
						// Assert: start point is the same
						// Assert: direction is the same
						edgeEnds->Add(e);
					}

					void EdgeEndBundle::ComputeLabel()
					{
						// create the label.  If any of the edges belong to areas,
						// the label must be an area label
						bool isArea = false;
						for (IEnumerator ^it = GetEnumerator(); it->MoveNext();)
						{
							EdgeEnd ^e = safe_cast<EdgeEnd^>(it->Current);
							if (e->Label->IsArea())
							{
								isArea = true;
							}
						}
						if (isArea)
						{
							Label = gcnew Label(Locations::Null, Locations::Null, Locations::Null);
						}
						else
						{
							Label = gcnew Label(Locations::Null);
						}

						// compute the On label, and the side labels if present
						for (int i = 0; i < 2; i++)
						{
							ComputeLabelOn(i);
							if (isArea)
							{
								ComputeLabelSides(i);
							}
						}

					}

					void EdgeEndBundle::ComputeLabelOn(int geomIndex)
					{
						// compute the On location value
						int boundaryCount = 0;
						bool foundInterior = false;
						Locations ^loc = Locations::Null;

						for (IEnumerator ^it = GetEnumerator(); it->MoveNext();)
						{
							EdgeEnd ^e = safe_cast<EdgeEnd^>(it->Current);
							loc = e->Label->GetLocation(geomIndex);
							if (loc == Locations::Boundary)
							{
								boundaryCount++;
							}
							if (loc == Locations::Interior)
							{
								foundInterior = true;
							}
						}

						loc = Locations::Null;
						if (foundInterior)
						{
							loc = Locations::Interior;
						}
						if (boundaryCount > 0)
						{
							loc = GeometryGraph::DetermineBoundary(boundaryCount);
						}
						Label->SetLocation(geomIndex, loc);
					}

					void EdgeEndBundle::ComputeLabelSides(int geomIndex)
					{
						ComputeLabelSide(geomIndex, Positions::Left);
						ComputeLabelSide(geomIndex, Positions::Right);
					}

					void EdgeEndBundle::ComputeLabelSide(int geomIndex, Positions side)
					{
						for (IEnumerator ^it = GetEnumerator(); it->MoveNext();)
						{
							EdgeEnd ^e = safe_cast<EdgeEnd^>(it->Current);
							if (e->Label->IsArea())
							{
								Locations ^loc = e->Label->GetLocation(geomIndex, side);
								if (loc == Locations::Interior)
								{
									Label->SetLocation(geomIndex, side, Locations::Interior);
									return;
								}
								else if (loc == Locations::Exterior)
								{
									Label->SetLocation(geomIndex, side, Locations::Exterior);
								}
							}
						}
					}

					void EdgeEndBundle::UpdateIM(IntersectionMatrix ^im)
					{
						Edge::UpdateIM(Label, im);
					}

					void EdgeEndBundle::Write(StreamWriter ^outstream)
					{
						outstream->WriteLine("EdgeEndBundle--> Label: " + Label);
						for (IEnumerator ^it = GetEnumerator(); it->MoveNext();)
						{
							EdgeEnd ^ee = safe_cast<EdgeEnd^>(it->Current);
							ee->Write(outstream);
							outstream->WriteLine();
						}
					}
				}
			}
		}
	}
}
