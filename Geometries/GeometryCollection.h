#pragma once

#include "Geometry.h"
#include "IGeometryCollection.h"
#include "GeometryFactory.h"
#include "Dimension.h"
#include "Enums.h"
#include "Envelope.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Geometries { ref class IGeometryCollection; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IGeometry; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IGeometryFactory; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IBasicGeometry; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class ICoordinateFilter; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IGeometryFilter; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IGeometryComponentFilter; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class Geometry; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IEnvelope; } }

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
		public ref class GeometryCollection : Geometry, IGeometryCollection
		{
			/// <summary>
			/// Represents an empty <c>GeometryCollection</c>.
			/// </summary>
		public:
			static initonly IGeometryCollection ^Empty = (gcnew GeometryFactory())->CreateGeometryCollection(nullptr);

			/// <summary>
			/// Internal representation of this <c>GeometryCollection</c>.        
			/// </summary>
		private:
			array<IGeometry^> ^_geometries;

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
			GeometryCollection(array<IGeometry^> ^inGeometries);


			/// <summary>
			/// This should only be used by derived classes because it does not actually set the geometries
			/// </summary>
		protected:
			GeometryCollection();

			/// <summary>
			/// This should only be used by derived classes because it does not actually set the geometries
			/// </summary>
			/// <param name="factory">Specifies the factory that should be used when creating shapes in this multigeometry</param>
			GeometryCollection(IGeometryFactory ^factory);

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
			GeometryCollection(array<IGeometry^> ^inGeometries, IGeometryFactory ^factory);



			/// <summary>
			/// If the input geometry is a singular basic geometry, this will become a collection of 1 geometry.
			/// If the input geometry is a multi- basic geometry, this will simply ensure that each member 
			/// is upgraded to a full geometry.
			/// </summary>
			/// <param name="inGeometry"></param>
			/// <param name="inFactory"></param>
			GeometryCollection(IBasicGeometry ^inGeometry, IGeometryFactory ^inFactory);

			/// <summary>
			/// Creates a new Geometry Collection
			/// </summary>
			/// <param name="baseGeometries"></param>
			/// <param name="factory"></param>
			GeometryCollection(IEnumerable<IBasicGeometry^> ^baseGeometries, IGeometryFactory ^factory);
			/// <summary>
			/// 
			/// </summary>
			property Coordinate ^Coordinate
			{
				virtual Coordinate ^get() override;
			}

			/// <summary>
			/// Collects all coordinates of all subgeometries into an Array.
			/// Notice that while changes to the coordinate objects themselves
			/// may modify the Geometries in place, the returned Array as such 
			/// is only a temporary container which is not synchronized back.
			/// </summary>
			/// <returns>The collected coordinates.</returns>
			property IList<Coordinate^> ^Coordinates
			{
				virtual IList<Coordinate^> ^get() override;
				virtual void set(IList<Coordinate^> ^value) override;
			}

			/// <summary>
			/// Given the specified test point, this checks each segment, and will
			/// return the closest point on the specified segment.
			/// </summary>
			/// <param name="testPoint">The point to test.</param>
			/// <returns></returns>
			virtual Coordinate ^ClosestPoint(Coordinate ^testPoint) override;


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
			virtual IGeometry ^GetGeometryN(int n) override;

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
			property array<IGeometry^> ^Geometries
			{
				virtual array<IGeometry^> ^get();
				virtual void set(array<IGeometry^> ^value);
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
			property IGeometry ^Boundary
			{
				virtual IGeometry ^get() override;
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
			virtual bool EqualsExact(IGeometry ^other, double tolerance) override;

			/// <summary>
			/// 
			/// </summary>
			/// <param name="filter"></param>
			virtual void Apply(ICoordinateFilter ^filter) override;

			/// <summary>
			/// 
			/// </summary>
			/// <param name="filter"></param>
			virtual void Apply(IGeometryFilter ^filter) override;

			/// <summary>
			/// 
			/// </summary>
			/// <param name="filter"></param>
			virtual void Apply(IGeometryComponentFilter ^filter) override;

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
			virtual IEnvelope ^ComputeEnvelopeInternal() override;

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
			virtual IEnumerator ^GetEnumerator() sealed;

			/// <summary>
			/// Returns the iTh element in the collection.
			/// </summary>
			/// <param name="i"></param>
			/// <returns></returns>
			property IGeometry ^default[int]
			{
				virtual IGeometry ^get(int i);
				virtual void set(int i, IGeometry ^value);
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
			property IEnvelope ^Envelope
			{
				virtual IEnvelope ^get() sealed new;
			}



			#pragma endregion


		};
	}
}
