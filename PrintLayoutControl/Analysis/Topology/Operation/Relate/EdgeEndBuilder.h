#pragma once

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
using namespace System::Diagnostics;

using namespace MapWindow::GeometriesGraph;
using namespace MapWindow::Geometries;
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
					/// <summary> 
					/// An EdgeEndBuilder creates EdgeEnds for all the "split edges"
					/// created by the intersections determined for an Edge.
					/// Computes the <c>EdgeEnd</c>s which arise from a noded <c>Edge</c>.
					/// </summary>
					public ref class EdgeEndBuilder
					{
						/// <summary>
						/// 
						/// </summary>
					public:
						EdgeEndBuilder();

						/// <summary>
						/// 
						/// </summary>
						/// <param name="edges"></param>
						/// <returns></returns>
						virtual IList ^ComputeEdgeEnds(IEnumerator ^edges);

						/// <summary>
						/// Creates stub edges for all the intersections in this
						/// Edge (if any) and inserts them into the graph.
						/// </summary>
						/// <param name="edge"></param>
						/// <param name="l"></param>
						virtual void ComputeEdgeEnds(Edge ^edge, IList ^l);

						/// <summary>
						/// Create a EdgeStub for the edge before the intersection eiCurr.
						/// The previous intersection is provided
						/// in case it is the endpoint for the stub edge.
						/// Otherwise, the previous point from the parent edge will be the endpoint.
						/// eiCurr will always be an EdgeIntersection, but eiPrev may be null.
						/// </summary>
						/// <param name="edge"></param>
						/// <param name="l"></param>
						/// <param name="eiCurr"></param>
						/// <param name="eiPrev"></param>
						virtual void CreateEdgeEndForPrev(Edge ^edge, IList ^l, EdgeIntersection ^eiCurr, EdgeIntersection ^eiPrev);

						/// <summary>
						/// Create a StubEdge for the edge after the intersection eiCurr.
						/// The next intersection is provided
						/// in case it is the endpoint for the stub edge.
						/// Otherwise, the next point from the parent edge will be the endpoint.
						/// eiCurr will always be an EdgeIntersection, but eiNext may be null.
						/// </summary>
						/// <param name="edge"></param>
						/// <param name="l"></param>
						/// <param name="eiCurr"></param>
						/// <param name="eiNext"></param>
						virtual void CreateEdgeEndForNext(Edge ^edge, IList ^l, EdgeIntersection ^eiCurr, EdgeIntersection ^eiNext);
					};
				}
			}
		}
	}
}
