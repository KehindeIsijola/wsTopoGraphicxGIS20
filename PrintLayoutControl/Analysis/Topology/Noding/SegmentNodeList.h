#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace Topology { namespace Noding { ref class SegmentString; } } } }
namespace MapWindow { namespace Analysis { namespace Topology { namespace Noding { ref class SegmentNode; } } } }

//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The basic module for MapWindow version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/  Alternately, you can access an earlier version of this content from
// the Net Topology Suite, which is protected by the GNU Lesser Public License
// http://www.gnu.org/licenses/lgpl.html and the sourcecode for the Net Topology Suite
// can be obtained here: http://sourceforge.net/projects/nts.
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from the Net Topology Suite
//
// The Initial Developer to integrate this code into MapWindow 6.0 is Ted Dunsford.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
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
				/// <summary>
				/// A list of the <see cref="SegmentNode" />s present along a noded <see cref="SegmentString"/>.
				/// </summary>
				public ref class SegmentNodeList : IEnumerable
				{
				private:
					initonly IDictionary ^_nodeMap = gcnew SortedList();
					initonly SegmentString ^_edge; // the parent edge

					/// <summary>
					/// Initializes a new instance of the <see cref="SegmentNodeList"/> class.
					/// </summary>
					/// <param name="edge">The edge.</param>
				public:
					SegmentNodeList(SegmentString ^edge);

					/// <summary>
					/// 
					/// </summary>
					/// <value></value>
					property SegmentString ^Edge
					{
						SegmentString ^get();
					}

					/// <summary>
					/// Adds an intersection into the list, if it isn't already there.
					/// The input segmentIndex and dist are expected to be normalized.
					/// </summary>
					/// <param name="intPt"></param>
					/// <param name="segmentIndex"></param>
					/// <returns>The SegmentIntersection found or added.</returns>
					void Add(Coordinate ^intPt, int segmentIndex);

					/// <summary>
					/// Returns an iterator of SegmentNodes.
					/// </summary>
					/// <returns>An iterator of SegmentNodes.</returns>
					virtual IEnumerator ^GetEnumerator() sealed;

					/// <summary>
					/// Adds nodes for the first and last points of the edge.
					/// </summary>
				private:
					void AddEndPoints();

					/// <summary>
					/// Adds nodes for any collapsed edge pairs.
					/// Collapsed edge pairs can be caused by inserted nodes, or they can be
					/// pre-existing in the edge vertex list.
					/// In order to provide the correct fully noded semantics,
					/// the vertex at the base of a collapsed pair must also be added as a node.
					/// </summary>
					void AddCollapsedNodes();

					/// <summary>
					/// Adds nodes for any collapsed edge pairs
					/// which are pre-existing in the vertex list.
					/// </summary>
					/// <param name="collapsedVertexIndexes"></param>
					void FindCollapsesFromExistingVertices(IList ^collapsedVertexIndexes);

					/// <summary>
					/// Adds nodes for any collapsed edge pairs caused by inserted nodes
					/// Collapsed edge pairs occur when the same coordinate is inserted as a node
					/// both before and after an existing edge vertex.
					/// To provide the correct fully noded semantics,
					/// the vertex must be added as a node as well.
					/// </summary>
					/// <param name="collapsedVertexIndexes"></param>
					void FindCollapsesFromInsertedNodes(IList ^collapsedVertexIndexes);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="ei0"></param>
					/// <param name="ei1"></param>
					/// <param name="collapsedVertexIndex"></param>
					/// <returns></returns>
					static bool FindCollapseIndex(SegmentNode ^ei0, SegmentNode ^ei1, array<int> ^collapsedVertexIndex);

					/// <summary>
					/// Creates new edges for all the edges that the intersections in this
					/// list split the parent edge into.
					/// Adds the edges to the provided argument list
					/// (this is so a single list can be used to accumulate all split edges
					/// for a set of <see cref="SegmentString" />s).
					/// </summary>
					/// <param name="edgeList"></param>
				public:
					void AddSplitEdges(IList ^edgeList);



					/// <summary>
					///  Create a new "split edge" with the section of points between
					/// (and including) the two intersections.
					/// The label for the new edge is the same as the label for the parent edge.
					/// </summary>
					/// <param name="ei0"></param>
					/// <param name="ei1"></param>
					/// <returns></returns>
				private:
					SegmentString ^CreateSplitEdge(SegmentNode ^ei0, SegmentNode ^ei1);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="outstream"></param>
				public:
					virtual void Write(System::IO::StreamWriter ^outstream);

				};

				/// <summary>
				/// INCOMPLETE!!!
				/// </summary>
				private ref class NodeVertexIterator : IEnumerator
				{
				private:
					initonly SegmentNodeList ^_nodeList;
					initonly SegmentString ^_edge;
					initonly IEnumerator ^_nodeIt;
					SegmentNode ^_currNode;
					SegmentNode ^_nextNode;
					int _currSegIndex = 0;

					NodeVertexIterator(SegmentNodeList ^nodeList);

				public:
					property int CurrSegIndex
					{
						int get();
					}

					property SegmentString ^Edge
					{
						SegmentString ^get();
					}

					property SegmentNodeList ^NodeList
					{
						SegmentNodeList ^get();
					}

				private:
					void ReadNextNode();

					/// <summary>
					/// Not implemented.
					/// </summary>
					/// <exception cref="NotSupportedException">This method is not implemented.</exception>
				public:
					[Obsolete("Not implemented!")]
					void Remove();

					/// <summary>
					/// Ottiene l'elemento corrente dell'insieme.
					/// </summary>
					/// <value></value>
					/// <returns>Elemento corrente nell'insieme.</returns>
					/// <exception cref="T:System.InvalidOperationException">L'enumeratore � posizionato prima del primo elemento o dopo l'ultimo elemento dell'insieme. </exception>
					property Object ^Current
					{
						virtual Object ^get() sealed;
					}

					/// <summary>
					/// Consente di spostare l'enumeratore all'elemento successivo dell'insieme.
					/// </summary>
					/// <returns>
					/// true se l'enumeratore � stato spostato correttamente in avanti in corrispondenza dell'elemento successivo; false se l'enumeratore ha raggiunto la fine dell'insieme.
					/// </returns>
					/// <exception cref="T:System.InvalidOperationException">L'insieme � stato modificato dopo la creazione dell'enumeratore. </exception>
					virtual bool MoveNext() sealed;

					/// <summary>
					/// Imposta l'enumeratore sulla propria posizione iniziale, ovvero prima del primo elemento nell'insieme.
					/// </summary>
					/// <exception cref="T:System.InvalidOperationException">L'insieme � stato modificato dopo la creazione dell'enumeratore. </exception>
					virtual void Reset() sealed;

				};

			}
		}
	}
}
