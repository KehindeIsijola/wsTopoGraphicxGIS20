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

using namespace MapWindow::Geometries;
using namespace MapWindow::GeometriesGraph;
using namespace MapWindow::Analysis::Topology::Algorithm;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Overlay
				{
					/// <summary>
					/// A ring of edges which may contain nodes of degree > 2.
					/// A MaximalEdgeRing may represent two different spatial entities:
					/// a single polygon possibly containing inversions (if the ring is oriented CW)
					/// a single hole possibly containing exversions (if the ring is oriented CCW)    
					/// If the MaximalEdgeRing represents a polygon,
					/// the interior of the polygon is strongly connected.
					/// These are the form of rings used to define polygons under some spatial data models.
					/// However, under the OGC SFS model, MinimalEdgeRings are required.
					/// A MaximalEdgeRing can be converted to a list of MinimalEdgeRings using the
					/// <c>BuildMinimalRings()</c> method.
					/// </summary>
					public ref class MaximalEdgeRing : EdgeRing
					{
						/// <summary>
						/// 
						/// </summary>
						/// <param name="start"></param>
						/// <param name="geometryFactory"></param>
					public:
						MaximalEdgeRing(DirectedEdge ^start, IGeometryFactory ^geometryFactory);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="de"></param>
						/// <returns></returns>
						virtual DirectedEdge ^GetNext(DirectedEdge ^de) override;

						/// <summary>
						/// 
						/// </summary>
						/// <param name="de"></param>
						/// <param name="er"></param>
						virtual void SetEdgeRing(DirectedEdge ^de, EdgeRing ^er) override;

						/// <summary> 
						/// For all nodes in this EdgeRing,
						/// link the DirectedEdges at the node to form minimalEdgeRings
						/// </summary>
						virtual void LinkDirectedEdgesForMinimalEdgeRings();

						/// <summary>
						/// 
						/// </summary>
						/// <returns></returns>
						virtual IList ^BuildMinimalRings();
					};
				}
			}
		}
	}
}
