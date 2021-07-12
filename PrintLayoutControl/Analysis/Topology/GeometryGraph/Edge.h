#pragma once

#include "GraphComponent.h"
#include "EdgeIntersectionList.h"
#include "Depth.h"
#include "Label.h"
#include "Position.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace GeometriesGraph { ref class EdgeIntersectionList; } }
namespace TopoGraphicxGIS { namespace GeometriesGraph { ref class Depth; } }
namespace TopoGraphicxGIS { namespace GeometriesGraph { ref class Label; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The basic module for TopoGraphicxGIS version 6.0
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
// The Initial Developer to integrate this code into TopoGraphicxGIS 6.0 is Ted Dunsford.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Collections::Generic;
using namespace System::Text;
using namespace System::IO;
using namespace TopoGraphicxGIS::GeometriesGraph::Index;
using namespace TopoGraphicxGIS::Analysis::Topology::Algorithm;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace GeometriesGraph
	{
		/// <summary>
		/// 
		/// </summary>
		public ref class Edge : GraphComponent
		{

		private:
			IList<Coordinate^> ^_pts;

			Envelope ^_env;
			initonly TopoGraphicxGIS::GeometriesGraph::EdgeIntersectionList ^_eiList;

			String ^_name;
			MonotoneChainEdge ^_mce;
			bool _isIsolated = true;
			initonly TopoGraphicxGIS::GeometriesGraph::Depth ^_depth = gcnew Depth();
			int _depthDelta = 0; // the change in area depth from the R to Curve side of this edge

			/// <summary> 
			/// Updates an IM from the label for an edge.
			/// Handles edges from both L and A geometries.
			/// </summary>
			/// <param name="im"></param>
			/// <param name="label"></param>
		public:
			static void UpdateIM(TopoGraphicxGIS::GeometriesGraph::Label ^label, IntersectionMatrix ^im);



			/// <summary>
			/// 
			/// </summary>
			/// <param name="pts"></param>
			/// <param name="label"></param>
			Edge(IList<Coordinate^> ^pts, TopoGraphicxGIS::GeometriesGraph::Label ^label);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="pts"></param>
			Edge(IList<Coordinate^> ^pts);

			/// <summary>
			/// 
			/// </summary>
			property IList<Coordinate^> ^Points
			{
				virtual IList<Coordinate^> ^get();
				virtual void set(IList<Coordinate^> ^value);
			}

			/// <summary>
			/// 
			/// </summary>
			property int NumPoints
			{
				virtual int get();
			}

			/// <summary>
			/// 
			/// </summary>
			property String ^Name
			{
				virtual String ^get();
				virtual void set(String ^value);
			}

			/// <summary>
			/// 
			/// </summary>
			property IList<Coordinate^> ^Coordinates
			{
				virtual IList<Coordinate^> ^get();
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
			property Coordinate ^Coordinate
			{
				virtual Coordinate ^get() override;
				virtual void set(Coordinate ^value) override;
			}

			/// <summary>
			/// 
			/// </summary>
			property Envelope ^Envelope
			{
				virtual Envelope ^get();
			}

			/// <summary>
			/// 
			/// </summary>
			property TopoGraphicxGIS::GeometriesGraph::Depth ^Depth
			{
				virtual TopoGraphicxGIS::GeometriesGraph::Depth ^get();
			}

			/// <summary>
			/// The depthDelta is the change in depth as an edge is crossed from R to L.
			/// </summary>
			/// <returns>The change in depth as the edge is crossed from R to L.</returns>
			property int DepthDelta
			{
				virtual int get();
				virtual void set(int value);
			}

			/// <summary>
			/// 
			/// </summary>
			property int MaximumSegmentIndex
			{
				virtual int get();
			}

			/// <summary>
			/// 
			/// </summary>
			property TopoGraphicxGIS::GeometriesGraph::EdgeIntersectionList ^EdgeIntersectionList
			{
				virtual TopoGraphicxGIS::GeometriesGraph::EdgeIntersectionList ^get();
			}

			/// <summary>
			/// 
			/// </summary>
			property MonotoneChainEdge ^MonotoneChainEdge
			{
				virtual MonotoneChainEdge ^get();
			}

			/// <summary>
			/// 
			/// </summary>
			property bool IsClosed
			{
				virtual bool get();
			}

			/// <summary> 
			/// An Edge is collapsed if it is an Area edge and it consists of
			/// two segments which are equal and opposite (eg a zero-width V).
			/// </summary>
			property bool IsCollapsed
			{
				virtual bool get();
			}

			/// <summary>
			/// 
			/// </summary>
			property Edge ^CollapsedEdge
			{
				virtual Edge ^get();
			}

			/// <summary>
			/// 
			/// </summary>
			property bool Isolated
			{
				virtual bool get();
				virtual void set(bool value);
			}

			/// <summary>
			/// 
			/// </summary>
			property bool IsIsolated
			{
				virtual bool get() override;
			}

			/// <summary>
			/// Adds EdgeIntersections for one or both
			/// intersections found for a segment of an edge to the edge intersection list.
			/// </summary>
			/// <param name="li"></param>
			/// <param name="segmentIndex"></param>
			/// <param name="geomIndex"></param>
			virtual void AddIntersections(LineIntersector ^li, int segmentIndex, int geomIndex);

			/// <summary>
			/// Add an EdgeIntersection for intersection intIndex.
			/// An intersection that falls exactly on a vertex of the edge is normalized
			/// to use the higher of the two possible segmentIndexes.
			/// </summary>
			/// <param name="li"></param>
			/// <param name="segmentIndex"></param>
			/// <param name="geomIndex"></param>
			/// <param name="intIndex"></param>
			virtual void AddIntersection(LineIntersector ^li, int segmentIndex, int geomIndex, int intIndex);

			/// <summary>
			/// Update the IM with the contribution for this component.
			/// A component only contributes if it has a labelling for both parent geometries.
			/// </summary>
			/// <param name="im"></param>
			virtual void ComputeIM(IntersectionMatrix ^im) override;

			/// <summary>
			/// Equals is defined to be:
			/// e1 equals e2
			/// iff
			/// the coordinates of e1 are the same or the reverse of the coordinates in e2.
			/// </summary>
			/// <param name="o"></param>
			virtual bool Equals(Object ^o) override;

			/// <summary>
			/// Equals is defined to be:
			/// e1 equals e2
			/// iff
			/// the coordinates of e1 are the same or the reverse of the coordinates in e2.
			/// </summary>
			/// <param name="e"></param>
		protected:
			virtual bool Equals(Edge ^e);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="obj1"></param>
			/// <param name="obj2"></param>
			/// <returns></returns>
		public:
			static bool operator == (Edge ^obj1, Edge ^obj2);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="obj1"></param>
			/// <param name="obj2"></param>
			/// <returns></returns>
			static bool operator != (Edge ^obj1, Edge ^obj2);

			/// <summary>
			/// 
			/// </summary>
			/// <returns></returns>
			virtual int GetHashCode() override;

			/// <returns> 
			/// <c>true</c> if the coordinate sequences of the Edges are identical.
			/// </returns>
			/// <param name="e"></param>
			virtual bool IsPointwiseEqual(Edge ^e);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="outstream"></param>
			virtual void Write(StreamWriter ^outstream);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="outstream"></param>
			virtual void WriteReverse(StreamWriter ^outstream);

			/// <summary>
			/// 
			/// </summary>
			/// <returns></returns>
			virtual String ^ToString() override;
		};
	}
}
