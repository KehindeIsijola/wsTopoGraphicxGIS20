#include "IsSimpleOp.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
using namespace Iesi::Collections;
using namespace MapWindow::GeometriesGraph;
using namespace MapWindow::GeometriesGraph::Index;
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

				IsSimpleOp::IsSimpleOp()
				{
				}

				bool IsSimpleOp::IsSimple(LineString ^geom)
				{
					return IsSimpleLinearGeometry(geom);
				}

				bool IsSimpleOp::IsSimple(MultiLineString ^geom)
				{
					return IsSimpleLinearGeometry(geom);
				}

				bool IsSimpleOp::IsSimple(MultiPoint ^mp)
				{
					if (mp->IsEmpty)
					{
						return true;
					}
					ISet ^points = gcnew ListSet();
					for (int i = 0; i < mp->NumGeometries; i++)
					{
						Point ^pt = safe_cast<Point^>(mp->GetGeometryN(i));
						Coordinate ^p = pt->Coordinate;
						if (points->Contains(p))
						{
							return false;
						}
						points->Add(p);
					}
					return true;
				}

				bool IsSimpleOp::IsSimpleLinearGeometry(Geometry ^geom)
				{
					if (geom->IsEmpty)
					{
						return true;
					}
					GeometryGraph ^graph = gcnew GeometryGraph(0, geom);
					LineIntersector ^li = gcnew RobustLineIntersector();
					SegmentIntersector ^si = graph->ComputeSelfNodes(li, true);
					// if no self-intersection, must be simple
					if (!si->HasIntersection)
					{
						return true;
					}
					if (si->HasProperIntersection)
					{
						return false;
					}
					if (HasNonEndpointIntersection(graph))
					{
						return false;
					}
					if (HasClosedEndpointIntersection(graph))
					{
						return false;
					}
					return true;
				}

				bool IsSimpleOp::HasNonEndpointIntersection(GeometryGraph ^graph)
				{
					for (IEnumerator ^i = graph->GetEdgeEnumerator(); i->MoveNext();)
					{
						Edge ^e = safe_cast<Edge^>(i->Current);
						int maxSegmentIndex = e->MaximumSegmentIndex;
						for (IEnumerator ^eiIt = e->EdgeIntersectionList->GetEnumerator(); eiIt->MoveNext();)
						{
							EdgeIntersection ^ei = safe_cast<EdgeIntersection^>(eiIt->Current);
							if (!ei->IsEndPoint(maxSegmentIndex))
							{
								return true;
							}
						}
					}
					return false;
				}

				Coordinate ^IsSimpleOp::EndpointInfo::Point::get()
				{
					return pt;
				}

				void IsSimpleOp::EndpointInfo::Point::set(Coordinate ^value)
				{
					pt = value;
				}

				bool IsSimpleOp::EndpointInfo::IsClosed::get()
				{
					return isClosed;
				}

				void IsSimpleOp::EndpointInfo::IsClosed::set(bool value)
				{
					isClosed = value;
				}

				int IsSimpleOp::EndpointInfo::Degree::get()
				{
					return degree;
				}

				void IsSimpleOp::EndpointInfo::Degree::set(int value)
				{
					degree = value;
				}

				IsSimpleOp::EndpointInfo::EndpointInfo(Coordinate ^pt)
				{
					this->pt = pt;
					isClosed = false;
					degree = 0;
				}

				void IsSimpleOp::EndpointInfo::AddEndpoint(bool isClosed)
				{
					Degree++;
					this->IsClosed |= isClosed;
				}

				bool IsSimpleOp::HasClosedEndpointIntersection(GeometryGraph ^graph)
				{
					IDictionary ^endPoints = gcnew SortedList();
					for (IEnumerator ^i = graph->GetEdgeEnumerator(); i->MoveNext();)
					{
						Edge ^e = safe_cast<Edge^>(i->Current);
						bool isClosed = e->IsClosed;
						Coordinate ^p0 = e->GetCoordinate(0);
						AddEndpoint(endPoints, p0, isClosed);
						Coordinate ^p1 = e->GetCoordinate(e->NumPoints - 1);
						AddEndpoint(endPoints, p1, isClosed);
					}
					for (IEnumerator ^i = endPoints->Values->GetEnumerator(); i->MoveNext();)
					{
						EndpointInfo ^eiInfo = safe_cast<EndpointInfo^>(i->Current);
						if (eiInfo->IsClosed && eiInfo->Degree != 2)
						{
							return true;
						}
					}
					return false;
				}

				void IsSimpleOp::AddEndpoint(IDictionary ^endPoints, Coordinate ^p, bool isClosed)
				{
					EndpointInfo ^eiInfo = safe_cast<EndpointInfo^>(endPoints[p]);
					if (eiInfo == nullptr)
					{
						eiInfo = gcnew EndpointInfo(p);
						endPoints->Add(p, eiInfo);
					}
					eiInfo->AddEndpoint(isClosed);
				}
			}
		}
	}
}
