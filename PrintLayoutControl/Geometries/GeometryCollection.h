#pragma once

#include "GeometryFactory.h"
#include "Geometry.h"
#include "Dimension.h"
#include "Enums.h"
#include "Envelope.h"
#include "Polygon.h"
#include "Coordinate.h"
#include "Point.h"
#include "IBasicLineString.h"
#include "LineString.h"

//#include "IBasicGeometry.h"
#include "IBasicPolygon.h"
#include "IBasicPoint.h"
//#include "ICoordinateFilter.h"
//#include "IGeometryFilter.h"
//#include "IGeometryComponentFilter.h"
#include "GeometryCollectionEnumerator.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
//namespace TopoGraphicxGIS { namespace Geometries { ref class IGeometryCollection; } }
//namespace TopoGraphicxGIS { namespace Geometries { ref class IGeometry; } }
//namespace TopoGraphicxGIS { namespace Geometries { ref class IGeometryFactory; } }
//namespace TopoGraphicxGIS { namespace Geometries { ref class IBasicGeometry; } }
//namespace TopoGraphicxGIS { namespace Geometries { ref class ICoordinateFilter; } }
//namespace TopoGraphicxGIS { namespace Geometries { ref class IGeometryFilter; } }
//namespace TopoGraphicxGIS { namespace Geometries { ref class IGeometryComponentFilter; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class Geometry; } }
//namespace TopoGraphicxGIS { namespace Geometries { ref class IEnvelope; } }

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
using namespace System::Collections::Generic;
using namespace System::Linq;
using namespace TopoGraphicxGIS::Analysis::Topology::Utilities;

