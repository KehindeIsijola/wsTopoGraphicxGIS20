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
using namespace System::Collections::Generic;
using namespace System::Linq;
using namespace MapWindow::GeometriesGraph;
using namespace MapWindow::Analysis::Topology::Algorithm;
using namespace MapWindow::Geometries;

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
					/// Computes the raw offset curve for a
					/// single <c>Geometry</c> component (ring, line or point).
					/// A raw offset curve line is not noded -
					/// it may contain self-intersections (and usually will).
					/// The final buffer polygon is computed by forming a topological graph
					/// of all the noded raw curves and tracing outside contours.
					/// The points in the raw curve are rounded to the required precision model.
					/// </summary>
					public ref class OffsetCurveBuilder
					{
						/// <summary>
						/// The default number of facets into which to divide a fillet of 90 degrees.
						/// A value of 8 gives less than 2% max error in the buffer distance.
						/// For a max error smaller of 1%, use QS = 12
						/// </summary>
					public:
						static constexpr int DefaultQuadrantSegments = 8;

					private:
						initonly LineIntersector ^_li;

						/*
						* The angle quantum with which to approximate a fillet curve
						* (based on the input # of quadrant segments)
						*/
						initonly double _filletAngleQuantum;
						IList<Coordinate^> ^_ptList;
						double _distance = 0;
						initonly PrecisionModel ^_precisionModel;
						BufferStyles ^_endCapStyle = BufferStyles::CapRound;
						Coordinate ^_s0, ^_s1, ^_s2;
						initonly LineSegment ^_seg0 = gcnew LineSegment();
						initonly LineSegment ^_seg1 = gcnew LineSegment();
						initonly LineSegment ^_offset0 = gcnew LineSegment();
						initonly LineSegment ^_offset1 = gcnew LineSegment();
						Positions _side = (MapWindow::GeometriesGraph::Positions)0;


						/// <summary>
						/// 
						/// </summary>
						/// <param name="precisionModel"></param>
					public:
						OffsetCurveBuilder(PrecisionModel ^precisionModel);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="precisionModel"></param>
						/// <param name="quadrantSegments"></param>
						OffsetCurveBuilder(PrecisionModel ^precisionModel, int quadrantSegments);

						/// <summary>
						/// 
						/// </summary>
						property BufferStyles ^EndCapStyle
						{
							virtual BufferStyles ^get();
							virtual void set(BufferStyles ^value);
						}

						/// <summary>
						/// This method handles single points as well as lines.
						/// Lines are assumed to not be closed (the function will not
						/// fail for closed lines, but will generate superfluous line caps).
						/// </summary>
						/// <param name="inputPts"></param>
						/// <param name="distance"></param>
						/// <returns> A List of Coordinate[].</returns>
						virtual IList ^GetLineCurve(IList<Coordinate^> ^inputPts, double distance);

						/// <summary>
						/// This method handles the degenerate cases of single points and lines,
						/// as well as rings.
						/// </summary>
						/// <returns>A List of Coordinate[].</returns>
						virtual IList ^GetRingCurve(IList<Coordinate^> ^inputPts, Positions side, double distance);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="pts"></param>
						/// <returns></returns>
					private:
						static IList<Coordinate^> ^CopyCoordinates(IEnumerable<Coordinate^> ^pts);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="distance"></param>
						void Init(double distance);

						/// <summary>
						/// 
						/// </summary>
						property IList<Coordinate^> ^Coordinates
						{
							IList<Coordinate^> ^get();
						}

						/// <summary>
						/// 
						/// </summary>
						/// <param name="inputPts"></param>
						void ComputeLineBufferCurve(IList<Coordinate^> ^inputPts);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="inputPts"></param>
						/// <param name="side"></param>
						void ComputeRingBufferCurve(IList<Coordinate^> ^inputPts, Positions side);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="pt"></param>
						void AddPt(Coordinate ^pt);

						/// <summary>
						/// 
						/// </summary>
						void ClosePts();


						/// <summary>
						/// 
						/// </summary>
						/// <param name="s1"></param>
						/// <param name="s2"></param>
						/// <param name="side"></param>
						void InitSideSegments(Coordinate ^s1, Coordinate ^s2, Positions side);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="p"></param>
						/// <param name="addStartPoint"></param>
						void AddNextSegment(Coordinate ^p, bool addStartPoint);

						/// <summary>
						/// Add last offset point.
						/// </summary>
						void AddLastSegment();

						/// <summary>
						/// Compute an offset segment for an input segment on a given side and at a given distance.
						/// The offset points are computed in full double precision, for accuracy.
						/// </summary>
						/// <param name="seg">The segment to offset.</param>
						/// <param name="side">The side of the segment the offset lies on.</param>
						/// <param name="distance">The offset distance.</param>
						/// <param name="offset">The points computed for the offset segment.</param>
						static void ComputeOffsetSegment(ILineSegmentBase ^seg, Positions side, double distance, ILineSegmentBase ^offset);

						/// <summary>
						/// Add an end cap around point p1, terminating a line segment coming from p0.
						/// </summary>
						void AddLineEndCap(Coordinate ^p0, Coordinate ^p1);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="p">Base point of curve.</param>
						/// <param name="p0">Start point of fillet curve.</param>
						/// <param name="p1">Endpoint of fillet curve.</param>
						/// <param name="direction"></param>
						/// <param name="distance"></param>
						void AddFillet(Coordinate ^p, Coordinate ^p0, Coordinate ^p1, int direction, double distance);

						/// <summary>
						/// Adds points for a fillet.  The start and end point for the fillet are not added -
						/// the caller must add them if required.
						/// </summary>
						/// <param name="p"></param>
						/// <param name="startAngle"></param>
						/// <param name="endAngle"></param>
						/// <param name="direction">Is -1 for a CW angle, 1 for a CCW angle.</param>
						/// <param name="distance"></param>
						void AddFillet(Coordinate ^p, double startAngle, double endAngle, int direction, double distance);

						/// <summary>
						/// Adds a CW circle around a point.
						/// </summary>
						/// <param name="p"></param>
						/// <param name="distance"></param>
						void AddCircle(Coordinate ^p, double distance);

						/// <summary>
						/// Adds a CW square around a point
						/// </summary>
						/// <param name="p"></param>
						/// <param name="distance"></param>
						void AddSquare(Coordinate ^p, double distance);
					};
				}
			}
		}
	}
}
