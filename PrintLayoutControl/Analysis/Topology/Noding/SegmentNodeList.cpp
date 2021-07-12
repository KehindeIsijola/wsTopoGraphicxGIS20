#include "SegmentNodeList.h"
#include "SegmentString.h"
#include "SegmentNode.h"

using namespace System;
using namespace System::Collections;
using namespace MapWindow::Geometries;
using namespace MapWindow::Analysis::Topology::Utilities;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Noding
			{

				SegmentNodeList::SegmentNodeList(SegmentString ^edge)
				{
					_edge = edge;
				}

				SegmentString ^SegmentNodeList::Edge::get()
				{
					return _edge;
				}

				void SegmentNodeList::Add(Coordinate ^intPt, int segmentIndex)
				{
					SegmentNode ^eiNew = gcnew SegmentNode(_edge, intPt, segmentIndex, _edge->GetSegmentOctant(segmentIndex));
					SegmentNode ^ei = safe_cast<SegmentNode^>(_nodeMap[eiNew]);
					if (ei != nullptr)
					{
						// debugging sanity check
						Assert::IsTrue(ei->Coordinate->Equals2D(intPt), "Found equal nodes with different coordinates");
						return;
					}
					// node does not exist, so create it
					_nodeMap->Add(eiNew, eiNew);
					return;
				}

				IEnumerator ^SegmentNodeList::GetEnumerator()
				{
					return _nodeMap->Values->GetEnumerator();
				}

				void SegmentNodeList::AddEndPoints()
				{
					int maxSegIndex = _edge->Count - 1;
					Add(_edge->GetCoordinate(0), 0);
					Add(_edge->GetCoordinate(maxSegIndex), maxSegIndex);
				}

				void SegmentNodeList::AddCollapsedNodes()
				{
					IList ^collapsedVertexIndexes = gcnew ArrayList();

					FindCollapsesFromInsertedNodes(collapsedVertexIndexes);
					FindCollapsesFromExistingVertices(collapsedVertexIndexes);

					// node the collapses
					for each (Object ^obj in collapsedVertexIndexes)
					{
						int vertexIndex = safe_cast<int>(obj);
						Add(_edge->GetCoordinate(vertexIndex), vertexIndex);
					}
				}

				void SegmentNodeList::FindCollapsesFromExistingVertices(IList ^collapsedVertexIndexes)
				{
					for (int i = 0; i < _edge->Count - 2; i++)
					{
						Coordinate ^p0 = _edge->GetCoordinate(i);
						Coordinate ^p2 = _edge->GetCoordinate(i + 2);
						if (p0->Equals2D(p2)) // add base of collapse as node
						{
							collapsedVertexIndexes->Add(i + 1);
						}
					}
				}

				void SegmentNodeList::FindCollapsesFromInsertedNodes(IList ^collapsedVertexIndexes)
				{
					array<int> ^collapsedVertexIndex = gcnew array<int>(1);

				IEnumerator ^ie = GetEnumerator();
				ie->MoveNext();

					// there should always be at least two entries in the list, since the endpoints are nodes
					SegmentNode ^eiPrev = safe_cast<SegmentNode^>(ie->Current);
					while (ie->MoveNext())
					{
						SegmentNode ^ei = safe_cast<SegmentNode^>(ie->Current);
						bool isCollapsed = FindCollapseIndex(eiPrev, ei, collapsedVertexIndex);
						if (isCollapsed)
						{
							collapsedVertexIndexes->Add(collapsedVertexIndex[0]);
						}
						eiPrev = ei;
					}
				}

				bool SegmentNodeList::FindCollapseIndex(SegmentNode ^ei0, SegmentNode ^ei1, array<int> ^collapsedVertexIndex)
				{
					// only looking for equal nodes
					if (!ei0->Coordinate->Equals2D(ei1->Coordinate))
					{
						return false;
					}
					int numVerticesBetween = ei1->SegmentIndex - ei0->SegmentIndex;
					if (!ei1->IsInterior)
					{
						numVerticesBetween--;
					}
					// if there is a single vertex between the two equal nodes, this is a collapse
					if (numVerticesBetween == 1)
					{
						collapsedVertexIndex[0] = ei0->SegmentIndex + 1;
						return true;
					}
					return false;
				}

				void SegmentNodeList::AddSplitEdges(IList ^edgeList)
				{
					// ensure that the list has entries for the first and last point of the edge
					AddEndPoints();
					AddCollapsedNodes();

					IEnumerator ^ie = GetEnumerator();
					ie->MoveNext();

					// there should always be at least two entries in the list, since the endpoints are nodes
					SegmentNode ^eiPrev = safe_cast<SegmentNode^>(ie->Current);
					while (ie->MoveNext())
					{
						SegmentNode ^ei = safe_cast<SegmentNode^>(ie->Current);
						SegmentString ^newEdge = CreateSplitEdge(eiPrev, ei);
						edgeList->Add(newEdge);
						eiPrev = ei;
					}
					// CheckSplitEdgesCorrectness(testingSplitEdges);
				}

				SegmentString ^SegmentNodeList::CreateSplitEdge(SegmentNode ^ei0, SegmentNode ^ei1)
				{
					int npts = ei1->SegmentIndex - ei0->SegmentIndex + 2;

					Coordinate ^lastSegStartPt = _edge->GetCoordinate(ei1->SegmentIndex);
					// if the last intersection point is not equal to the its segment start pt, add it to the points list as well.
					// (This check is needed because the distance metric is not totally reliable!)
					// The check for point equality is 2D only - Z values are ignored
					bool useIntPt1 = ei1->IsInterior || !ei1->Coordinate->Equals2D(lastSegStartPt);
					if (!useIntPt1)
					{
						npts--;
					}

					array<Coordinate^> ^pts = gcnew array<Coordinate^>(npts);
					int ipt = 0;
					pts[ipt++] = gcnew Coordinate(ei0->Coordinate);
					for (int i = ei0->SegmentIndex + 1; i <= ei1->SegmentIndex; i++)
					{
						pts[ipt++] = _edge->GetCoordinate(i);
					}
					if (useIntPt1)
					{
						pts[ipt] = ei1->Coordinate;
					}

					return gcnew SegmentString(pts, _edge->Data);
				}

				void SegmentNodeList::Write(System::IO::StreamWriter ^outstream)
				{
					outstream->Write("Intersections:");
					for each (Object ^obj in this)
					{
						SegmentNode ^ei = safe_cast<SegmentNode^>(obj);
						ei->Write(outstream);
					}
				}

				NodeVertexIterator::NodeVertexIterator(SegmentNodeList ^nodeList)
				{
					_nodeList = nodeList;
					_edge = nodeList->Edge;
					_nodeIt = nodeList->GetEnumerator();
				}

				int NodeVertexIterator::CurrSegIndex::get()
				{
					return _currSegIndex;
				}

				SegmentString ^NodeVertexIterator::Edge::get()
				{
					return _edge;
				}

				SegmentNodeList ^NodeVertexIterator::NodeList::get()
				{
					return _nodeList;
				}

				void NodeVertexIterator::ReadNextNode()
				{
					if (_nodeIt->MoveNext())
					{
						 _nextNode = safe_cast<SegmentNode^>(_nodeIt->Current);
					}
					else
					{
						_nextNode = nullptr;
					}
				}

				void NodeVertexIterator::Remove()
				{
					throw gcnew NotSupportedException(GetType()->Name);
				}

				Object ^NodeVertexIterator::Current::get()
				{
					return _currNode;
				}

				bool NodeVertexIterator::MoveNext()
				{
					if (_currNode == nullptr)
					{
						_currNode = _nextNode;
						_currSegIndex = _currNode->SegmentIndex;
						ReadNextNode();
						return true;
					}
					// check for trying to read too far
					if (_nextNode == nullptr)
					{
						return false;
					}

					if (_nextNode->SegmentIndex == _currNode->SegmentIndex)
					{
						_currNode = _nextNode;
						_currSegIndex = _currNode->SegmentIndex;
						ReadNextNode();
						return true;
					}

					if (_nextNode->SegmentIndex > _currNode->SegmentIndex)
					{

					}
					return false;
				}

				void NodeVertexIterator::Reset()
				{
					_nodeIt->Reset();
				}
			}
		}
	}
}
