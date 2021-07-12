#pragma once

#include "GeometryCollection.h"
#include "IMultiPoint.h"
#include "Point.h"
#include "Dimension.h"
#include "Enums.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Geometries { ref class IMultiPoint; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IGeometryFactory; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IBasicGeometry; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class ICoordinate; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IGeometry; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IPoint; } }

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

using namespace TopoGraphicxGIS::Analysis::Topology::Operation;

namespace TopoGraphicxGIS
{
	namespace Geometries
	{
		/// <summary>  
		/// Models a collection of <c>Point</c>s.
		/// </summary>
		[Serializable]
		public ref class MultiPoint : GeometryCollection, IMultiPoint
		{
			/// <summary>
			/// Represents an empty <c>MultiPoint</c>.
			/// </summary>
		public:
			static initonly IMultiPoint ^Empty = gcnew MultiPoint(gcnew array<Point^>{});

			/// <summary>
			/// Constructs a <c>MultiPoint</c>.
			/// </summary>
			/// <param name="points">
			/// The <c>Point</c>s for this <c>MultiPoint</c>
			/// , or <c>null</c> or an empty array to create the empty point.
			/// Elements may be empty <c>Point</c>s, but not <c>null</c>s.
			/// </param>
			/// <param name="factory"></param>
			MultiPoint(IEnumerable<Coordinate^> ^points, IGeometryFactory ^factory);






			/// <summary>
			/// This will attempt to create a new MultiPoint from the specified basic geometry.
			/// </summary>
			/// <param name="inBasicGeometry">A Point or MultiPoint</param>
			MultiPoint(IBasicGeometry ^inBasicGeometry);


			/// <summary>
			/// Creates new Multipoint using interface points
			/// </summary>
			/// <param name="points"></param>
			MultiPoint(IEnumerable<Coordinate^> ^points);


			/// <summary>
			/// Creates new Multipoint using interface points
			/// </summary>
			/// <param name="points"></param>
			MultiPoint(IEnumerable<ICoordinate^> ^points);

			/// <summary>
			/// Converts an array of point interface variables into local points.
			/// Eventually I hope to reduce the amount of "casting" necessary, in order
			/// to allow as much as possible to occur via an interface.
			/// </summary>
			/// <param name="rawPoints"></param>
			/// <returns></returns>
		private:
			static IEnumerable<IBasicGeometry^> ^CastPoints(IEnumerable<Coordinate^> ^rawPoints);

			/// <summary>
			/// Converts an array of point interface variables into local points.
			/// Eventually I hope to reduce the amount of "casting" necessary, in order
			/// to allow as much as possible to occur via an interface.
			/// </summary>
			/// <param name="rawPoints"></param>
			/// <returns></returns>
			static IEnumerable<IBasicGeometry^> ^CastPoints(IEnumerable<ICoordinate^> ^rawPoints);

			/// <summary>
			/// 
			/// </summary>
		public:
			property Dimensions Dimension
			{
				virtual Dimensions get() override;
			}

			/// <summary>
			/// 
			/// </summary>
			property Dimensions BoundaryDimension
			{
				virtual Dimensions get() override;
			}

			/// <summary>
			/// 
			/// </summary>
			property String ^GeometryType
			{
				virtual String ^get() override;
			}

			/// <summary>
			/// 
			/// </summary>
			property IGeometry ^Boundary
			{
				virtual IGeometry ^get() override;
			}

			/// <summary>
			/// 
			/// </summary>
			property bool IsSimple
			{
				virtual bool get() override;
			}

			/// <summary>
			/// 
			/// </summary>
			property bool IsValid
			{
				virtual bool get() override;
			}

			/// <summary>
			/// 
			/// </summary>
			/// <param name="other"></param>
			/// <param name="tolerance"></param>
			/// <returns></returns>
			virtual bool EqualsExact(IGeometry ^other, double tolerance) override;

			/// <summary>
			/// Returns the <c>Coordinate</c> at the given position.
			/// </summary>
			/// <param name="n">The index of the <c>Coordinate</c> to retrieve, beginning at 0.
			/// </param>
			/// <returns>The <c>n</c>th <c>Coordinate</c>.</returns>
		protected:
			virtual Coordinate ^GetCoordinate(int n);

			/// <summary>
			/// Gets or sets the point that resides at the specified index
			/// </summary>
			/// <param name="index">A zero-based integer index specifying the point to get or set</param>
			/// <returns></returns>
		public:
			property IPoint ^default[int]
			{
				IPoint ^get(int index) new;
				void set(int index, IPoint ^value) new;
			}

		};
	}
}
