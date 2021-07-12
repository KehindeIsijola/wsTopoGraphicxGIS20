#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace Topology { namespace Operation { namespace Polygonize { ref class LineStringAdder; } } } } }
namespace MapWindow { namespace Analysis { namespace Topology { namespace Operation { namespace Polygonize { ref class PolygonizeGraph; } } } } }
namespace MapWindow { namespace Analysis { namespace Topology { namespace Operation { namespace Polygonize { ref class EdgeRing; } } } } }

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
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Polygonize
				{
					/// <summary>
					/// Polygonizes a set of Geometrys which contain linework that
					/// represents the edges of a planar graph.
					/// Any dimension of Geometry is handled - the constituent linework is extracted
					/// to form the edges.
					/// The edges must be correctly noded; that is, they must only meet
					/// at their endpoints.  The Polygonizer will still run on incorrectly noded input
					/// but will not form polygons from incorrected noded edges.
					/// The Polygonizer reports the follow kinds of errors:
					/// Dangles - edges which have one or both ends which are not incident on another edge endpoint
					/// Cut Edges - edges which are connected at both ends but which do not form part of polygon
					/// Invalid Ring Lines - edges which form rings which are invalid
					/// (e.g. the component lines contain a self-intersection).
					/// </summary>
					public ref class Polygonizer
					{
						#pragma region Private Variables

					private:
						LineStringAdder ^_lineStringAdder = nullptr; // Default adder
						IList ^_dangles = gcnew ArrayList();
						PolygonizeGraph ^_graph;
						IList ^_cutEdges = gcnew ArrayList();
						IList ^_invalidRingLines = gcnew ArrayList();
						IList ^_holeList = nullptr;
						IList ^_shellList = nullptr;
						IList ^_polyList = nullptr;

						#pragma endregion






						/// <summary>
						/// Create a polygonizer with the same {GeometryFactory}
						/// as the input <c>Geometry</c>s.
						/// </summary>
					public:
						Polygonizer();

						/// <summary>
						/// Add a collection of geometries to be polygonized.
						/// May be called multiple times.
						/// Any dimension of Geometry may be added;
						/// the constituent linework will be extracted and used.
						/// </summary>
						/// <param name="geomList">A list of <c>Geometry</c>s with linework to be polygonized.</param>
						virtual void Add(IList ^geomList);

						/// <summary>
						/// Add a point to the linework to be polygonized.
						/// May be called multiple times.
						/// Any dimension of Geometry may be added;
						/// the constituent linework will be extracted and used
						/// </summary>
						/// <param name="g">A <c>Geometry</c> with linework to be polygonized.</param>
						virtual void Add(IGeometry ^g);

						/// <summary>
						/// Add a linestring to the graph of polygon edges.
						/// </summary>
						/// <param name="line">The <c>LineString</c> to add.</param>
					private:
						void Add(LineString ^line);

						/// <summary>
						/// Compute and returns the list of polygons formed by the polygonization.
						/// </summary>        
					public:
						property IList ^Polygons
						{
							virtual IList ^get();
						}

						/// <summary> 
						/// Compute and returns the list of dangling lines found during polygonization.
						/// </summary>
						property IList ^Dangles
						{
							virtual IList ^get();
						protected:
							virtual void set(IList ^value);
						}

						/// <summary>
						/// Compute and returns the list of cut edges found during polygonization.
						/// </summary>
						property IList ^CutEdges
						{
							virtual IList ^get();
						protected:
							virtual void set(IList ^value);
						}

						/// <summary>
						/// Compute and returns the list of lines forming invalid rings found during polygonization.
						/// </summary>
						property IList ^InvalidRingLines
						{
							virtual IList ^get();
						protected:
							virtual void set(IList ^value);
						}

						/// <summary>
						/// Perform the polygonization, if it has not already been carried out.
						/// </summary>
					private:
						void Polygonize();

						/// <summary>
						/// 
						/// </summary>
						/// <param name="edgeRingList"></param>
						/// <param name="validEdgeRingList"></param>
						/// <param name="invalidRingList"></param>
						void FindValidRings(IList ^edgeRingList, IList ^validEdgeRingList, IList ^invalidRingList);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="edgeRingList"></param>
						void FindShellsAndHoles(IList ^edgeRingList);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="holeList"></param>
						/// <param name="shellList"></param>
						static void AssignHolesToShells(IList ^holeList, IList ^shellList);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="holeER"></param>
						/// <param name="shellList"></param>
						static void AssignHoleToShell(EdgeRing ^holeER, IList ^shellList);
					};
				}
			}
		}
	}
}
