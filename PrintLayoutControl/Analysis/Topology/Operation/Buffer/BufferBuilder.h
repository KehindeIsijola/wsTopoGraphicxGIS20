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


using namespace MapWindow::GeometriesGraph;
using namespace MapWindow::Analysis::Topology::Algorithm;
using namespace MapWindow::Analysis::Topology::Operation::Overlay;
using namespace MapWindow::Analysis::Topology::Noding;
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
					/// Builds the buffer point for a given input point and precision model.
					/// Allows setting the level of approximation for circular arcs,
					/// and the precision model in which to carry out the computation.
					/// When computing buffers in floating point double-precision
					/// it can happen that the process of iterated noding can fail to converge (terminate).
					/// In this case a TopologyException will be thrown.
					/// Retrying the computation in a fixed precision
					/// can produce more robust results.    
					/// </summary>
					public ref class BufferBuilder
					{
						/// <summary>
						/// Compute the change in depth as an edge is crossed from R to L.
						/// </summary>
						/// <param name="label"></param>
					private:
						static int DepthDelta(Label ^label);

						int quadrantSegments = OffsetCurveBuilder::DefaultQuadrantSegments;
						BufferStyles ^endCapStyle = BufferStyles::CapRound;

						PrecisionModel ^workingPrecisionModel = nullptr;
						INoder ^workingNoder = nullptr;
						IGeometryFactory ^geomFact = nullptr;
						PlanarGraph ^graph = nullptr;
						EdgeList ^edgeList = gcnew EdgeList();

						/// <summary> 
						/// Creates a new BufferBuilder.
						/// </summary>
					public:
						BufferBuilder();

						/// <summary>
						/// Gets/Sets the number of segments used to approximate a angle fillet.
						/// </summary>
						property int QuadrantSegments
						{
							virtual int get();
							virtual void set(int value);
						}

						/// <summary>
						/// Gets/Sets the precision model to use during the curve computation and noding,
						/// if it is different to the precision model of the Geometry.
						/// If the precision model is less than the precision of the Geometry precision model,
						/// the Geometry must have previously been rounded to that precision.
						/// </summary>
						property PrecisionModel ^WorkingPrecisionModel
						{
							virtual PrecisionModel ^get();
							virtual void set(PrecisionModel ^value);
						}

						/// <summary>
						/// 
						/// </summary>
						property BufferStyles ^EndCapStyle
						{
							virtual BufferStyles ^get();
							virtual void set(BufferStyles ^value);
						}

						/// <summary>
						/// 
						/// </summary>
						/// <param name="g"></param>
						/// <param name="distance"></param>
						/// <returns></returns>
						IGeometry ^Buffer(IGeometry ^g, double distance);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="precisionModel"></param>
						/// <returns></returns>
					private:
						INoder ^GetNoder(PrecisionModel ^precisionModel);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="bufferSegStrList"></param>
						/// <param name="precisionModel"></param>
						void ComputeNodedEdges(IList ^bufferSegStrList, PrecisionModel ^precisionModel);

						/// <summary>
						/// Inserted edges are checked to see if an identical edge already exists.
						/// If so, the edge is not inserted, but its label is merged
						/// with the existing edge.
						/// </summary>
						/// <param name="e"></param>
					protected:
						void InsertEdge(Edge ^e);

					private:
						IList ^CreateSubgraphs(PlanarGraph ^graph);

						/// <summary>
						/// Completes the building of the input subgraphs by depth-labelling them,
						/// and adds them to the <see cref="PolygonBuilder" />.
						/// The subgraph list must be sorted in rightmost-coordinate order.
						/// </summary>
						/// <param name="subgraphList">The subgraphs to build.</param>
						/// <param name="polyBuilder">The PolygonBuilder which will build the final polygons.</param>
						void BuildSubgraphs(IList ^subgraphList, PolygonBuilder ^polyBuilder);

					};
				}
			}
		}
	}
}
