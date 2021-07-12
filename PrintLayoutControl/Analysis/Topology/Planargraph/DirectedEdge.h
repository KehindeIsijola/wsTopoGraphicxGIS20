#pragma once

#include "GraphComponent.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Analysis { namespace Topology { namespace Planargraph { ref class Edge; } } } }
namespace MapWindow { namespace Analysis { namespace Topology { namespace Planargraph { ref class Node; } } } }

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
using namespace System::Diagnostics;
using namespace System::Text;
using namespace System::IO;

using namespace MapWindow::Geometries;
using namespace MapWindow::GeometriesGraph;
using namespace MapWindow::Analysis::Topology::Algorithm;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Planargraph
			{
				/// <summary>
				/// Represents a directed edge in a <c>PlanarGraph</c>. A DirectedEdge may or
				/// may not have a reference to a parent Edge (some applications of
				/// planar graphs may not require explicit Edge objects to be created). Usually
				/// a client using a <c>PlanarGraph</c> will subclass <c>DirectedEdge</c>
				/// to add its own application-specific data and methods.    
				/// </summary>
				public ref class DirectedEdge : GraphComponent, IComparable
				{

					#pragma region Private Variables


				private:
					MapWindow::Analysis::Topology::Planargraph::Edge ^_parentEdge;
					Node ^_from;
					Node ^_to;
					Coordinate ^_p0, ^_p1;
					DirectedEdge ^_sym = nullptr; // optional
					bool _edgeDirection = false;
					int _quadrant = 0;
					double _angle = 0;


					#pragma endregion



					/// <summary>
					/// Returns a List containing the parent Edge (possibly null) for each of the given
					/// DirectedEdges.
					/// </summary>
					/// <param name="dirEdges"></param>
					/// <returns></returns>
				public:
					static IList ^ToEdges(IList ^dirEdges);



					/// <summary>
					/// Constructs a DirectedEdge connecting the <c>from</c> node to the
					/// <c>to</c> node.
					/// </summary>
					/// <param name="inFrom"></param>
					/// <param name="inTo"></param>
					/// <param name="directionPt">
					/// Specifies this DirectedEdge's direction (given by an imaginary
					/// line from the <c>from</c> node to <c>directionPt</c>).
					/// </param>
					/// <param name="inEdgeDirection">
					/// Whether this DirectedEdge's direction is the same as or
					/// opposite to that of the parent Edge (if any).
					/// </param>
					DirectedEdge(Node ^inFrom, Node ^inTo, Coordinate ^directionPt, bool inEdgeDirection);

					/// <summary>
					/// Returns this DirectedEdge's parent Edge, or null if it has none.
					/// Associates this DirectedEdge with an Edge (possibly null, indicating no associated
					/// Edge).
					/// </summary>
					property MapWindow::Analysis::Topology::Planargraph::Edge ^Edge
					{
						virtual MapWindow::Analysis::Topology::Planargraph::Edge ^get();
						virtual void set(MapWindow::Analysis::Topology::Planargraph::Edge ^value);

					}

					/// <summary>
					/// Returns 0, 1, 2, or 3, indicating the quadrant in which this DirectedEdge's
					/// orientation lies.
					/// </summary>
					property int Quadrant
					{
						virtual int get();
					}

					/// <summary>
					/// returns a point representing the starting point for a line being drawn
					/// in order to indicate the directed edges vector direction.
					/// </summary>
					property Coordinate ^StartPoint
					{
						virtual Coordinate ^get();
					}

					/// <summary>
					/// Returns a point to which an imaginary line is drawn from the from-node to
					/// specify this DirectedEdge's orientation.
					/// </summary>
					property Coordinate ^EndPoint
					{
						virtual Coordinate ^get();
					}

					/// <summary>
					/// Returns whether the direction of the parent Edge (if any) is the same as that
					/// of this Directed Edge.
					/// </summary>
					property bool EdgeDirection
					{
						virtual bool get();
					}

					/// <summary>
					/// Returns the node from which this DirectedEdge leaves.
					/// </summary>
					property Node ^FromNode
					{
						virtual Node ^get();
					}

					/// <summary>
					/// Returns the node to which this DirectedEdge goes.
					/// </summary>
					property Node ^ToNode
					{
						virtual Node ^get();
					}

					/// <summary>
					/// Returns the coordinate of the from-node.
					/// </summary>
					property Coordinate ^Coordinate
					{
						virtual Coordinate ^get();
					}

					/// <summary>
					/// Returns the angle that the start of this DirectedEdge makes with the
					/// positive x-axis, in radians.
					/// </summary>
					property double Angle
					{
						virtual double get();
					}

					/// <summary>
					/// Returns the symmetric DirectedEdge -- the other DirectedEdge associated with
					/// this DirectedEdge's parent Edge.
					/// Sets this DirectedEdge's symmetric DirectedEdge, which runs in the opposite
					/// direction.
					/// </summary>
					property DirectedEdge ^Sym
					{
						virtual DirectedEdge ^get();
						virtual void set(DirectedEdge ^value);
					}

					/// <summary>
					/// Returns 1 if this DirectedEdge has a greater angle with the
					/// positive x-axis than b", 0 if the DirectedEdges are collinear, and -1 otherwise.
					/// Using the obvious algorithm of simply computing the angle is not robust,
					/// since the angle calculation is susceptible to roundoff. A robust algorithm
					/// is:
					/// first compare the quadrants. If the quadrants are different, it it
					/// trivial to determine which vector is "greater".
					/// if the vectors lie in the same quadrant, the robust
					/// <c>RobustCGAlgorithms.ComputeOrientation(Coordinate, Coordinate, Coordinate)</c>
					/// function can be used to decide the relative orientation of the vectors.
					/// </summary>
					/// <param name="obj"></param>
					/// <returns></returns>
					virtual int CompareTo(Object ^obj);

					/// <summary>
					/// Returns 1 if this DirectedEdge has a greater angle with the
					/// positive x-axis than b", 0 if the DirectedEdges are collinear, and -1 otherwise.
					/// Using the obvious algorithm of simply computing the angle is not robust,
					/// since the angle calculation is susceptible to roundoff. A robust algorithm
					/// is:
					/// first compare the quadrants. If the quadrants are different, it it
					/// trivial to determine which vector is "greater".
					/// if the vectors lie in the same quadrant, the robust
					/// <c>RobustCGAlgorithms.ComputeOrientation(Coordinate, Coordinate, Coordinate)</c>
					/// function can be used to decide the relative orientation of the vectors.
					/// </summary>
					/// <param name="e"></param>
					/// <returns></returns>
					virtual int CompareDirection(DirectedEdge ^e);

					/// <summary>
					/// Writes a detailed string representation of this DirectedEdge to the given PrintStream.
					/// </summary>
					/// <param name="outstream"></param>
					virtual void Write(StreamWriter ^outstream);

					/// <summary>
					/// Tests whether this component has been removed from its containing graph.
					/// </summary>
					/// <value></value>
					property bool IsRemoved
					{
						virtual bool get() override;
					}

					/// <summary>
					/// Removes this directed edge from its containing graph.
					/// </summary>
				internal:
					void Remove();

					/// <summary>
					/// 
					/// </summary>
					/// <returns></returns>
				public:
					virtual String ^ToString() override;

				};
			}
		}
	}
}
