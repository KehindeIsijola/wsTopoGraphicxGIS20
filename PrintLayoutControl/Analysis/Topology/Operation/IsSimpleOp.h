#pragma once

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

using namespace Iesi::Collections;


using namespace MapWindow::GeometriesGraph;
using namespace MapWindow::GeometriesGraph::Index;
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
				/// <summary>
				/// Tests whether a <c>Geometry</c> is simple.
				/// Only <c>Geometry</c>s whose definition allows them
				/// to be simple or non-simple are tested.  (E.g. Polygons must be simple
				/// by definition, so no test is provided.  To test whether a given Polygon is valid,
				/// use <c>Geometry.IsValid</c>)
				/// </summary>
				public ref class IsSimpleOp
				{
					/// <summary>
					/// 
					/// </summary>
				public:
					IsSimpleOp();

					/// <summary>
					/// 
					/// </summary>
					/// <param name="geom"></param>
					/// <returns></returns>
					virtual bool IsSimple(LineString ^geom);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="geom"></param>
					/// <returns></returns>
					virtual bool IsSimple(MultiLineString ^geom);

					/// <summary>
					/// A MultiPoint is simple if it has no repeated points.
					/// </summary>
					virtual bool IsSimple(MultiPoint ^mp);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="geom"></param>
					/// <returns></returns>
				private:
					bool IsSimpleLinearGeometry(Geometry ^geom);

					/// <summary>
					/// For all edges, check if there are any intersections which are NOT at an endpoint.
					/// The Geometry is not simple if there are intersections not at endpoints.
					/// </summary>
					/// <param name="graph"></param>
					bool HasNonEndpointIntersection(GeometryGraph ^graph);

					/// <summary>
					/// 
					/// </summary>
				public:
					ref class EndpointInfo
					{
					private:
						Coordinate ^pt;

						/// <summary>
						/// 
						/// </summary>
					public:
						property Coordinate ^Point
						{
							virtual Coordinate ^get();
							virtual void set(Coordinate ^value);
						}

					private:
						bool isClosed = false;

						/// <summary>
						/// 
						/// </summary>
					public:
						property bool IsClosed
						{
							virtual bool get();
							virtual void set(bool value);
						}

					private:
						int degree = 0;

						/// <summary>
						/// 
						/// </summary>
					public:
						property int Degree
						{
							virtual int get();
							virtual void set(int value);
						}

						/// <summary>
						/// 
						/// </summary>
						/// <param name="pt"></param>
						EndpointInfo(Coordinate ^pt);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="isClosed"></param>
						virtual void AddEndpoint(bool isClosed);
					};

					/// <summary> 
					/// Test that no edge intersection is the
					/// endpoint of a closed line.  To check this we compute the
					/// degree of each endpoint. The degree of endpoints of closed lines
					/// must be exactly 2.
					/// </summary>
					/// <param name="graph"></param>
				private:
					bool HasClosedEndpointIntersection(GeometryGraph ^graph);

					/// <summary>
					/// Add an endpoint to the map, creating an entry for it if none exists.
					/// </summary>
					/// <param name="endPoints"></param>
					/// <param name="p"></param>
					/// <param name="isClosed"></param>
					void AddEndpoint(IDictionary ^endPoints, Coordinate ^p, bool isClosed);
				};
			}
		}
	}
}
