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
using namespace MapWindow::Analysis::Topology::Planargraph;
using namespace MapWindow::Analysis::Topology::Utilities;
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
					/// A <c>com.vividsolutions.jts.planargraph.DirectedEdge</c> of a <c>LineMergeGraph</c>. 
					/// </summary>
					public ref class LineMergeDirectedEdge : DirectedEdge
					{
						/// <summary>
						/// Constructs a LineMergeDirectedEdge connecting the <c>from</c> node to the <c>to</c> node.
						/// </summary>
						/// <param name="from"></param>
						/// <param name="to"></param>
						/// <param name="directionPt">
						/// specifies this DirectedEdge's direction (given by an imaginary
						/// line from the <c>from</c> node to <c>directionPt</c>).
						/// </param>
						/// <param name="edgeDirection">
						/// whether this DirectedEdge's direction is the same as or
						/// opposite to that of the parent Edge (if any).
						/// </param>
					public:
						LineMergeDirectedEdge(Node ^from, Node ^to, Coordinate ^directionPt, bool edgeDirection);

						/// <summary>
						/// Returns the directed edge that starts at this directed edge's end point, or null
						/// if there are zero or multiple directed edges starting there.  
						/// </summary>
						property LineMergeDirectedEdge ^Next
						{
							virtual LineMergeDirectedEdge ^get();
						}
					};
				}
			}
		}
	}
}
