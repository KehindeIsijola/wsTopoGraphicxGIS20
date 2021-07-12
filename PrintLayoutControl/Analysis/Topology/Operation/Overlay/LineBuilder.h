#pragma once

#include "OverlayOp.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace Topology { namespace Operation { namespace Overlay { ref class OverlayOp; } } } } }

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


using namespace MapWindow::GeometriesGraph;
using namespace MapWindow::Analysis::Topology::Algorithm;
using namespace MapWindow::Analysis::Topology::Utilities;

using namespace MapWindow::Geometries;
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
					/// Forms NTS LineStrings out of a the graph of <c>DirectedEdge</c>s
					/// created by an <c>OverlayOp</c>.
					/// </summary>
					public ref class LineBuilder
					{
					private:
						OverlayOp ^op;
						IGeometryFactory ^geometryFactory;
						PointLocator ^ptLocator;

						IList ^lineEdgesList = gcnew ArrayList();
						IList ^resultLineList = gcnew ArrayList();

						/// <summary>
						/// 
						/// </summary>
						/// <param name="op"></param>
						/// <param name="geometryFactory"></param>
						/// <param name="ptLocator"></param>
					public:
						LineBuilder(OverlayOp ^op, IGeometryFactory ^geometryFactory, PointLocator ^ptLocator);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="opCode"></param>
						/// <returns>
						/// A list of the LineStrings in the result of the specified overlay operation.
						/// </returns>
						virtual IList ^Build(SpatialFunctions opCode);

						/// <summary>
						/// Find and mark L edges which are "covered" by the result area (if any).
						/// L edges at nodes which also have A edges can be checked by checking
						/// their depth at that node.
						/// L edges at nodes which do not have A edges can be checked by doing a
						/// point-in-polygon test with the previously computed result areas.
						/// </summary>
					private:
						void FindCoveredLineEdges();

						/// <summary>
						/// 
						/// </summary>
						/// <param name="opCode"></param>
						void CollectLines(SpatialFunctions opCode);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="de"></param>
						/// <param name="opCode"></param>
						/// <param name="edges"></param>
					public:
						void CollectLineEdge(DirectedEdge ^de, SpatialFunctions opCode, IList ^edges);

						/// <summary>
						/// Collect edges from Area inputs which should be in the result but
						/// which have not been included in a result area.
						/// This happens ONLY:
						/// during an intersection when the boundaries of two
						/// areas touch in a line segment
						/// OR as a result of a dimensional collapse.
						/// </summary>
						/// <param name="de"></param>
						/// <param name="opCode"></param>
						/// <param name="edges"></param>
						virtual void CollectBoundaryTouchEdge(DirectedEdge ^de, SpatialFunctions opCode, IList ^edges);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="opCode"></param>
					private:
						void BuildLines(SpatialFunctions opCode);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="edgesList"></param>
						void LabelIsolatedLines(IList ^edgesList);

						/// <summary>
						/// Label an isolated node with its relationship to the target point.
						/// </summary>
						/// <param name="e"></param>
						/// <param name="targetIndex"></param>
						void LabelIsolatedLine(Edge ^e, int targetIndex);
					};
				}
			}
		}
	}
}
