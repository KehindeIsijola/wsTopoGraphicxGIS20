#pragma once

#include "OffsetCurveBuilder.h"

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
using namespace MapWindow::Analysis::Topology::Precision;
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
					///// <summary>
					///// Buffer styles.
					///// </summary>
					//public enum BufferStyles
					//{
					//    /// <summary> 
					//    /// Specifies a round line buffer end cap endCapStyle (Default).
					//    /// </summary>/
					//    CapRound = 1,

					//    /// <summary> 
					//    /// Specifies a butt (or flat) line buffer end cap endCapStyle.
					//    /// </summary>
					//    CapButt = 2,

					//    /// <summary>
					//    /// Specifies a square line buffer end cap endCapStyle.
					//    /// </summary>
					//    CapSquare = 3,
					//}

					/// <summary>
					/// Computes the buffer of a point, for both positive and negative buffer distances.    
					/// In GIS, the buffer of a point is defined as
					/// the Minkowski sum or difference of the point
					/// with a circle with radius equal to the absolute value of the buffer distance.
					/// In the CAD/CAM world buffers are known as offset curves.
					/// Since true buffer curves may contain circular arcs,
					/// computed buffer polygons can only be approximations to the true point.
					/// The user can control the accuracy of the curve approximation by specifying
					/// the number of linear segments with which to approximate a curve.
					/// The end cap endCapStyle of a linear buffer may be specified. The
					/// following end cap styles are supported:
					/// <para>
					/// {CAP_ROUND} - the usual round end caps
					/// {CAP_BUTT} - end caps are truncated flat at the line ends
					/// {CAP_SQUARE} - end caps are squared off at the buffer distance beyond the line ends
					/// </para>
					/// The computation uses an algorithm involving iterated noding and precision reduction
					/// to provide a high degree of robustness.
					/// </summary>
					public ref class BufferOp
					{
						// NOTE: modified for "safe" assembly in Sql 2005
						// Const added!
					private:
						static constexpr int MaxPrecisionDigits = 12;

						/// <summary>
						/// Compute a reasonable scale factor to limit the precision of
						/// a given combination of Geometry and buffer distance.
						/// The scale factor is based on a heuristic.
						/// </summary>
						/// <param name="g">The Geometry being buffered.</param>
						/// <param name="distance">The buffer distance.</param>
						/// <param name="maxPrecisionDigits">The mzx # of digits that should be allowed by
						/// the precision determined by the computed scale factor.</param>
						/// <returns>A scale factor that allows a reasonable amount of precision for the buffer computation.</returns>
						static double PrecisionScaleFactor(IGeometry ^g, double distance, int maxPrecisionDigits);

						/// <summary>
						/// Computes the buffer of a point for a given buffer distance.
						/// </summary>
						/// <param name="g">The point to buffer.</param>
						/// <param name="distance">The buffer distance.</param>
						/// <returns> The buffer of the input point.</returns>
					public:
						static IGeometry ^Buffer(IGeometry ^g, double distance);

						/// <summary>
						/// Computes the buffer of a point for a given buffer distance,
						/// using the given Cap Style for borders of the point.
						/// </summary>
						/// <param name="g">The point to buffer.</param>
						/// <param name="distance">The buffer distance.</param>        
						/// <param name="endCapStyle">Cap Style to use for compute buffer.</param>
						/// <returns> The buffer of the input point.</returns>
						static IGeometry ^Buffer(Geometry ^g, double distance, BufferStyles ^endCapStyle);

						/// <summary>
						/// Computes the buffer for a point for a given buffer distance
						/// and accuracy of approximation.
						/// </summary>
						/// <param name="g">The point to buffer.</param>
						/// <param name="distance">The buffer distance.</param>
						/// <param name="quadrantSegments">The number of segments used to approximate a quarter circle.</param>
						/// <returns>The buffer of the input point.</returns>
						static IGeometry ^Buffer(Geometry ^g, double distance, int quadrantSegments);

						/// <summary>
						/// Computes the buffer for a point for a given buffer distance
						/// and accuracy of approximation.
						/// </summary>
						/// <param name="g">The point to buffer.</param>
						/// <param name="distance">The buffer distance.</param>
						/// <param name="quadrantSegments">The number of segments used to approximate a quarter circle.</param>
						/// <param name="endCapStyle">Cap Style to use for compute buffer.</param>
						/// <returns>The buffer of the input point.</returns>
						static IGeometry ^Buffer(IGeometry ^g, double distance, int quadrantSegments, BufferStyles ^endCapStyle);

					private:
						IGeometry ^argGeom;
						double distance = 0;
						int quadrantSegments = OffsetCurveBuilder::DefaultQuadrantSegments;
						BufferStyles ^endCapStyle = BufferStyles::CapRound;
						IGeometry ^resultGeometry = nullptr;
						TopologyException ^saveException; // debugging only

						/// <summary>
						/// Initializes a buffer computation for the given point.
						/// </summary>
						/// <param name="g">The point to buffer.</param>
					public:
						BufferOp(IGeometry ^g);

						/// <summary> 
						/// Specifies the end cap endCapStyle of the generated buffer.
						/// The styles supported are CapRound, CapButt, and CapSquare.
						/// The default is CapRound.
						/// </summary>
						property BufferStyles ^EndCapStyle
						{
							virtual BufferStyles ^get();
							virtual void set(BufferStyles ^value);
						}

						/// <summary>
						/// 
						/// </summary>
						property int QuadrantSegments
						{
							virtual int get();
							virtual void set(int value);
						}

						/// <summary>
						/// 
						/// </summary>
						/// <param name="distance"></param>
						/// <returns></returns>
						virtual IGeometry ^GetResultGeometry(double distance);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="distance"></param>
						/// <param name="quadrantSegments"></param>
						/// <returns></returns>
						virtual IGeometry ^GetResultGeometry(double distance, int quadrantSegments);

						/// <summary>
						/// 
						/// </summary>
					private:
						void ComputeGeometry();

						/// <summary>
						/// 
						/// </summary>
						void BufferOriginalPrecision();

						/// <summary>
						/// 
						/// </summary>
						/// <param name="precisionDigits"></param>
						void BufferFixedPrecision(int precisionDigits);
					};
				}
			}
		}
	}
}
