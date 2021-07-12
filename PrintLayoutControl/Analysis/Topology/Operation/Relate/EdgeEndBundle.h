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
using namespace System::IO;

using namespace MapWindow::Geometries;
using namespace MapWindow::GeometriesGraph;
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
					/// A collection of EdgeStubs which obey the following invariant:
					/// They originate at the same node and have the same direction.
					/// Contains all <c>EdgeEnd</c>s which start at the same point and are parallel.
					/// </summary>
					public ref class EdgeEndBundle : EdgeEnd
					{
					private:
						IList ^edgeEnds = gcnew ArrayList();

						/// <summary>
						/// 
						/// </summary>
						/// <param name="e"></param>
					public:
						EdgeEndBundle(EdgeEnd ^e);



						/// <summary>
						/// 
						/// </summary>
						/// <returns></returns>
						virtual IEnumerator ^GetEnumerator();

						/// <summary>
						/// 
						/// </summary>
						property IList ^EdgeEnds
						{
							virtual IList ^get();
						}

						/// <summary>
						/// 
						/// </summary>
						/// <param name="e"></param>
						virtual void Insert(EdgeEnd ^e);

						/// <summary>
						/// This computes the overall edge label for the set of
						/// edges in this EdgeStubBundle.  It essentially merges
						/// the ON and side labels for each edge. 
						/// These labels must be compatible
						/// </summary>
						virtual void ComputeLabel() override;

						/// <summary>
						/// Compute the overall ON location for the list of EdgeStubs.
						/// (This is essentially equivalent to computing the self-overlay of a single Geometry)
						/// edgeStubs can be either on the boundary (eg Polygon edge)
						/// OR in the interior (e.g. segment of a LineString)
						/// of their parent Geometry.
						/// In addition, GeometryCollections use the mod-2 rule to determine
						/// whether a segment is on the boundary or not.
						/// Finally, in GeometryCollections it can still occur that an edge is both
						/// on the boundary and in the interior (e.g. a LineString segment lying on
						/// top of a Polygon edge.) In this case as usual the Boundary is given precendence.
						/// These observations result in the following rules for computing the ON location:
						///  if there are an odd number of Bdy edges, the attribute is Bdy
						///  if there are an even number >= 2 of Bdy edges, the attribute is Int
						///  if there are any Int edges, the attribute is Int
						///  otherwise, the attribute is Null.
						/// </summary>
						/// <param name="geomIndex"></param>
					private:
						void ComputeLabelOn(int geomIndex);

						/// <summary>
						/// Compute the labelling for each side
						/// </summary>
						/// <param name="geomIndex"></param>
						void ComputeLabelSides(int geomIndex);

						/// <summary>
						/// To compute the summary label for a side, the algorithm is:
						/// FOR all edges
						/// IF any edge's location is Interior for the side, side location = Interior
						/// ELSE IF there is at least one Exterior attribute, side location = Exterior
						/// ELSE  side location = Null
						/// Note that it is possible for two sides to have apparently contradictory information
						/// i.e. one edge side may indicate that it is in the interior of a point, while
						/// another edge side may indicate the exterior of the same point.  This is
						/// not an incompatibility - GeometryCollections may contain two Polygons that touch
						/// along an edge.  This is the reason for Interior-primacy rule above - it
						/// results in the summary label having the Geometry interior on both sides.
						/// </summary>
						/// <param name="geomIndex"></param>
						/// <param name="side"></param>
						void ComputeLabelSide(int geomIndex, Positions side);

						/// <summary>
						/// Update the IM with the contribution for the computed label for the EdgeStubs.
						/// </summary>
						/// <param name="im"></param>
					public:
						virtual void UpdateIM(IntersectionMatrix ^im);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="outstream"></param>
						virtual void Write(StreamWriter ^outstream) override;
					};
				}
			}
		}
	}
}
