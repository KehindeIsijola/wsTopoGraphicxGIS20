#pragma once

#include "RelateNodeFactory.h"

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
					/// Implements the simple graph of Nodes and EdgeEnd which is all that is
					/// required to determine topological relationships between Geometries.
					/// Also supports building a topological graph of a single Geometry, to
					/// allow verification of valid topology.    
					/// It is not necessary to create a fully linked
					/// PlanarGraph to determine relationships, since it is sufficient
					/// to know how the Geometries interact locally around the nodes.
					/// In fact, this is not even feasible, since it is not possible to compute
					/// exact intersection points, and hence the topology around those nodes
					/// cannot be computed robustly.
					/// The only Nodes that are created are for improper intersections;
					/// that is, nodes which occur at existing vertices of the Geometries.
					/// Proper intersections (e.g. ones which occur between the interior of line segments)
					/// have their topology determined implicitly, without creating a Node object
					/// to represent them.
					/// </summary>
					public ref class RelateNodeGraph
					{
					private:
						NodeMap ^nodes = gcnew NodeMap(gcnew RelateNodeFactory());

						/// <summary>
						/// 
						/// </summary>
					public:
						RelateNodeGraph();

						/// <summary>
						/// 
						/// </summary>
						/// <returns></returns>
						virtual IEnumerator ^GetNodeEnumerator();

						/// <summary>
						/// 
						/// </summary>
						/// <param name="geomGraph"></param>
						virtual void Build(GeometryGraph ^geomGraph);

						/// <summary>
						/// Insert nodes for all intersections on the edges of a Geometry.
						/// Label the created nodes the same as the edge label if they do not already have a label.
						/// This allows nodes created by either self-intersections or
						/// mutual intersections to be labelled.
						/// Endpoint nodes will already be labelled from when they were inserted.
						/// Precondition: edge intersections have been computed.
						/// </summary>
						/// <param name="geomGraph"></param>
						/// <param name="argIndex"></param>
						virtual void ComputeIntersectionNodes(GeometryGraph ^geomGraph, int argIndex);

						/// <summary>
						/// Copy all nodes from an arg point into this graph.
						/// The node label in the arg point overrides any previously computed
						/// label for that argIndex.
						/// (E.g. a node may be an intersection node with
						/// a computed label of Boundary,
						/// but in the original arg Geometry it is actually
						/// in the interior due to the Boundary Determination Rule).
						/// </summary>
						/// <param name="geomGraph"></param>
						/// <param name="argIndex"></param>
						virtual void CopyNodesAndLabels(GeometryGraph ^geomGraph, int argIndex);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="ee"></param>
						virtual void InsertEdgeEnds(IList ^ee);
					};
				}
			}
		}
	}
}
