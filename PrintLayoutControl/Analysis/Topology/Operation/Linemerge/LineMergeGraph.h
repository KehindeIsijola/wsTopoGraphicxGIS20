#pragma once

using namespace System;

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


using namespace System::Collections::Generic;
using namespace MapWindow::Geometries;
using namespace MapWindow::Analysis::Topology::Planargraph;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Linemerge
				{
					/// <summary>
					/// A planar graph of edges that is analyzed to sew the edges together. The 
					/// <c>marked</c> flag on <c>com.vividsolutions.planargraph.Edge</c>s 
					/// and <c>com.vividsolutions.planargraph.Node</c>s indicates whether they have been
					/// logically deleted from the graph.
					/// </summary>
					public ref class LineMergeGraph : PlanarGraph
					{
						/// <summary>
						/// Adds an Edge, DirectedEdges, and Nodes for the given LineString representation
						/// of an edge. 
						/// </summary>
					public:
						virtual void AddEdge(LineString ^lineString);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="coordinate"></param>
						/// <returns></returns>
					private:
						Node ^GetNode(Coordinate ^coordinate);
					};
				}
			}
		}
	}
}
