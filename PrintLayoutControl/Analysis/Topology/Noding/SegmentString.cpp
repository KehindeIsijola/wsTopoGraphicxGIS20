#include "SegmentString.h"
#include "SegmentNodeList.h"

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace MapWindow::Geometries;
using namespace MapWindow::Analysis::Topology::Algorithm;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Noding
			{

				IList ^SegmentString::GetNodedSubstrings(IList ^segStrings)
				{
					IList ^resultEdgelist = gcnew ArrayList();
					GetNodedSubstrings(segStrings, resultEdgelist);
					return resultEdgelist;
				}

				void SegmentString::GetNodedSubstrings(IList ^segStrings, IList ^resultEdgelist)
				{
					for each (Object ^obj in segStrings)
					{
						SegmentString ^ss = safe_cast<SegmentString^>(obj);
						ss->NodeList->AddSplitEdges(resultEdgelist);
					}
				}

				SegmentString::SegmentString(IList<Coordinate^> ^pts, Object ^data)
				{
					_nodeList = gcnew SegmentNodeList(this);

					_pts = pts;
					_data = data;
				}

				Object ^SegmentString::Data::get()
				{
					return _data;
				}

				void SegmentString::Data::set(Object ^value)
				{
					_data = value;
				}

				SegmentNodeList ^SegmentString::NodeList::get()
				{
					return _nodeList;
				}

				int SegmentString::Count::get()
				{
					return _pts->Count;
				}

				Coordinate ^SegmentString::GetCoordinate(int i)
				{
					return _pts[i];
				}

				IList<Coordinate^> ^SegmentString::Coordinates::get()
				{
					return _pts;
				}

				bool SegmentString::IsClosed::get()
				{
					return _pts[0]->Equals(_pts[_pts->Count - 1]);
				}

				Octants SegmentString::GetSegmentOctant(int index)
				{
					if (index == _pts->Count - 1)
					{
						return Octants::Null;
					}
					return Octant::GetOctant(GetCoordinate(index), GetCoordinate(index + 1));
				}

				void SegmentString::AddIntersections(LineIntersector ^li, int segmentIndex)
				{
					for (int i = 0; i < li->IntersectionNum; i++)
					{
						AddIntersection(li, segmentIndex, i);
					}
				}

				void SegmentString::AddIntersection(LineIntersector ^li, int segmentIndex, int intIndex)
				{
					Coordinate ^intPt = gcnew Coordinate(li->GetIntersection(intIndex));
					AddIntersection(intPt, segmentIndex);
				}

				void SegmentString::AddIntersection(Coordinate ^intPt, int segmentIndex)
				{
					int normalizedSegmentIndex = segmentIndex;
					// normalize the intersection point location
					int nextSegIndex = normalizedSegmentIndex + 1;
					if (nextSegIndex < _pts->Count)
					{
						Coordinate ^nextPt = _pts[nextSegIndex];

						// Normalize segment index if intPt falls on vertex
						// The check for point equality is 2D only - Z values are ignored
						if (intPt->Equals2D(nextPt))
						{
							normalizedSegmentIndex = nextSegIndex;
						}
					}

					// Add the intersection point to edge intersection list.
					_nodeList->Add(intPt, normalizedSegmentIndex);
				}
			}
		}
	}
}
