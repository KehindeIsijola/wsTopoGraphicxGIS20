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
using namespace MapWindow::GeometriesGraph::Index;
using namespace MapWindow::Analysis::Topology::Operation;
using namespace MapWindow::Analysis::Topology::Algorithm;
using namespace MapWindow::Analysis::Topology::Operation::Relate;

namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Valid
				{
					/// <summary> 
					/// Checks that a {GeometryGraph} representing an area
					/// (a <c>Polygon</c> or <c>MultiPolygon</c> )
					/// is consistent with the SFS semantics for area geometries.
					/// Checks include:
					/// Testing for rings which self-intersect (both properly and at nodes).
					/// Testing for duplicate rings.
					/// If an inconsistency if found the location of the problem is recorded.
					/// </summary>
					public ref class ConsistentAreaTester
					{
					private:
						initonly LineIntersector ^li = gcnew RobustLineIntersector();
						GeometryGraph ^geomGraph;
						RelateNodeGraph ^nodeGraph = gcnew RelateNodeGraph();

						// the intersection point found (if any)
						Coordinate ^invalidPoint;

						/// <summary>
						/// 
						/// </summary>
						/// <param name="geomGraph"></param>
					public:
						ConsistentAreaTester(GeometryGraph ^geomGraph);

						/// <summary>
						/// Returns the intersection point, or <c>null</c> if none was found.
						/// </summary>        
						property Coordinate ^InvalidPoint
						{
							virtual Coordinate ^get();
						}

						/// <summary>
						/// 
						/// </summary>
						property bool IsNodeConsistentArea
						{
							virtual bool get();
						}

						/// <summary>
						/// Check all nodes to see if their labels are consistent.
						/// If any are not, return false.
						/// </summary>
					private:
						property bool IsNodeEdgeAreaLabelsConsistent
						{
							bool get();
						}

						/// <summary>
						/// Checks for two duplicate rings in an area.
						/// Duplicate rings are rings that are topologically equal
						/// (that is, which have the same sequence of points up to point order).
						/// If the area is topologically consistent (determined by calling the
						/// <c>isNodeConsistentArea</c>,
						/// duplicate rings can be found by checking for EdgeBundles which contain more than one EdgeEnd.
						/// (This is because topologically consistent areas cannot have two rings sharing
						/// the same line segment, unless the rings are equal).
						/// The start point of one of the equal rings will be placed in invalidPoint.
						/// Returns <c>true</c> if this area Geometry is topologically consistent but has two duplicate rings.
						/// </summary>
					public:
						property bool HasDuplicateRings
						{
							virtual bool get();
						}
					};
				}
			}
		}
	}
}
