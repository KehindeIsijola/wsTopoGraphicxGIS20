#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace Topology { namespace Operation { namespace Linemerge { ref class LineMergeGraph; } } } } }
namespace MapWindow { namespace Analysis { namespace Topology { namespace Operation { namespace Linemerge { ref class EdgeString; } } } } }
namespace MapWindow { namespace Analysis { namespace Topology { namespace Operation { namespace Linemerge { ref class LineMergeDirectedEdge; } } } } }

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
using namespace MapWindow::Analysis::Topology::Planargraph;
using namespace MapWindow::Analysis::Topology::Utilities;

namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Linemerge
				{
					/// <summary>
					/// Sews together a set of fully noded LineStrings. Sewing stops at nodes of degree 1
					/// or 3 or more -- the exception is an isolated loop, which only has degree-2 nodes,
					/// in which case a node is simply chosen as a starting point. The direction of each
					/// merged LineString will be that of the majority of the LineStrings from which it
					/// was derived.
					/// Any dimension of Geometry is handled -- the constituent linework is extracted to 
					/// form the edges. The edges must be correctly noded; that is, they must only meet
					/// at their endpoints.  The LineMerger will still run on incorrectly noded input
					/// but will not form polygons from incorrected noded edges.
					/// </summary>
					public ref class LineMerger
					{
						/// <summary>
						/// 
						/// </summary>
					private:
						ref class AnonymousGeometryComponentFilterImpl : IGeometryComponentFilter
						{
						private:
							LineMerger ^container = nullptr;

							/// <summary>
							/// 
							/// </summary>
							/// <param name="container"></param>
						public:
							AnonymousGeometryComponentFilterImpl(LineMerger ^container);

							/// <summary>
							/// 
							/// </summary>
							/// <param name="component"></param>
							virtual void Filter(IGeometry ^component);
						};

						/// <summary>
						/// Adds a collection of Geometries to be processed. May be called multiple times.
						/// Any dimension of Geometry may be added; the constituent linework will be
						/// extracted.
						/// </summary>
						/// <param name="geometries"></param>
					public:
						virtual void Add(IList ^geometries);

					private:
						LineMergeGraph ^graph = gcnew LineMergeGraph();
						IList ^mergedLineStrings = nullptr;
						IList ^edgeStrings = nullptr;
						IGeometryFactory ^factory = nullptr;

						/// <summary>
						/// Adds a Geometry to be processed. May be called multiple times.
						/// Any dimension of Geometry may be added; the constituent linework will be
						/// extracted.
						/// </summary>
						/// <param name="geometry"></param>
					public:
						virtual void Add(Geometry ^geometry);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="lineString"></param>
					private:
						void Add(LineString ^lineString);

						/// <summary>
						/// 
						/// </summary>
						void Merge();

						/// <summary>
						/// 
						/// </summary>
						void BuildEdgeStringsForObviousStartNodes();

						/// <summary>
						/// 
						/// </summary>
						void BuildEdgeStringsForIsolatedLoops();

						/// <summary>
						/// 
						/// </summary>
						void BuildEdgeStringsForUnprocessedNodes();

						/// <summary>
						/// 
						/// </summary>
						void BuildEdgeStringsForNonDegree2Nodes();

						/// <summary>
						/// 
						/// </summary>
						/// <param name="node"></param>
						void BuildEdgeStringsStartingAt(Node ^node);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="start"></param>
						/// <returns></returns>
						EdgeString ^BuildEdgeStringStartingWith(LineMergeDirectedEdge ^start);

						/// <summary>
						/// Returns the LineStrings built by the merging process.
						/// </summary>
					public:
						property IList ^MergedLineStrings
						{
							virtual IList ^get();
						}
					};
				}
			}
		}
	}
}
