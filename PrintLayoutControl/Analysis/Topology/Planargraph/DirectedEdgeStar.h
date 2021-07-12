#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace Topology { namespace Planargraph { ref class DirectedEdge; } } } }
namespace MapWindow { namespace Analysis { namespace Topology { namespace Planargraph { ref class Edge; } } } }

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
using namespace System::Text;

using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Planargraph
			{
				/// <summary>
				/// A sorted collection of <c>DirectedEdge</c>s which leave a <c>Node</c>
				/// in a <c>PlanarGraph</c>.
				/// </summary>
				public ref class DirectedEdgeStar
				{
					/// <summary>
					/// The underlying list of outgoing DirectedEdges.
					/// </summary>
				protected:
					IList ^outEdges = gcnew ArrayList();

				private:
					bool sorted = false;

					/// <summary>
					/// Constructs a DirectedEdgeStar with no edges.
					/// </summary>
				public:
					DirectedEdgeStar();

					/// <summary>
					/// Adds a new member to this DirectedEdgeStar.
					/// </summary>
					/// <param name="de"></param>
					virtual void Add(DirectedEdge ^de);

					/// <summary>
					/// Drops a member of this DirectedEdgeStar.
					/// </summary>
					/// <param name="de"></param>
					virtual void Remove(DirectedEdge ^de);

					/// <summary>
					/// Returns an Iterator over the DirectedEdges, in ascending order by angle with the positive x-axis.
					/// </summary>
					virtual IEnumerator ^GetEnumerator();

					/// <summary>
					/// Returns the number of edges around the Node associated with this DirectedEdgeStar.
					/// </summary>
					property int Degree
					{
						virtual int get();
					}

					/// <summary>
					/// Returns the coordinate for the node at wich this star is based.
					/// </summary>
					property Coordinate ^Coordinate
					{
						virtual Coordinate ^get();
					}

					/// <summary>
					/// Returns the DirectedEdges, in ascending order by angle with the positive x-axis.
					/// </summary>
					property IList ^Edges
					{
						virtual IList ^get();
					}

					/// <summary>
					/// 
					/// </summary>
				private:
					void SortEdges();

					/// <summary>
					/// Returns the zero-based index of the given Edge, after sorting in ascending order
					/// by angle with the positive x-axis.
					/// </summary>
					/// <param name="edge"></param>
					/// <returns></returns>
				public:
					virtual int GetIndex(Edge ^edge);

					/// <summary>
					/// Returns the zero-based index of the given DirectedEdge, after sorting in ascending order
					/// by angle with the positive x-axis.
					/// </summary>
					/// <param name="dirEdge"></param>
					/// <returns></returns>
					virtual int GetIndex(DirectedEdge ^dirEdge);

					/// <summary> 
					/// Returns the remainder when i is divided by the number of edges in this
					/// DirectedEdgeStar. 
					/// </summary>
					/// <param name="i"></param>
					/// <returns></returns>
					virtual int GetIndex(int i);

					/// <summary>
					/// Returns the DirectedEdge on the left-hand side of the given DirectedEdge (which
					/// must be a member of this DirectedEdgeStar). 
					/// </summary>
					/// <param name="dirEdge"></param>
					/// <returns></returns>
					virtual DirectedEdge ^GetNextEdge(DirectedEdge ^dirEdge);
				};
			}
		}
	}
}
