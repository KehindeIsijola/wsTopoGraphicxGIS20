#pragma once

using namespace System;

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

using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace MapWindow::Geometries;
using namespace MapWindow::GeometriesGraph;
using namespace MapWindow::Analysis::Topology::Algorithm;
using namespace MapWindow::Analysis::Topology::Utilities;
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
					/// A RightmostEdgeFinder find the DirectedEdge in a list which has the highest coordinate,
					/// and which is oriented L to R at that point. (I.e. the right side is on the RHS of the edge.)
					/// </summary>
					public ref class RightmostEdgeFinder sealed
					{
					private:
						int _minIndex = -1;
						Coordinate ^_minCoord;
						DirectedEdge ^_minDe;
						DirectedEdge ^_orientedDe;



						/// <summary>
						/// 
						/// </summary>
					public:
						property DirectedEdge ^Edge
						{
							DirectedEdge ^get();
						}

						/// <summary>
						/// 
						/// </summary>
						property Coordinate ^Coordinate
						{
							Coordinate ^get();
						}

						/// <summary>
						/// 
						/// </summary>
						/// <param name="dirEdgeList"></param>
						void FindEdge(IList ^dirEdgeList);

						/// <summary>
						/// 
						/// </summary>
					private:
						void FindRightmostEdgeAtNode();

						/// <summary>
						/// 
						/// </summary>
						void FindRightmostEdgeAtVertex();

						/// <summary>
						/// 
						/// </summary>
						/// <param name="de"></param>
						void CheckForRightmostCoordinate(DirectedEdge ^de);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="de"></param>
						/// <param name="index"></param>
						/// <returns></returns>
						Positions GetRightmostSide(DirectedEdge ^de, int index);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="de"></param>
						/// <param name="i"></param>
						/// <returns></returns>
						static Positions GetRightmostSideOfSegment(EdgeEnd ^de, int i);
					};
				}
			}
		}
	}
}
