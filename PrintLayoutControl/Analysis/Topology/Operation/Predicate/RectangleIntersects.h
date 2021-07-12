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

using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace MapWindow::Analysis::Topology::Algorithm;
using namespace MapWindow::Geometries;
using namespace MapWindow::Geometries::Utilities;

namespace MapWindow
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Operation
			{
				namespace Predicate
				{
					/// <summary>
					/// Optimized implementation of spatial predicate "intersects"
					/// for cases where the first {@link Geometry} is a rectangle.    
					/// As a further optimization,
					/// this class can be used directly to test many geometries against a single
					/// rectangle.
					/// </summary>
					public ref class RectangleIntersects
					{
						/// <summary>     
						/// Crossover size at which brute-force intersection scanning
						/// is slower than indexed intersection detection.
						/// Must be determined empirically.  Should err on the
						/// safe side by making value smaller rather than larger.
						/// </summary>
					public:
						static constexpr int MaximumScanSegmentCount = 200;

						/// <summary>
						/// 
						/// </summary>
						/// <param name="rectangle"></param>
						/// <param name="b"></param>
						/// <returns></returns>
						static bool Intersects(Polygon ^rectangle, IGeometry ^b);

					private:
						initonly IPolygon ^_rectangle;
						initonly IEnvelope ^_rectEnv;

						/// <summary>
						/// Create a new intersects computer for a rectangle.
						/// </summary>
						/// <param name="rectangle">A rectangular geometry.</param>
					public:
						RectangleIntersects(IPolygon ^rectangle);

						/// <summary>
						/// 
						/// </summary>
						/// <param name="geom"></param>
						/// <returns></returns>
						bool Intersects(IGeometry ^geom);
					};

					/// <summary>
					/// 
					/// </summary>
					private ref class EnvelopeIntersectsVisitor : ShortCircuitedGeometryVisitor
					{
					private:
						initonly IEnvelope ^_rectEnv;
						bool _intersects = false;

						/// <summary>
						/// 
						/// </summary>
						/// <param name="rectEnv"></param>
					public:
						EnvelopeIntersectsVisitor(IEnvelope ^rectEnv);

						/// <summary>
						/// 
						/// </summary>
						/// <returns></returns>
						bool Intersects();

						/// <summary>
						/// 
						/// </summary>
						/// <param name="element"></param>
					protected:
						virtual void Visit(IGeometry ^element) override;

						/// <summary>
						/// 
						/// </summary>
						/// <returns></returns>
						virtual bool IsDone() override;
					};

					/// <summary>
					/// 
					/// </summary>
					private ref class ContainsPointVisitor : ShortCircuitedGeometryVisitor
					{
					private:
						initonly IList<Coordinate^> ^_rectSeq;
						initonly IEnvelope ^_rectEnv;
						bool _containsPoint = false;

						/// <summary>
						/// 
						/// </summary>
						/// <param name="rectangle"></param>
					public:
						ContainsPointVisitor(IPolygon ^rectangle);

						/// <summary>
						/// 
						/// </summary>
						/// <returns></returns>
						bool ContainsPoint();

						/// <summary>
						/// 
						/// </summary>
						/// <param name="geom"></param>
					protected:
						virtual void Visit(IGeometry ^geom) override;

						/// <summary>
						/// 
						/// </summary>
						/// <returns></returns>
						virtual bool IsDone() override;
					};

					/// <summary>
					/// 
					/// </summary>
					private ref class LineIntersectsVisitor : ShortCircuitedGeometryVisitor
					{
					private:
						initonly IPolygon ^_rectangle;
						initonly IList<Coordinate^> ^_rectSeq;
						initonly IEnvelope ^_rectEnv;
						bool _intersects = false;

						/// <summary>
						/// 
						/// </summary>
						/// <param name="rectangle"></param>
					public:
						LineIntersectsVisitor(IPolygon ^rectangle);

						/// <summary>
						/// 
						/// </summary>
						/// <returns></returns>
						bool Intersects();

						/// <summary>
						/// 
						/// </summary>
						/// <param name="geom"></param>
					protected:
						virtual void Visit(IGeometry ^geom) override;

						/// <summary>
						/// 
						/// </summary>
						/// <param name="geom"></param>
					private:
						void ComputeSegmentIntersection(IGeometry ^geom);

						/// <summary>
						/// 
						/// </summary>
						/// <returns></returns>
					protected:
						virtual bool IsDone() override;
					};
				}
			}
		}
	}
}
