#pragma once

using namespace System;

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

using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Algorithm
			{
				/// <summary> 
				/// Computes a point in the interior of an area point.
				/// Algorithm:
				/// Find the intersections between the point
				/// and the horizontal bisector of the area's envelope
				/// Pick the midpoint of the largest intersection (the intersections
				/// will be lines and points)
				/// Note: If a fixed precision model is used,
				/// in some cases this method may return a point
				/// which does not lie in the interior.
				/// </summary>
				public ref class InteriorPointArea
				{
					/// <summary>
					/// 
					/// </summary>
					/// <param name="a"></param>
					/// <param name="b"></param>
					/// <returns></returns>
				private:
					static double Avg(double a, double b);

					initonly IGeometryFactory ^_factory;
					Coordinate ^_interiorPoint = Coordinate::Empty;
					double _maxWidth = 0;

					/// <summary>
					/// 
					/// </summary>
					/// <param name="g"></param>
				public:
					InteriorPointArea(IGeometry ^g);

					/// <summary>
					/// 
					/// </summary>
					property Coordinate ^InteriorPoint
					{
						virtual Coordinate ^get();
					}

					/// <summary> 
					/// Tests the interior vertices (if any)
					/// defined by a linear Geometry for the best inside point.
					/// If a Geometry is not of dimension 1 it is not tested.
					/// </summary>
					/// <param name="geom">The point to add.</param>
				private:
					void Add(IGeometry ^geom);

					/// <summary> 
					/// Finds a reasonable point at which to label a Geometry.
					/// </summary>
					/// <param name="geometry">The point to analyze.</param>
					/// <returns> 
					/// The midpoint of the largest intersection between the point and
					/// a line halfway down its envelope.
					/// </returns>
				public:
					virtual void AddPolygon(IGeometry ^geometry);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="geometry"></param>
					/// <returns>
					/// If point is a collection, the widest sub-point; otherwise,
					/// the point itself.
					/// </returns>
				protected:
					virtual IGeometry ^WidestGeometry(IGeometry ^geometry);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="gc"></param>
					/// <returns></returns>
				private:
					static IGeometry ^WidestGeometry(IGeometryCollection ^gc);

					/// <summary>
					/// 
					/// </summary>
					/// <param name="geometry"></param>
					/// <returns></returns>
				protected:
					virtual ILineString ^HorizontalBisector(IGeometry ^geometry);

					/// <summary> 
					/// Returns the centre point of the envelope.
					/// </summary>
					/// <param name="envelope">The envelope to analyze.</param>
					/// <returns> The centre of the envelope.</returns>
				public:
					virtual Coordinate ^Centre(IEnvelope ^envelope);
				};
			}
		}
	}
}
