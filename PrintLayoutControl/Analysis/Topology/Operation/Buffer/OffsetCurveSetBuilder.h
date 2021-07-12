#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace Topology { namespace Operation { namespace Buffer { ref class OffsetCurveBuilder; } } } } }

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
using namespace MapWindow::Geometries;
using namespace MapWindow::GeometriesGraph;
using namespace MapWindow::Analysis::Topology::Algorithm;
using namespace MapWindow::Analysis::Topology::Noding;

namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Buffer
				{
					/// <summary>
					/// Creates all the raw offset curves for a buffer of a <c>Geometry</c>.
					/// Raw curves need to be noded together and polygonized to form the final buffer area.
					/// </summary>
					public ref class OffsetCurveSetBuilder
					{
					private:
						initonly IGeometry ^_inputGeom;
						initonly double _distance;
						initonly OffsetCurveBuilder ^_curveBuilder;
						initonly IList ^_curveList = gcnew ArrayList();

						/// <summary>
						/// 
						/// </summary>
						/// <param name="inputGeom"></param>
						/// <param name="distance"></param>
						/// <param name="curveBuilder"></param>
					public:
						OffsetCurveSetBuilder(IGeometry ^inputGeom, double distance, OffsetCurveBuilder ^curveBuilder);

						/// <summary>
						/// Computes the set of raw offset curves for the buffer.
						/// Each offset curve has an attached {Label} indicating
						/// its left and right location.
						/// </summary>
						/// <returns>A Collection of SegmentStrings representing the raw buffer curves.</returns>
						virtual IList ^GetCurves();

						/// <summary>
						/// 
						/// </summary>
						/// <param name="lineList"></param>
						/// <param name="leftLoc"></param>
						/// <param name="rightLoc"></param>
					private:
						void AddCurves(IEnumerable ^lineList, Locations ^leftLoc, Locations ^rightLoc);

						/// <summary>
						/// Creates a {SegmentString} for a coordinate list which is a raw offset curve,
						/// and adds it to the list of buffer curves.
						/// The SegmentString is tagged with a Label giving the topology of the curve.
						/// The curve may be oriented in either direction.
						/// If the curve is oriented CW, the locations will be:
						/// Left: Location.Exterior.
						/// Right: Location.Interior.
						/// </summary>
						void AddCurve(IList<Coordinate^> ^coord, Locations ^leftLoc, Locations ^rightLoc);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="g"></param>
						void Add(IGeometry ^g);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="gc"></param>
						void AddCollection(IGeometryCollection ^gc);

						/// <summary>
						/// Add a Point to the graph.
						/// </summary>
						/// <param name="p"></param>
						void AddPoint(IPoint ^p);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="line"></param>
						void AddLineString(ILineString ^line);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="p"></param>
						void AddPolygon(IPolygon ^p);

						/// <summary>
						/// Add an offset curve for a ring.
						/// The side and left and right topological location arguments
						/// assume that the ring is oriented CW.
						/// If the ring is in the opposite orientation,
						/// the left and right locations must be interchanged and the side flipped.
						/// </summary>
						/// <param name="coord">The coordinates of the ring (must not contain repeated points).</param>
						/// <param name="offsetDistance">The distance at which to create the buffer.</param>
						/// <param name="side">The side of the ring on which to construct the buffer line.</param>
						/// <param name="cwLeftLoc">The location on the L side of the ring (if it is CW).</param>
						/// <param name="cwRightLoc">The location on the R side of the ring (if it is CW).</param>
						void AddPolygonRing(IList<Coordinate^> ^coord, double offsetDistance, Positions side, Locations ^cwLeftLoc, Locations ^cwRightLoc);

						/// <summary>
						/// The ringCoord is assumed to contain no repeated points.
						/// It may be degenerate (i.e. contain only 1, 2, or 3 points).
						/// In this case it has no area, and hence has a minimum diameter of 0.
						/// </summary>
						/// <param name="ringCoord"></param>
						/// <param name="bufferDistance"></param>
						/// <returns></returns>
						bool IsErodedCompletely(IList<Coordinate^> ^ringCoord, double bufferDistance);

						/// <summary>
						/// Tests whether a triangular ring would be eroded completely by the given
						/// buffer distance.
						/// This is a precise test.  It uses the fact that the inner buffer of a
						/// triangle converges on the inCentre of the triangle (the point
						/// equidistant from all sides).  If the buffer distance is greater than the
						/// distance of the inCentre from a side, the triangle will be eroded completely.
						/// This test is important, since it removes a problematic case where
						/// the buffer distance is slightly larger than the inCentre distance.
						/// In this case the triangle buffer curve "inverts" with incorrect topology,
						/// producing an incorrect hole in the buffer.       
						/// </summary>
						/// <param name="triangleCoord"></param>
						/// <param name="bufferDistance"></param>
						/// <returns></returns>
						bool IsTriangleErodedCompletely(IList<Coordinate^> ^triangleCoord, double bufferDistance);
					};
				}
			}
		}
	}
}
