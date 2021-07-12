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
using namespace MapWindow::Analysis::Topology::Algorithm;
using namespace MapWindow::Analysis::Topology::Utilities;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Noding
			{
				namespace Snapround
				{

					/// <summary>
					/// Implements a "hot pixel" as used in the Snap Rounding algorithm.
					/// A hot pixel contains the interior of the tolerance square and the boundary
					/// minus the top and right segments.
					/// The hot pixel operations are all computed in the integer domain
					/// to avoid rounding problems.
					/// </summary>
					public ref class HotPixel
					{
					private:
						LineIntersector ^li = nullptr;

						Coordinate ^pt = nullptr;
						Coordinate ^originalPt = nullptr;

						Coordinate ^p0Scaled = nullptr;
						Coordinate ^p1Scaled = nullptr;

						double scaleFactor = 0;

						double minx = 0;
						double maxx = 0;
						double miny = 0;
						double maxy = 0;

						/*
						 * The corners of the hot pixel, in the order:
						 *  10
						 *  23
						 */
						array<Coordinate^> ^corner = gcnew array<Coordinate^>(4);

						Envelope ^safeEnv = nullptr;

						/// <summary>
						/// Initializes a new instance of the <see cref="HotPixel"/> class.
						/// </summary>
						/// <param name="pt"></param>
						/// <param name="scaleFactor"></param>
						/// <param name="li"></param>
					public:
						HotPixel(Coordinate ^pt, double scaleFactor, LineIntersector ^li);

						/// <summary>
						/// 
						/// </summary>
						property Coordinate ^Coordinate
						{
							Coordinate ^get();
						}

						/// <summary>
						/// Returns a "safe" envelope that is guaranteed to contain the hot pixel.
						/// </summary>
						/// <returns></returns>
						Envelope ^GetSafeEnvelope();

						/// <summary>
						/// 
						/// </summary>
						/// <param name="pt"></param>
					private:
						void InitCorners(Coordinate ^pt);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="val"></param>
						/// <returns></returns>
						double Scale(double val);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="p0"></param>
						/// <param name="p1"></param>
						/// <returns></returns>
					public:
						bool Intersects(Coordinate ^p0, Coordinate ^p1);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="p"></param>
						/// <param name="pScaled"></param>
					private:
						void CopyScaled(Coordinate ^p, Coordinate ^pScaled);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="p0"></param>
						/// <param name="p1"></param>
						/// <returns></returns>
					public:
						bool IntersectsScaled(Coordinate ^p0, Coordinate ^p1);

						/// <summary>
						/// Tests whether the segment p0-p1 intersects the hot pixel tolerance square.
						/// Because the tolerance square point set is partially open (along the
						/// top and right) the test needs to be more sophisticated than
						/// simply checking for any intersection.  However, it
						/// can take advantage of the fact that because the hot pixel edges
						/// do not lie on the coordinate grid.  It is sufficient to check
						/// if there is at least one of:
						///  - a proper intersection with the segment and any hot pixel edge.
						///  - an intersection between the segment and both the left and bottom edges.
						///  - an intersection between a segment endpoint and the hot pixel coordinate.
						/// </summary>
						/// <param name="p0"></param>
						/// <param name="p1"></param>
						/// <returns></returns>
					private:
						bool IntersectsToleranceSquare(Coordinate ^p0, Coordinate ^p1);

						/// <summary>
						/// Test whether the given segment intersects
						/// the closure of this hot pixel.
						/// This is NOT the test used in the standard snap-rounding
						/// algorithm, which uses the partially closed tolerance square instead.
						/// This routine is provided for testing purposes only.
						/// </summary>
						/// <param name="p0"></param>
						/// <param name="p1"></param>
						/// <returns></returns>
						bool IntersectsPixelClosure(Coordinate ^p0, Coordinate ^p1);

					};
				}
			}
		}
	}
}
