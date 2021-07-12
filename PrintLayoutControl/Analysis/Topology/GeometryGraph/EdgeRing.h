#pragma once

using namespace System;

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace GeometriesGraph { ref class DirectedEdge; } }
namespace MapWindow { namespace GeometriesGraph { ref class Label; } }
namespace MapWindow { namespace GeometriesGraph { ref class Edge; } }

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
using namespace MapWindow::Analysis::Topology::Algorithm;
using namespace MapWindow::Analysis::Topology::Utilities;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace GeometriesGraph
	{
		/// <summary>
		/// 
		/// </summary>
		public ref class EdgeRing abstract
		{



		private:
			DirectedEdge ^_startDe;


			int _maxNodeDegree = -1;
			initonly IList ^_edges = gcnew ArrayList(); // the DirectedEdges making up this EdgeRing
			initonly IList ^_pts = gcnew ArrayList();
			initonly MapWindow::GeometriesGraph::Label ^_label = gcnew Label(Locations::Null); // label stores the locations of each point on the face surrounded by this ring
			ILinearRing ^_ring; // the ring created for this EdgeRing
			bool _isHole = false;
			EdgeRing ^_shell; // if non-null, the ring is a hole and this EdgeRing is its containing shell
			initonly ArrayList ^_holes = gcnew ArrayList(); // a list of EdgeRings which are holes in this EdgeRing
			initonly IGeometryFactory ^_innerGeometryFactory;

			/// <summary>
			/// Gets the inner geometry factory
			/// </summary>
		protected:
			property IGeometryFactory ^InnerGeometryFactory
			{
				IGeometryFactory ^get();
			}

			/// <summary>
			/// 
			/// </summary>
			/// <param name="start"></param>
			/// <param name="geometryFactory"></param>
			EdgeRing(DirectedEdge ^start, IGeometryFactory ^geometryFactory);

			/// <summary>
			/// 
			/// </summary>
		public:
			property bool IsIsolated
			{
				virtual bool get();
			}

			/// <summary>
			/// 
			/// </summary>
			property bool IsHole
			{
				virtual bool get();
			}

			/// <summary>
			/// 
			/// </summary>
			/// <param name="i"></param>
			/// <returns></returns>
			virtual Coordinate ^GetCoordinate(int i);

			/// <summary>
			/// 
			/// </summary>
			property ILinearRing ^LinearRing
			{
				virtual ILinearRing ^get();
			}

			/// <summary>
			/// 
			/// </summary>
			property MapWindow::GeometriesGraph::Label ^Label
			{
				virtual MapWindow::GeometriesGraph::Label ^get();
			}

			/// <summary>
			/// 
			/// </summary>
			property bool IsShell
			{
				virtual bool get();
			}

			/// <summary>
			/// 
			/// </summary>
			property EdgeRing ^Shell
			{
				virtual EdgeRing ^get();
				virtual void set(EdgeRing ^value);
			}

			/// <summary>
			/// 
			/// </summary>
			/// <param name="ring"></param>
			virtual void AddHole(EdgeRing ^ring);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="geometryFactory"></param>
			/// <returns></returns>
			virtual IPolygon ^ToPolygon(IGeometryFactory ^geometryFactory);

			/// <summary>
			/// Compute a LinearRing from the point list previously collected.
			/// Test if the ring is a hole (i.e. if it is CCW) and set the hole flag
			/// accordingly.
			/// </summary>
			virtual void ComputeRing();

			/// <summary>
			/// 
			/// </summary>
			/// <param name="de"></param>
			/// <returns></returns>
			virtual DirectedEdge ^GetNext(DirectedEdge ^de) abstract;

			/// <summary>
			/// 
			/// </summary>
			/// <param name="de"></param>
			/// <param name="er"></param>
			virtual void SetEdgeRing(DirectedEdge ^de, EdgeRing ^er) abstract;

			/// <summary> 
			/// Returns the list of DirectedEdges that make up this EdgeRing.
			/// </summary>
			property IList ^Edges
			{
				virtual IList ^get();
			}

			/// <summary>
			/// The directed edge which starts the list of edges for this EdgeRing.
			/// </summary>
		protected:
			property DirectedEdge ^StartDe
			{
				DirectedEdge ^get();
				void set(DirectedEdge ^value);
			}

			/// <summary> 
			/// Collect all the points from the DirectedEdges of this ring into a contiguous list.
			/// </summary>
			/// <param name="start"></param>
			virtual void ComputePoints(DirectedEdge ^start);

			/// <summary>
			/// 
			/// </summary>
		public:
			property int MaxNodeDegree
			{
				virtual int get();
			}

			/// <summary>
			/// 
			/// </summary>
		private:
			void ComputeMaxNodeDegree();

			/// <summary>
			/// 
			/// </summary>
		public:
			virtual void SetInResult();

			/// <summary>
			/// 
			/// </summary>
			/// <param name="deLabel"></param>
		protected:
			virtual void MergeLabel(MapWindow::GeometriesGraph::Label ^deLabel);

			/// <summary> 
			/// Merge the RHS label from a DirectedEdge into the label for this EdgeRing.
			/// The DirectedEdge label may be null.  This is acceptable - it results
			/// from a node which is NOT an intersection node between the Geometries
			/// (e.g. the end node of a LinearRing).  In this case the DirectedEdge label
			/// does not contribute any information to the overall labelling, and is simply skipped.
			/// </summary>
			/// <param name="deLabel"></param>
			/// <param name="geomIndex"></param>
			virtual void MergeLabel(MapWindow::GeometriesGraph::Label ^deLabel, int geomIndex);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="edge"></param>
			/// <param name="isForward"></param>
			/// <param name="isFirstEdge"></param>
			virtual void AddPoints(Edge ^edge, bool isForward, bool isFirstEdge);

			/// <summary> 
			/// This method will cause the ring to be computed.
			/// It will also check any holes, if they have been assigned.
			/// </summary>
			/// <param name="p"></param>
		public:
			virtual bool ContainsPoint(Coordinate ^p);
		};
	}
}
