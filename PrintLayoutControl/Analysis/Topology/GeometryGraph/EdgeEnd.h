#pragma once
#include "Edge.h"
#include "Label.h"
#include "Node.h"
#include "QuadrantOp.h"
#include "/TopoGraphicxGIS20/PrintLayoutControl/Analysis/Topology/Algorithm/CGAlgorithms.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace GeometriesGraph { ref class Edge; } }
namespace TopoGraphicxGIS { namespace GeometriesGraph { ref class Label; } }
namespace TopoGraphicxGIS { namespace GeometriesGraph { ref class Node; } }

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
using namespace System::Collections;
using namespace System::Text;
using namespace System::IO;


using namespace TopoGraphicxGIS::Analysis::Topology::Algorithm;
using namespace TopoGraphicxGIS::Analysis::Topology::Utilities;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace GeometriesGraph
	{
		/// <summary> 
		/// Models the end of an edge incident on a node.
		/// EdgeEnds have a direction
		/// determined by the direction of the ray from the initial
		/// point to the next point.
		/// EdgeEnds are IComparable under the ordering
		/// "a has a greater angle with the x-axis than b".
		/// This ordering is used to sort EdgeEnds around a node.
		/// </summary>
		public ref class EdgeEnd : IComparable
		{
			/// <summary>
			/// The parent edge of this edge end.
			/// </summary>
		private:
			TopoGraphicxGIS::GeometriesGraph::Edge ^_edge = nullptr;
			TopoGraphicxGIS::GeometriesGraph::Label ^_label = nullptr;
			TopoGraphicxGIS::GeometriesGraph::Node ^node; // the node this edge end originates at
			Geometries::Coordinate ^p0, ^p1; // points of initial line segment
			double dx = 0, dy = 0; // the direction vector for this edge from its starting point
			int quadrant = 0;

			/// <summary>
			/// 
			/// </summary>
			/// <param name="inEdge"></param>
		protected:
			EdgeEnd(TopoGraphicxGIS::GeometriesGraph::Edge ^inEdge);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="edge"></param>
			/// <param name="p0"></param>
			/// <param name="p1"></param>
		public:
			EdgeEnd(TopoGraphicxGIS::GeometriesGraph::Edge ^edge, Geometries::Coordinate ^p0, Geometries::Coordinate ^p1);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="edge"></param>
			/// <param name="p0"></param>
			/// <param name="p1"></param>
			/// <param name="inLabel"></param>
			EdgeEnd(TopoGraphicxGIS::GeometriesGraph::Edge ^edge, Geometries::Coordinate ^p0, Geometries::Coordinate ^p1, TopoGraphicxGIS::GeometriesGraph::Label ^inLabel);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="p0"></param>
			/// <param name="p1"></param>
		protected:
			virtual void Init(Geometries::Coordinate ^p0, Geometries::Coordinate ^p1);

			/// <summary>
			/// 
			/// </summary>
		public:
			property TopoGraphicxGIS::GeometriesGraph::Edge ^Edge
			{
				virtual TopoGraphicxGIS::GeometriesGraph::Edge ^get();
			protected:
				virtual void set(TopoGraphicxGIS::GeometriesGraph::Edge ^value);
			}

			/// <summary>
			/// 
			/// </summary>
			property TopoGraphicxGIS::GeometriesGraph::Label ^Label
			{
				virtual TopoGraphicxGIS::GeometriesGraph::Label ^get();
			protected:
				virtual void set(TopoGraphicxGIS::GeometriesGraph::Label ^value);
			}

			/// <summary>
			/// 
			/// </summary>
			property Geometries::Coordinate ^Coordinate
			{
				virtual Geometries::Coordinate ^get();
			}

			/// <summary>
			/// 
			/// </summary>
			property Geometries::Coordinate ^DirectedCoordinate
			{
				virtual Geometries::Coordinate ^get();
			}

			/// <summary>
			/// 
			/// </summary>
			property int Quadrant
			{
				virtual int get();
			}

			/// <summary>
			/// 
			/// </summary>
			property double Dx
			{
				virtual double get();
			}

			/// <summary>
			/// 
			/// </summary>
			property double Dy
			{
				virtual double get();
			}

			/// <summary>
			/// 
			/// </summary>
			property TopoGraphicxGIS::GeometriesGraph::Node ^Node
			{
				virtual TopoGraphicxGIS::GeometriesGraph::Node ^get();
				virtual void set(TopoGraphicxGIS::GeometriesGraph::Node ^value);
			}

			/// <summary>
			/// 
			/// </summary>
			/// <param name="obj"></param>
			/// <returns></returns>
			virtual int CompareTo(Object ^obj);

			/// <summary> 
			/// Implements the total order relation:
			/// a has a greater angle with the positive x-axis than b.
			/// Using the obvious algorithm of simply computing the angle is not robust,
			/// since the angle calculation is obviously susceptible to roundoff.
			/// A robust algorithm is:
			/// - first compare the quadrant.  If the quadrants
			/// are different, it it trivial to determine which vector is "greater".
			/// - if the vectors lie in the same quadrant, the computeOrientation function
			/// can be used to decide the relative orientation of the vectors.
			/// </summary>
			/// <param name="e"></param>
			virtual int CompareDirection(EdgeEnd ^e);

			/// <summary>
			/// Subclasses should override this if they are using labels
			/// </summary>
			virtual void ComputeLabel();

			/// <summary>
			/// 
			/// </summary>
			/// <param name="outstream"></param>
			virtual void Write(StreamWriter ^outstream);

			/// <summary>
			/// 
			/// </summary>
			/// <returns></returns>
			virtual String ^ToString() override;
		};
	}
}
