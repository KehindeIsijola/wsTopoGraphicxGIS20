#pragma once

#include "IGeometryFactory.h"
#include "Enums.h"
#include "PrecisionModel.h"
#include "Utilities/GeometryEditor.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
//namespace TopoGraphicxGIS { namespace Geometries { ref class IGeometryFactory; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class PrecisionModel; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class ICoordinateSequenceFactory; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IGeometry; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IPoint; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class ILinearRing; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class ILineString; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IPolygon; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IMultiPolygon; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IMultiLineString; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IMultiPoint; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IEnvelope; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IBasicLineString; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class IGeometryCollection; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class ICoordinateSequence; } }
namespace TopoGraphicxGIS { namespace Geometries { ref class ICoordinate; } }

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
//using namespace TopoGraphicxGIS::Analysis::Topology::Utilities;
using namespace TopoGraphicxGIS::Geometries::Utilities;

namespace TopoGraphicxGIS
{
	namespace Geometries
	{
		/// <summary>
		/// Supplies a set of utility methods for building Geometry objects from lists
		/// of Coordinates.
		/// </summary>            
		[Serializable]
		public ref class GeometryFactory /*: IGeometryFactory*/
		{
			/// <summary>
			/// A predefined <see cref="GeometryFactory" /> with <see cref="PrecisionModel" /> <c> == </c> <see cref="PrecisionModels.Floating" />.
			/// </summary>
		private:
			static GeometryFactory ^_default = gcnew GeometryFactory();

			/// <summary>
			/// A default IGeometryFactory
			/// </summary>
		public:
			property GeometryFactory ^Default
			{
				virtual GeometryFactory ^get() sealed;
				virtual void set(GeometryFactory ^value) sealed;
			}

			/// <summary>
			/// A predefined <see cref="GeometryFactory" /> with <see cref="PrecisionModel" /> 
			/// <c> == </c> <see cref="PrecisionModels.Floating" />.
			/// </summary>
			/// <remarks>A shortcut for <see cref="GeometryFactory.Default" />.</remarks>
		private:
			static GeometryFactory ^_floating = gcnew GeometryFactory();

			/// <summary>
			/// The floating IGeometryFactory
			/// </summary>
		public:
			property GeometryFactory ^Floating
			{
				virtual GeometryFactory ^get() sealed;
				virtual void set(GeometryFactory ^value) sealed;
			}

			/// <summary>
			/// A predefined <see cref="GeometryFactory" /> with <see cref="PrecisionModel" /> 
			/// <c> == </c> <see cref="PrecisionModels.FloatingSingle" />.
			/// </summary>
		private:
			static GeometryFactory ^_floatingSingle = gcnew GeometryFactory(gcnew Geometries::PrecisionModel(PrecisionModels::FloatingSingle));

			/// <summary>
			/// A floating Single IGeometryFactory
			/// </summary>
		public:
			property GeometryFactory ^FloatingSingle
			{
				virtual GeometryFactory ^get() sealed;
				virtual void set(GeometryFactory ^value) sealed;
			}

			/// <summary>
			/// A predefined <see cref="GeometryFactory" /> with <see cref="PrecisionModel" /> 
			/// <c> == </c> <see cref="PrecisionModels.Fixed" />.
			/// </summary>
		private:
			static GeometryFactory ^_fixed = gcnew GeometryFactory(gcnew Geometries::PrecisionModel(PrecisionModels::Fixed));

			/// <summary>
			/// Returns the Fixed geometry factory
			/// </summary>
		public:
			property GeometryFactory ^Fixed
			{
				GeometryFactory ^get();
				void set(GeometryFactory ^value);
			}

		private:
			initonly TopoGraphicxGIS::Geometries::PrecisionModel ^_precisionModel;

			/// <summary>
			/// Returns the PrecisionModel that Geometries created by this factory
			/// will be associated with.
			/// </summary>
		public:
			property PrecisionModels PrecisionModel
			{
				virtual PrecisionModels get();
			}

		private:
			initonly ICoordinateSequenceFactory ^_coordinateSequenceFactory;

			/// <summary>
			/// 
			/// </summary>
		public:
			property ICoordinateSequenceFactory ^CoordinateSequenceFactory
			{
				virtual ICoordinateSequenceFactory ^get();
			}

		private:
			initonly int _srid;

			/// <summary>
			/// 
			/// </summary>
		public:
			property int SRID
			{
				virtual int get();
			}

			/// <summary>
			/// 
			/// </summary>
			/// <param name="coord"></param>
			/// <param name="exemplar"></param>
			/// <returns></returns>
			static Point ^CreatePointFromInternalCoord(Coordinate ^coord, Geometry ^exemplar);

			/// <summary>
			/// Constructs a GeometryFactory that generates Geometries having the given
			/// PrecisionModel, spatial-reference ID, and CoordinateSequence implementation.
			/// </summary>        
			/// <param name="precisionModel"></param>
			/// <param name="srid"></param>
			/// <param name="coordinateSequenceFactory"></param>       
			GeometryFactory(TopoGraphicxGIS::Geometries::PrecisionModel ^precisionModel, int srid, ICoordinateSequenceFactory ^coordinateSequenceFactory);

			/// <summary>
			/// Constructs a GeometryFactory object from any valid IGeometryFactory interface
			/// </summary>
			/// <param name="gf"></param>
			GeometryFactory(GeometryFactory ^gf);

			/// <summary>
			/// Constructs a GeometryFactory pertaining to a specific _coordinateSequenceFactory
			/// using any valid IGeometryFactory and ICoordinateSequenceFactory interface
			/// </summary>
			/// <param name="gf">An IGeometryFactory Interface</param>
			/// <param name="coordinateSequenceFactory">An ICoordianteSequenceFactory interface</param>
			GeometryFactory(GeometryFactory ^gf, ICoordinateSequenceFactory ^coordinateSequenceFactory);

			/// <summary>
			/// Constructs a GeometryFactory that generates Geometries having the given
			/// CoordinateSequence implementation, a double-precision floating PrecisionModel and a
			/// spatial-reference ID of 0.
			/// </summary>
			/// <param name="coordinateSequenceFactory"></param>
			GeometryFactory(ICoordinateSequenceFactory ^coordinateSequenceFactory);

			/// <summary>
			/// Constructs a GeometryFactory that generates Geometries having the given
			/// {PrecisionModel} and the default CoordinateSequence
			/// implementation.
			/// </summary>
			/// <param name="precisionModel">The PrecisionModel to use.</param>
			GeometryFactory(TopoGraphicxGIS::Geometries::PrecisionModel ^precisionModel);

			/// <summary>
			/// Constructs a GeometryFactory that generates Geometries having the given
			/// <c>PrecisionModel</c> and spatial-reference ID, and the default CoordinateSequence
			/// implementation.
			/// </summary>
			/// <param name="precisionModel">The PrecisionModel to use.</param>
			/// <param name="srid">The SRID to use.</param>
			GeometryFactory(TopoGraphicxGIS::Geometries::PrecisionModel ^precisionModel, int srid);

			/// <summary>
			/// Constructs a GeometryFactory that generates Geometries having a floating
			/// PrecisionModel and a spatial-reference ID of 0.
			/// </summary>
			GeometryFactory();

			/// <summary>
			/// Converts the <c>List</c> to an array.
			/// </summary>
			/// <param name="points">The <c>List</c> of Points to convert.</param>
			/// <returns>The <c>List</c> in array format.</returns>
			static array<Point^> ^ToPointArray(System::Collections::IList ^points);

			/// <summary>
			/// Converts the <c>List</c> to an array.
			/// </summary>
			/// <param name="geometries">The list of <c>Geometry's</c> to convert.</param>
			/// <returns>The <c>List</c> in array format.</returns>
			static array<Geometry^> ^ToGeometryArray(System::Collections::IList ^geometries);

			/// <summary>
			/// Converts the <c>List</c> to an array.
			/// </summary>
			/// <param name="linearRings">The <c>List</c> of LinearRings to convert.</param>
			/// <returns>The <c>List</c> in array format.</returns>
			static array<LinearRing^> ^ToLinearRingArray(System::Collections::IList ^linearRings);

			/// <summary>
			/// Converts the <c>List</c> to an array.
			/// </summary>
			/// <param name="lineStrings">The <c>List</c> of LineStrings to convert.</param>
			/// <returns>The <c>List</c> in array format.</returns>
			static array<LineString^> ^ToLineStringArray(System::Collections::IList ^lineStrings);

			/// <summary>
			/// Converts the <c>List</c> to an array.
			/// </summary>
			/// <param name="polygons">The <c>List</c> of Polygons to convert.</param>
			/// <returns>The <c>List</c> in array format.</returns>
			static array<Polygon^> ^ToPolygonArray(System::Collections::IList ^polygons);

			/// <summary>
			/// Converts the <c>List</c> to an array.
			/// </summary>
			/// <param name="multiPolygons">The <c>List</c> of MultiPolygons to convert.</param>
			/// <returns>The <c>List</c> in array format.</returns>
			static array<MultiPolygon^> ^ToMultiPolygonArray(System::Collections::IList ^multiPolygons);

			/// <summary>
			/// Converts the <c>List</c> to an array.
			/// </summary>
			/// <param name="multiLineStrings">The <c>List</c> of MultiLineStrings to convert.</param>
			/// <returns>The <c>List</c> in array format.</returns>
			static array<MultiLineString^> ^ToMultiLineStringArray(System::Collections::IList ^multiLineStrings);

			/// <summary>
			/// Converts the <c>List</c> to an array.
			/// </summary>
			/// <param name="multiPoints">The <c>List</c> of MultiPoints to convert.</param>
			/// <returns>The <c>List</c> in array format.</returns>
			static array<MultiPoint^> ^ToMultiPointArray(System::Collections::IList ^multiPoints);

			/// <summary>
			/// If the <c>Envelope</c> is a null <c>Envelope</c>, returns an
			/// empty <c>Point</c>. If the <c>Envelope</c> is a point, returns
			/// a non-empty <c>Point</c>. If the <c>Envelope</c> is a
			/// rectangle, returns a <c>Polygon</c> whose points are (minx, miny),
			/// (maxx, miny), (maxx, maxy), (minx, maxy), (minx, miny).
			/// </summary>
			/// <param name="envelope">The <c>Envelope</c> to convert to a <c>Geometry</c>.</param>       
			/// <returns>
			/// An empty <c>Point</c> (for null <c>Envelope</c>
			/// s), a <c>Point</c> (when min x = max x and min y = max y) or a
			/// <c>Polygon</c> (in all other cases)
			/// throws a <c>TopologyException</c> if <c>coordinates</c>
			/// is not a closed linestring, that is, if the first and last coordinates
			/// are not equal.
			/// </returns>
			virtual Geometry ^ToGeometry(Envelope ^envelope);

			/// <summary>
			/// Creates a Point using the given Coordinate; a null Coordinate will create
			/// an empty Geometry.
			/// </summary>
			/// <param name="coordinate"></param>
			virtual Point ^CreatePoint(Coordinate ^coordinate);


			/// <summary>
			/// Creates a <c>MultiLineString</c> using the given <c>LineStrings</c>; a null or empty
			/// array will create an empty MultiLineString.
			/// </summary>
			/// <param name="lineStrings">LineStrings, each of which may be empty but not null-</param>
			virtual MultiLineString ^CreateMultiLineString(array<BasicLineString^> ^lineStrings);

			/// <summary>
			/// Creates a <c>GeometryCollection</c> using the given <c>Geometries</c>; a null or empty
			/// array will create an empty GeometryCollection.
			/// </summary>
			/// <param name="geometries">Geometries, each of which may be empty but not null.</param>
			virtual GeometryCollection ^CreateGeometryCollection(array<IGeometry^> ^geometries);

			/// <summary>
			/// Creates a <c>MultiPolygon</c> using the given <c>Polygons</c>; a null or empty array
			/// will create an empty Polygon. The polygons must conform to the
			/// assertions specified in the <see href="http://www.opengis.org/techno/specs.htm"/> OpenGIS Simple Features
			/// Specification for SQL.
			/// </summary>
			/// <param name="polygons">Polygons, each of which may be empty but not null.</param>
			virtual MultiPolygon ^CreateMultiPolygon(array<Polygon^> ^polygons);

			/// <summary>
			/// Creates a <c>LinearRing</c> using the given <c>Coordinates</c>; a null or empty array will
			/// create an empty LinearRing. The points must form a closed and simple
			/// linestring. Consecutive points must not be equal.
			/// </summary>
			/// <param name="coordinates">An array without null elements, or an empty array, or null.</param>
			virtual LinearRing ^CreateLinearRing(System::Collections::Generic::IList<Coordinate^> ^coordinates);



			/// <summary> 
			/// Creates a MultiPoint using the given Points; a null or empty array will
			/// create an empty MultiPoint.
			/// </summary>
			/// <param name="point">An array without null elements, or an empty array, or null.</param>
			virtual MultiPoint ^CreateMultiPoint(System::Collections::Generic::IEnumerable<Coordinate^> ^point);




			/// <summary> 
			/// Creates a MultiPoint using the given CoordinateSequence; a null or empty CoordinateSequence will
			/// create an empty MultiPoint.
			/// </summary>
			/// <param name="coordinates">A CoordinateSequence possibly empty, or null.</param>
			virtual MultiPoint ^CreateMultiPoint(ICoordinateSequence ^coordinates);

			/// <summary>
			/// Creates an object that implements TopoGraphicxGIS.Geometries.IMultiPoint from an array of objects that implement TopoGraphicxGIS.Geometries.ICoordinate
			/// </summary>
			/// <param name="coordinates">An array of objects that implement TopoGraphicxGIS.Geometries.ICoordinate</param>
			/// <returns>An object that implements TopoGraphicxGIS.Geometries.IMultiPoint</returns>
			virtual MultiPoint ^CreateMultiPoint(System::Collections::Generic::IEnumerable<ICoordinate^> ^coordinates) sealed;

			/// <summary> 
			/// Constructs a <c>Polygon</c> with the given exterior boundary and
			/// interior boundaries.
			/// </summary>
			/// <param name="shell">
			/// The outer boundary of the new <c>Polygon</c>, or
			/// <c>null</c> or an empty <c>LinearRing</c> if
			/// the empty point is to be created.
			/// </param>
			/// <param name="holes">
			/// The inner boundaries of the new <c>Polygon</c>, or
			/// <c>null</c> or empty <c>LinearRing</c> s if
			/// the empty point is to be created.        
			/// </param>
			/// <returns></returns>
			virtual Polygon ^CreatePolygon(LinearRing ^shell, array<LinearRing^> ^holes);

			/// <summary>  
			/// Build an appropriate <c>Geometry</c>, <c>MultiGeometry</c>, or
			/// <c>GeometryCollection</c> to contain the <c>Geometry</c>s in
			/// it.
			/// <example>
			///  If <c>geomList</c> contains a single <c>Polygon</c>,
			/// the <c>Polygon</c> is returned.
			///  If <c>geomList</c> contains several <c>Polygon</c>s, a
			/// <c>MultiPolygon</c> is returned.
			///  If <c>geomList</c> contains some <c>Polygon</c>s and
			/// some <c>LineString</c>s, a <c>GeometryCollection</c> is
			/// returned.
			///  If <c>geomList</c> is empty, an empty <c>GeometryCollection</c>
			/// is returned.
			/// Notice that this method does not "flatten" Geometries in the input, and hence if
			/// any MultiGeometries are contained in the input a GeometryCollection containing
			/// them will be returned.
			/// </example>
			/// </summary>
			/// <param name="geomList">The <c>Geometry</c>s to combine.</param>
			/// <returns>A <c>Geometry</c> of the "smallest", "most type-specific" class that can contain the elements of <c>geomList</c>.</returns>
			virtual Geometry ^BuildGeometry(System::Collections::IList ^geomList);

			/// <summary> 
			/// Creates a LineString using the given Coordinates; a null or empty array will
			/// create an empty LineString. Consecutive points must not be equal.
			/// </summary>
			/// <param name="coordinates">An array without null elements, or an empty array, or null.</param>
			/// <returns></returns>
			virtual LineString ^CreateLineString(System::Collections::Generic::IList<Coordinate^> ^coordinates);


			/// <summary>
			/// 
			/// </summary>
			/// <param name="g"></param>
			/// <returns>
			/// A clone of g based on a CoordinateSequence created by this
			/// GeometryFactory's CoordinateSequenceFactory.
			/// </returns>
			virtual Geometry ^CreateGeometry(Geometry ^g);

			/// <summary>
			/// 
			/// </summary>
			/// <returns></returns>
		private:
			static ICoordinateSequenceFactory ^GetDefaultCoordinateSequenceFactory();

		private:
			ref class AnonymousCoordinateOperationImpl : GeometryEditor::CoordinateOperation
			{
			public:
				virtual System::Collections::Generic::IList<Coordinate^> ^Edit(System::Collections::Generic::IList<Coordinate^> ^coordinates, Geometry ^geometry) override;
			};
		};
	}
}
