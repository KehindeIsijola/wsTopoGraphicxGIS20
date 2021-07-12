#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace Topology { namespace Operation { namespace Valid { ref class TopologyValidationError; } } } } }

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
using namespace System::Collections::Generic;
using namespace Iesi::Collections;
using namespace MapWindow::Analysis::Topology::Algorithm;
using namespace MapWindow::Analysis::Topology::Utilities;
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
				namespace Valid
				{
					/// <summary>
					/// Implements the algorithsm required to compute the <see cref="Geometry.IsValid" />
					/// method for <see cref="Geometry" />s.
					/// See the documentation for the various geometry types for a specification of validity.
					/// </summary>
					public ref class IsValidOp
					{
						/// <summary>
						/// Checks whether a coordinate is valid for processing.
						/// Coordinates are valid iff their x and y ordinates are in the
						/// range of the floating point representation.
						/// </summary>
						/// <param name="coord">The coordinate to validate.</param>
						/// <returns><c>true</c> if the coordinate is valid.</returns>
					public:
						static bool IsValidCoordinate(Coordinate ^coord);

						/// <summary>
						/// Find a point from the list of testCoords
						/// that is NOT a node in the edge for the list of searchCoords.
						/// </summary>
						/// <param name="testCoords"></param>
						/// <param name="searchRing"></param>
						/// <param name="graph"></param>
						/// <returns>The point found, or <c>null</c> if none found.</returns>
						static Coordinate ^FindPointNotNode(IList<Coordinate^> ^testCoords, ILinearRing ^searchRing, GeometryGraph ^graph);

					private:
						initonly Geometry ^parentGeometry; // the base Geometry to be validated

						/**
						 * If the following condition is TRUE JTS will validate inverted shells and exverted holes (the ESRI SDE model).
						 */
						bool _isSelfTouchingRingFormingHoleValid = false;
						TopologyValidationError ^_validErr;

						/// <summary>
						/// 
						/// </summary>
						/// <param name="parentGeometry"></param>
					public:
						IsValidOp(Geometry ^parentGeometry);

						/// <summary>
						/// <para>
						/// Gets/Sets whether polygons using Self-Touching Rings to form
						/// holes are reported as valid.
						/// If this flag is set, the following Self-Touching conditions
						/// are treated as being valid:
						/// - The shell ring self-touches to create a hole touching the shell.
						/// - A hole ring self-touches to create two holes touching at a point.
						/// </para>
						/// <para>
						/// The default (following the OGC SFS standard)
						/// is that this condition is not valid (<c>false</c>).
						/// </para>
						/// <para>
						/// This does not affect whether Self-Touching Rings
						/// disconnecting the polygon interior are considered valid
						/// (these are considered to be invalid under the SFS, and many other
						/// spatial models as well).
						/// This includes "bow-tie" shells,
						/// which self-touch at a single point causing the interior to be disconnected,
						/// and "C-shaped" holes which self-touch at a single point causing an island to be formed.
						/// </para>
						/// </summary>
						/// <value>States whether geometry with this condition is valid.</value>
						property bool IsSelfTouchingRingFormingHoleValid
						{
							bool get();
							void set(bool value);
						}

						/// <summary>
						/// 
						/// </summary>
						property bool IsValid
						{
							virtual bool get();
						}

						/// <summary>
						/// 
						/// </summary>
						property TopologyValidationError ^ValidationError
						{
							virtual TopologyValidationError ^get();
						}

						/// <summary>
						/// 
						/// </summary>
						/// <param name="g"></param>
					private:
						void CheckValid(IGeometry ^g);

						/// <summary>
						/// Checks validity of a Point.
						/// </summary>
						/// <param name="g"></param>
						void CheckValidCoordinates(IBasicGeometry ^g);

						/// <summary>
						/// Checks validity of a LineString.  
						/// Almost anything goes for lineStrings!
						/// </summary>
						/// <param name="g"></param>
						void CheckValidLineString(IGeometry ^g);

						/// <summary>
						/// Checks validity of a LinearRing.
						/// </summary>
						/// <param name="g"></param>
						void CheckValidRing(ILinearRing ^g);

						/// <summary>
						/// Checks the validity of a polygon and sets the validErr flag.
						/// </summary>
						/// <param name="g"></param>
						void CheckValidPolygon(IPolygon ^g);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="g"></param>
						void CheckValidMultipolygon(IMultiPolygon ^g);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="gc"></param>
						void CheckValidCollection(IGeometryCollection ^gc);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="coords"></param>
						void CheckInvalidCoordinates(IEnumerable<Coordinate^> ^coords);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="poly"></param>
						void CheckInvalidCoordinates(IPolygon ^poly);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="poly"></param>
						void CheckClosedRings(IPolygon ^poly);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="ring"></param>
						void CheckClosedRing(ILinearRing ^ring);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="graph"></param>
						void CheckTooFewPoints(GeometryGraph ^graph);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="graph"></param>
						void CheckConsistentArea(GeometryGraph ^graph);

						/// <summary>
						/// Check that there is no ring which self-intersects (except of course at its endpoints).
						/// This is required by OGC topology rules (but not by other models
						/// such as ESRI SDE, which allow inverted shells and exverted holes).
						/// </summary>
						/// <param name="graph"></param>
						void CheckNoSelfIntersectingRings(GeometryGraph ^graph);

						/// <summary>
						/// Check that a ring does not self-intersect, except at its endpoints.
						/// Algorithm is to count the number of times each node along edge occurs.
						/// If any occur more than once, that must be a self-intersection.
						/// </summary>
						void CheckNoSelfIntersectingRing(EdgeIntersectionList ^eiList);

						/// <summary>
						/// Tests that each hole is inside the polygon shell.
						/// This routine assumes that the holes have previously been tested
						/// to ensure that all vertices lie on the shell or inside it.
						/// A simple test of a single point in the hole can be used,
						/// provide the point is chosen such that it does not lie on the
						/// boundary of the shell.
						/// </summary>
						/// <param name="p">The polygon to be tested for hole inclusion.</param>
						/// <param name="graph">A GeometryGraph incorporating the polygon.</param>
						void CheckHolesInShell(IPolygon ^p, GeometryGraph ^graph);

						/// <summary>
						/// Tests that no hole is nested inside another hole.
						/// This routine assumes that the holes are disjoint.
						/// To ensure this, holes have previously been tested
						/// to ensure that:
						/// They do not partially overlap
						/// (checked by <c>checkRelateConsistency</c>).
						/// They are not identical
						/// (checked by <c>checkRelateConsistency</c>).
						/// </summary>
						void CheckHolesNotNested(IPolygon ^p, GeometryGraph ^graph);

						/// <summary>
						/// Tests that no element polygon is wholly in the interior of another element polygon.
						/// Preconditions:
						/// Shells do not partially overlap.
						/// Shells do not touch along an edge.
						/// No duplicate rings exists.
						/// This routine relies on the fact that while polygon shells may touch at one or
						/// more vertices, they cannot touch at ALL vertices.
						/// </summary>
						void CheckShellsNotNested(IGeometry ^mp, GeometryGraph ^graph);

						/// <summary>
						/// Check if a shell is incorrectly nested within a polygon.  This is the case
						/// if the shell is inside the polygon shell, but not inside a polygon hole.
						/// (If the shell is inside a polygon hole, the nesting is valid.)
						/// The algorithm used relies on the fact that the rings must be properly contained.
						/// E.g. they cannot partially overlap (this has been previously checked by
						/// <c>CheckRelateConsistency</c>).
						/// </summary>
						void CheckShellNotNested(LinearRing ^shell, Polygon ^p, GeometryGraph ^graph);

						/// <summary> 
						/// This routine checks to see if a shell is properly contained in a hole.
						/// It assumes that the edges of the shell and hole do not
						/// properly intersect.
						/// </summary>
						/// <param name="shell"></param>
						/// <param name="hole"></param>
						/// <param name="graph"></param>
						/// <returns>
						/// <c>null</c> if the shell is properly contained, or
						/// a Coordinate which is not inside the hole if it is not.
						/// </returns>
						static Coordinate ^CheckShellInsideHole(LinearRing ^shell, LinearRing ^hole, GeometryGraph ^graph);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="graph"></param>
						void CheckConnectedInteriors(GeometryGraph ^graph);
					};
				}
			}
		}
	}
}
