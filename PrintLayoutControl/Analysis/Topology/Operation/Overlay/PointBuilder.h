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
					/// Constructs <c>Point</c>s from the nodes of an overlay graph.
					/// </summary>
					public ref class PointBuilder
					{
					private:
						OverlayOp ^op;
						IGeometryFactory ^geometryFactory;
						PointLocator ^ptLocator;

						/// <summary>
						/// 
						/// </summary>
						/// <param name="op"></param>
						/// <param name="geometryFactory"></param>
						/// <param name="ptLocator"></param>
					public:
						PointBuilder(OverlayOp ^op, IGeometryFactory ^geometryFactory, PointLocator ^ptLocator);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="opCode"></param>
						/// <returns>
						/// A list of the Points in the result of the specified overlay operation.
						/// </returns>
						virtual IList ^Build(SpatialFunctions opCode);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="opCode"></param>
						/// <returns></returns>
					private:
						IList ^CollectNodes(SpatialFunctions opCode);

						/// <summary>
						/// This method simplifies the resultant Geometry by finding and eliminating
						/// "covered" points.
						/// A point is covered if it is contained in another element Geometry
						/// with higher dimension (e.g. a point might be contained in a polygon,
						/// in which case the point can be eliminated from the resultant).
						/// </summary>
						/// <param name="resultNodeList"></param>
						/// <returns></returns>
						IList ^SimplifyPoints(IList ^resultNodeList);
					};
				}
			}
		}
	}
}