namespace TopoGraphicxGIS
{
	namespace Geometries
	{
		/// <summary>
		/// Basic implementation of <c>GeometryCollection</c>.
		/// </summary>
		[Serializable]
		public ref class GeometryCollection : Geometry/*, GeometryCollection*/
		{
			/// <summary>
			/// Represents an empty <c>GeometryCollection</c>.
			/// </summary>
		public:
			static initonly GeometryCollection ^Empty = (gcnew GeometryFactory())->CreateGeometryCollection(nullptr);

			/// <summary>
			/// Internal representation of this <c>GeometryCollection</c>.        
			/// </summary>
		private:
			array<Geometry^> ^_geometries;

			/// <summary>
			/// 
			/// </summary>
			/// <param name="inGeometries">
			/// The <c>Geometry</c>s for this <c>GeometryCollection</c>,
			/// or <c>null</c> or an empty array to create the empty
			/// point. Elements may be empty <c>Geometry</c>s,
			/// but not <c>null</c>s.
			/// </param>
			/// <remarks>
			/// For create this <see cref="Geometry"/> is used a standard <see cref="GeometryFactory"/> 
			/// with <see cref="PrecisionModel" /> <c> == </c> <see cref="PrecisionModels.Floating"/>.
			/// </remarks>
		public:
			GeometryCollection(array<Geometry^> ^inGeometries);


			/// <summary>
			/// This should only be used by derived classes because it does not actually set the geometries
			/// </summary>
		protected:
			GeometryCollection();

			/// <summary>
			/// This should only be used by derived classes because it does not actually set the geometries
			/// </summary>
			/// <param name="factory">Specifies the factory that should be used when creating shapes in this multigeometry</param>
			GeometryCollection(GeometryFactory ^factory);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="inGeometries">
			/// The <c>Geometry</c>s for this <c>GeometryCollection</c>,
			/// or <c>null</c> or an empty array to create the empty
			/// point. Elements may be empty <c>Geometry</c>s,
			/// but not <c>null</c>s.
			/// </param>
			/// <param name="factory"></param>
		public:
			GeometryCollection(array<Geometry^> ^inGeometries, GeometryFactory ^factory);



			/// <summary>
			/// If the input geometry is a singular basic geometry, this will become a collection of 1 geometry.
			/// If the input geometry is a multi- basic geometry, this will simply ensure that each member 
			/// is upgraded to a full geometry.
			/// </summary>
			/// <param name="inGeometry"></param>
			/// <param name="inFactory"></param>
			GeometryCollection(Geometry ^inGeometry, GeometryFactory ^inFactory);

			/// <summary>
			/// Creates a new Geometry Collection
			/// </summary>
			/// <param name="baseGeometries"></param>
			/// <param name="factory"></param>
			GeometryCollection(Generic::IEnumerable</*IBasic*/Geometry^> ^baseGeometries, GeometryFactory ^factory);
			/// <summary>
			/// 
			/// </summary>
			property Geometries::Coordinate ^_Coordinate
			{
				virtual Geometries::Coordinate ^get() override;
			}

			/// <summary>
			/// Collects all coordinates of all subgeometries into an Array.
			/// Notice that while changes to the coordinate objects themselves
			/// may modify the Geometries in place, the returned Array as such 
			/// is only a temporary container which is not synchronized back.
			/// </summary>
			/// <returns>The collected coordinates.</returns>
			property Generic::IList<Geometries::Coordinate^> ^Coordinates
			{
				/*virtual*/ Generic::IList<Geometries::Coordinate^> ^get() /*override*/;
				/*virtual*/ void set(Generic::IList<Geometries::Coordinate^> ^value) /*override*/;
			}

			/// <summary>
			/// Given the specified test point, this checks each segment, and will
			/// return the closest point on the specified segment.
			/// </summary>
			/// <param name="testPoint">The point to test.</param>
			/// <returns></returns>
			virtual Geometries::Coordinate ^ClosestPoint(Geometries::Coordinate ^testPoint) override;


			/// <summary>
			/// 
			/// </summary>
			property bool IsEmpty
			{
				virtual bool get() override;
			}

			/// <summary>
			/// 
			/// </summary>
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
			property int NumGeometries
			{
				virtual int get() override;
			}

			/// <summary>
			/// 
			/// </summary>
			/// <param name="n"></param>
			/// <returns></returns>
			virtual Geometry ^GetGeometryN(int n) override;

			/// <summary>
			/// This returns the index'th BasicGeometry where index is between 0 and NumGeometries - 1.
			/// If there is only one geometry, this will return this object.
			/// </summary>
			/// <param name="index">An integer index between 0 and NumGeometries - 1 specifying the basic geometry</param>
			/// <returns>A BasicGeometry representing only the specific sub-geometry specified</returns>
			virtual IBasicGeometry ^GetBasicGeometryN(int index) override;

			/// <summary>
			/// 
			/// </summary>
			property array<Geometry^> ^Geometries
			{
				virtual array<Geometry^> ^get();
				virtual void set(array<Geometry^> ^value);
			}

			/// <summary>
			/// 
			/// </summary>
			property int NumPoints
			{
				virtual int get() override;
			}

			/// <summary>
			/// Uses an Enumeration to clarify the type of geometry
			/// </summary>
			property String ^GeometryType
			{
				virtual String ^get() override;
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
			property Geometry ^Boundary
			{
				virtual Geometry ^get() override;
			}

			/// <summary>  
			/// Returns the area of this <c>GeometryCollection</c>.
			/// </summary>        
			property double Area
			{
				virtual double get() override;
			}

			/// <summary>  
			/// Returns the length of this <c>GeometryCollection</c>.
			/// </summary>        
			property double Length
			{
				virtual double get() override;
			}

			/// <summary>
			/// 
			/// </summary>
			/// <param name="other"></param>
			/// <param name="tolerance"></param>
			/// <returns></returns>
			virtual bool EqualsExact(Geometry ^other, double tolerance) override;

			/// <summary>
			/// 
			/// </summary>
			/// <param name="filter"></param>
			virtual void Apply(CoordinateFilter ^filter) override;

			/// <summary>
			/// 
			/// </summary>
			/// <param name="filter"></param>
			virtual void Apply(GeometryFilter ^filter) override;

			/// <summary>
			/// 
			/// </summary>
			/// <param name="filter"></param>
			virtual void Apply(GeometryComponentFilter ^filter) override;

			/// <summary>
			/// Handles the duplication process for geometry collections
			/// </summary>
			/// <returns></returns>
		protected:
			virtual void OnCopy(Geometry ^copy) override;

			/// <summary>
			/// 
			/// </summary>
		public:
			virtual void Normalize() override;



			/// <summary>
			/// 
			/// </summary>
			/// <returns></returns>
		protected:
			virtual Geometries::Envelope ^ComputeEnvelopeInternal() override;

			/// <summary>
			/// 
			/// </summary>
			/// <param name="o"></param>
			/// <returns></returns>
		public:
			virtual int CompareToSameClass(Object ^o) override;

			/// <summary>
			/// Return <c>true</c> if all features in collection are of the same type.
			/// </summary>
			property bool IsHomogeneous
			{
				virtual bool get() sealed;
			}

			/// <summary>
			/// Returns a <c>GeometryCollectionEnumerator</c>:
			/// this IEnumerator returns the parent geometry as first element.
			/// In most cases is more useful the code
			/// <c>geometryCollectionInstance.Geometries.GetEnumerator()</c>: 
			/// this returns an IEnumerator over geometries composing GeometryCollection.
			/// </summary>
			/// <returns></returns>
			virtual Collections::IEnumerator ^GetEnumerator() sealed;

			/// <summary>
			/// Returns the iTh element in the collection.
			/// </summary>
			/// <param name="i"></param>
			/// <returns></returns>
			property Geometry ^default[int]
			{
				virtual Geometry ^get(int i);
				virtual void set(int i, Geometry ^value);
			}

			/* BEGIN ADDED BY MPAUL42: monoGIS team */

			/// <summary>
			/// Returns the number of geometries contained by this <see cref="GeometryCollection" />.
			/// </summary>
			property int Count
			{
				virtual int get();
			}

			/* END ADDED BY MPAUL42: monoGIS team */


			#pragma region IBasicGeometry Members

			/// <summary>
			/// Gets the Envelope that envelops this GeometryCollection
			/// </summary>
			property Geometries::Envelope ^Envelope
			{
				virtual Geometries::Envelope ^get() sealed new;
			}



			#pragma endregion


		};
	}
}
